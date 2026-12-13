/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperKite.h"

#include <algorithm>
#include <vector>

#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "SpellMgr.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_KITE_MARGIN = 6.0f;
constexpr float LDW_KITE_HOP = 12.0f;
constexpr float LDW_KITE_SWEEP = 20.0f;

bool Deforming(Creature* add)
{
    return add->GetEntry() == NPC_LDW_CULT_FANATIC &&
           add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_DARK_TRANSFORMATION, add));
}
}

bool LdwIsDeformed(Creature* add) { return add->GetEntry() == NPC_LDW_DEFORMED_FANATIC || Deforming(add); }

bool LdwDeformedOnNonTank(Creature* add)
{
    Unit* victim = add->GetVictim();
    return LdwIsDeformed(add) && victim && victim->IsPlayer() && !IsTankPlayer(victim->ToPlayer());
}

float LdwDeformedTrigger(Creature* add, Player* member)
{
    return add->GetMeleeRange(member) + (add->GetVictim() == member ? LDW_KITE_HOP : LDW_KITE_MARGIN);
}

Creature* LdwDeformedOn(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || IsDominated(bot))
        return nullptr;

    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state || boss->GetVictim() == bot)
        return nullptr;

    for (ObjectGuid const& guid : state->adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (add && add->IsAlive() && add->GetVictim() == bot && LdwIsDeformed(add))
            return add;
    }

    return nullptr;
}

bool LdwKitesDeformed(PlayerbotAI* botAI)
{
    bool const kiting = LdwDeformedOn(botAI) != nullptr;
    RaidObs::NoteDerived(botAI->GetBot(), "ldw.kite", kiting ? "1" : "0");
    return kiting;
}

bool LdwKiteDue(PlayerbotAI* botAI)
{
    Creature* add = LdwDeformedOn(botAI);
    Player* bot = botAI->GetBot();
    return add && bot->GetExactDist2d(add) <= add->GetMeleeRange(bot) + LDW_KITE_MARGIN;
}

Position FindLdwKiteSpot(PlayerbotAI* botAI)
{
    Creature* add = LdwDeformedOn(botAI);
    Creature* boss = LdwBoss(botAI);
    if (!add || !boss)
        return Position();

    Player* bot = botAI->GetBot();
    float const reach = add->GetMeleeRange(bot);
    std::vector<EncounterHelpers::HazardCircle> circles{{add->GetPosition(), reach + LDW_KITE_HOP}};
    for (LdwHazard const& hazard : LdwHazardsFor(botAI))
        circles.push_back({hazard.pos, hazard.clear});

    Position const from = bot->GetPosition();
    EncounterHelpers::HazardCircle const contact{add->GetPosition(),
                                                 std::min(reach, std::max(0.0f, add->GetExactDist2d(from) - 0.5f))};
    auto accept = [&from, &contact](float x, float y)
    {
        Position const to(x, y, from.GetPositionZ());
        return to.GetExactDist2d(ICC_LDW_HOME) <= LDW_ROOM_RADIUS &&
               !EncounterHelpers::SegmentCrossesCircle(from, to, contact);
    };

    Position prefer = from;
    LdwTankJob const job = LdwJobOf(bot, boss, BotTanks(bot));
    if (job == LdwTankJob::Low || job == LdwTankJob::High)
        prefer = LDW_CORNER_STANDS[job == LdwTankJob::High ? 1 : 0];
    else if (job == LdwTankJob::Spare)
        prefer = LDW_FROST_TRAP_SPOT;

    return EncounterHelpers::FindNearestPositionClearOfHazards(bot, circles, LDW_KITE_SWEEP, 2.0f,
                                                               static_cast<float>(M_PI) / 8.0f, &prefer, accept);
}
}
