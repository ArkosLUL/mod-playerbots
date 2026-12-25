/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperPlatform.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTanks.h"
#include "Map.h"
#include "ModelIgnoreFlags.h"
#include "RaidObs.h"
#include "SpellHistory.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_PLATFORM_RING = 3.5f;
constexpr uint32 LDW_PLATFORM_SLOTS = 12;
constexpr uint32 LDW_PLATFORM_HUNTER_SLOTS = 4;
constexpr float LDW_PLATFORM_HUNTER_GAP = 3.0f;
constexpr float LDW_PLATFORM_LEAVE = 2.5f;
constexpr float LDW_PLATFORM_REACH = 30.0f;
constexpr float LDW_PLATFORM_SHOT_REACH = 35.0f;
constexpr float LDW_PLATFORM_HEAL_REACH = 35.0f;
constexpr float LDW_PLATFORM_EYE = 2.0f;
constexpr float LDW_PLATFORM_FRONT_X = -630.0f;
constexpr float LDW_PLATFORM_HALF_WIDTH = 13.5f;
constexpr float LDW_PLATFORM_SHOT_GAP = 5.5f;
constexpr float LDW_FLOOR_FRONT_X = -618.0f;
Position const LDW_FLOOR_CASTER_SPOTS[2] = {{-613.0f, 2197.13f, 49.5f}, {-609.0f, 2197.13f, 49.5f}};
Position const LDW_FLOOR_HUNTER_SPOTS[2] = {{-603.0f, 2197.13f, 49.5f}, {-605.5f, 2192.63f, 49.5f}};

using IcecrownHelpers::IsHealer;

bool OnPlatformDuty(Player* bot)
{
    return IsDutyBot(bot) && bot->IsAlive() && !IsDominated(bot) && !IsTankPlayer(bot) &&
           (IsHealer(bot) || !PlayerbotAI::IsMelee(bot));
}

bool LeavesPlatform(Player* bot, LdwState const& state) { return state.pushSince && !IsHealer(bot); }

Position FloorSpot(Player* bot)
{
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    std::vector<Player*> const members = MembersOnMap(bot);
    size_t const rank = static_cast<size_t>(
        std::count_if(members.begin(), members.end(),
                      [bot, hunter](Player* member)
                      {
                          return OnPlatformDuty(member) && !IsHealer(member) &&
                                 (member->getClass() == CLASS_HUNTER) == hunter && member->GetGUID() < bot->GetGUID();
                      }));
    Position const& low = (hunter ? LDW_FLOOR_HUNTER_SPOTS : LDW_FLOOR_CASTER_SPOTS)[rank / 2 % 2];
    if (rank % 2 == 0)
        return low;

    return Position(low.GetPositionX(), 2.0f * LDW_ROOM_CENTER.GetPositionY() - low.GetPositionY(),
                    low.GetPositionZ());
}

Position PlatformSpot(Player* bot, LdwState const* state)
{
    if (state && LeavesPlatform(bot, *state))
        return FloorSpot(bot);

    uint32 const counter = bot->GetGUID().GetCounter();
    if (bot->getClass() == CLASS_HUNTER)
    {
        float const slot = static_cast<float>(counter % LDW_PLATFORM_HUNTER_SLOTS) -
                           static_cast<float>(LDW_PLATFORM_HUNTER_SLOTS - 1) / 2.0f;
        return Position(LDW_PLATFORM_HUNTER_X, LDW_PLATFORM_STAND.GetPositionY() + slot * LDW_PLATFORM_HUNTER_GAP,
                        LDW_PLATFORM_STAND.GetPositionZ());
    }

    float const angle =
        static_cast<float>(counter % LDW_PLATFORM_SLOTS) * 2.0f * static_cast<float>(M_PI) / LDW_PLATFORM_SLOTS;
    return Position(LDW_PLATFORM_STAND.GetPositionX() + LDW_PLATFORM_RING * std::cos(angle),
                    LDW_PLATFORM_STAND.GetPositionY() + LDW_PLATFORM_RING * std::sin(angle),
                    LDW_PLATFORM_STAND.GetPositionZ());
}

float PlatformReach(Player* bot)
{
    return bot->getClass() == CLASS_HUNTER ? LDW_PLATFORM_SHOT_REACH : LDW_PLATFORM_REACH;
}

bool PathClear(PlayerbotAI* botAI, Position const& spot)
{
    Position const from = botAI->GetBot()->GetPosition();
    std::vector<LdwHazard> const hazards = LdwHazardsFor(botAI);
    return std::none_of(hazards.begin(), hazards.end(),
                        [&from, &spot](LdwHazard const& hazard)
                        { return EncounterHelpers::SegmentCrossesCircle(from, spot, {hazard.pos, hazard.trigger}); });
}

