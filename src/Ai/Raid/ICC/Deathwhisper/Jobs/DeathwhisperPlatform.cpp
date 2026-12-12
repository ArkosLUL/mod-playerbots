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

using IcecrownHelpers::IsHealer;

bool OnPlatformDuty(Player* bot)
{
    return IsDutyBot(bot) && bot->IsAlive() && !IsDominated(bot) && !IsTankPlayer(bot) &&
           (IsHealer(bot) || !PlayerbotAI::IsMelee(bot));
}

Position PlatformSpot(Player* bot)
{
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

    spot = PlatformSpot(bot);
    if (IsHealer(bot))
        return InReachOfTanks(bot, spot);

    Unit* target = CurrentTarget(botAI);
    return !target || target->GetExactDist2d(spot) <= PlatformReach(bot);
}
}

bool LdwOnPlatformDuty(Player* bot) { return OnPlatformDuty(bot); }

bool LdwPlatformReaches(Player* bot, Unit* unit)
{
    Position const spot = PlatformSpot(bot);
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
           PathClear(botAI, spot);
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
