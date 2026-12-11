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
#include "RaidObs.h"
#include "SpellHistory.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_PLATFORM_RING = 3.5f;
constexpr uint32 LDW_PLATFORM_SLOTS = 12;
constexpr float LDW_PLATFORM_LEAVE = 8.0f;
constexpr float LDW_PLATFORM_REACH = 30.0f;
constexpr float LDW_PLATFORM_HEAL_REACH = 35.0f;

using IcecrownHelpers::IsHealer;

bool OnPlatformDuty(Player* bot)
{
    return IsDutyBot(bot) && bot->IsAlive() && !IsDominated(bot) && !IsTankPlayer(bot) &&
           (IsHealer(bot) || !PlayerbotAI::IsMelee(bot));
}

Position PlatformSpot(Player* bot)
{
    float const angle = static_cast<float>(bot->GetGUID().GetCounter() % LDW_PLATFORM_SLOTS) * 2.0f *
                        static_cast<float>(M_PI) / LDW_PLATFORM_SLOTS;
    return Position(LDW_PLATFORM_STAND.GetPositionX() + LDW_PLATFORM_RING * std::cos(angle),
                    LDW_PLATFORM_STAND.GetPositionY() + LDW_PLATFORM_RING * std::sin(angle),
                    LDW_PLATFORM_STAND.GetPositionZ());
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
}

bool LdwPlatformWalk(PlayerbotAI* botAI, Position& spot)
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
    if (bot->GetExactDist2d(spot) <= LDW_PLATFORM_LEAVE)
        return false;

    if (IsHealer(bot))
    {
        if (!InReachOfTanks(bot, spot))
            return false;
    }
    else if (Unit* target = CurrentTarget(botAI))
    {
        if (target->GetExactDist2d(spot) > LDW_PLATFORM_REACH)
            return false;
    }

    return PathClear(botAI, spot);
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