bool InReachOfTanks(Player* bot, Position const& spot)
{
    std::vector<Player*> const members = MembersOnMap(bot);
    return std::none_of(members.begin(), members.end(),
                        [&spot](Player* member)
                        {
                            return IsTankPlayer(member) && !IsDominated(member) &&
                                   member->GetExactDist2d(spot) > LDW_PLATFORM_HEAL_REACH;
                        });
}

bool OnPlatform(Player* bot)
{
    return bot->GetPositionX() <= LDW_PLATFORM_FRONT_X &&
           std::fabs(bot->GetPositionY() - LDW_PLATFORM_STAND.GetPositionY()) <= LDW_PLATFORM_HALF_WIDTH;
}

bool SeesTanks(Player* bot)
{
    std::vector<Player*> const members = MembersOnMap(bot);
    return std::none_of(members.begin(), members.end(), [bot](Player* member)
                        { return IsTankPlayer(member) && !IsDominated(member) && !bot->IsWithinLOSInMap(member); });
}

bool WorksFromHere(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (IsHealer(bot))
        return OnPlatform(bot) && InReachOfTanks(bot, bot->GetPosition()) && SeesTanks(bot);

    LdwState const* state = LiveState(botAI);
    bool const placed = state && LeavesPlatform(bot, *state) ? bot->GetPositionX() >= LDW_FLOOR_FRONT_X
                                                             : OnPlatform(bot);
    Unit* target = CurrentTarget(botAI);
    if (!placed || !target)
        return placed;

    float const distance = bot->GetExactDist2d(target);
    bool const tooClose =
        bot->getClass() == CLASS_HUNTER && distance < bot->GetMeleeRange(target) + LDW_PLATFORM_SHOT_GAP;
    return !tooClose && distance <= PlatformReach(bot) && bot->IsWithinLOSInMap(target);
}

bool OwnsPlatform(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || !boss->HasAura(SPELL_LDW_MANA_BARRIER) || !OnPlatformDuty(bot) || LdwShadeChasing(botAI) ||
        LdwFrostTrapDue(botAI))
        return false;

    Player* mdTank = nullptr;
    if (LdwMisdirectDuty(botAI, mdTank))
        return false;

    LdwState const* state = LiveState(botAI);
    spot = PlatformSpot(bot, state);
    if (IsHealer(bot))
        return InReachOfTanks(bot, spot);

    Unit* target = CurrentTarget(botAI);
    if (state && LeavesPlatform(bot, *state))
        return !target || LdwPlatformReaches(bot, *state, target);

    return !target || target->GetExactDist2d(spot) <= PlatformReach(bot);
}
}

bool LdwOnPlatformDuty(Player* bot) { return OnPlatformDuty(bot); }

bool LdwPlatformReaches(Player* bot, LdwState const& state, Unit* unit)
{
    Position const spot = PlatformSpot(bot, &state);
    return unit->GetExactDist2d(spot) <= PlatformReach(bot) &&
           bot->GetMap()->isInLineOfSight(spot.GetPositionX(), spot.GetPositionY(),
                                          spot.GetPositionZ() + LDW_PLATFORM_EYE, unit->GetPositionX(),
                                          unit->GetPositionY(), unit->GetPositionZ() + LDW_PLATFORM_EYE,
                                          bot->GetPhaseMask(), LINEOFSIGHT_CHECK_VMAP, VMAP::ModelIgnoreFlags::Nothing);
}

bool LdwHoldsPlatform(PlayerbotAI* botAI)
{
    Position spot;
    return OwnsPlatform(botAI, spot);
}

bool LdwPlatformWalk(PlayerbotAI* botAI, Position& spot)
{
    return OwnsPlatform(botAI, spot) && botAI->GetBot()->GetExactDist2d(spot) > LDW_PLATFORM_LEAVE &&
           !WorksFromHere(botAI) && PathClear(botAI, spot);
}

Player* LdwFrostTrapHunter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    Player* pick = nullptr;
    for (Player* member : MembersOnMap(bot))
        if (member->getClass() == CLASS_HUNTER && IsDutyBot(member) && !IsDominated(member) &&
            member->HasSpell(SPELL_LDW_FROST_TRAP) && !state->mdDuty.count(member->GetGUID()) &&
            !LdwShadeLeadMs(member, *state).has_value() && (!pick || member->GetGUID() < pick->GetGUID()))
            pick = member;

    return pick;
}

bool LdwFrostTrapDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_HUNTER)
        return false;

    Creature* boss = LdwBoss(botAI);
    bool const due = boss && boss->HasAura(SPELL_LDW_MANA_BARRIER) && boss->IsInCombat() &&
                     !bot->GetSpellHistory()->HasCooldown(SPELL_LDW_FROST_TRAP) && LdwFrostTrapHunter(botAI) == bot;
    RaidObs::NoteDerived(bot, "ldw.trap", due ? "1" : "0");
    return due;
}
}
