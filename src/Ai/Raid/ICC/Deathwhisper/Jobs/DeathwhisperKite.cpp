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
constexpr float LDW_KITE_OPEN = 45.0f;
constexpr float LDW_PLATFORM_EDGE_X = -625.0f;
constexpr float LDW_PLATFORM_SOUTH_Y = 2198.0f;
constexpr float LDW_PLATFORM_NORTH_Y = 2225.0f;

bool Deforming(Creature* add)
{
    return add->GetEntry() == NPC_LDW_CULT_FANATIC &&
           add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_DARK_TRANSFORMATION, add));
}

bool OnPlatform(float x, float y)
{
    return x <= LDW_PLATFORM_EDGE_X && y >= LDW_PLATFORM_SOUTH_Y && y <= LDW_PLATFORM_NORTH_Y;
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
    if (!state || (boss->GetVictim() == bot && !boss->HasAura(SPELL_LDW_MANA_BARRIER)))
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
    Player* bot = botAI->GetBot();
    if (!IsTankPlayer(bot))
        return false;

    Creature* add = LdwDeformedOn(botAI);
    RaidObs::NoteDerived(bot, "ldw.kite", add ? "1" : "0");
    return add && bot->GetExactDist2d(add) <= add->GetMeleeRange(bot) + LDW_KITE_MARGIN;
}

std::optional<uint32> LdwKiteLeadMs(PlayerbotAI* botAI)
{
    Creature* add = LdwDeformedOn(botAI);
    if (!add)
        return std::nullopt;

    Player* bot = botAI->GetBot();
    float const gap = std::max(0.0f, bot->GetExactDist2d(add) - add->GetMeleeRange(bot) - LDW_KITE_MARGIN);
    float const speed = add->GetSpeed(MOVE_RUN);
    return speed > 0.0f ? static_cast<uint32>(gap / speed * IN_MILLISECONDS) : 0;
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
    std::vector<LdwHazard> const hazards = LdwHazardsFor(botAI);
    for (LdwHazard const& hazard : hazards)
        circles.push_back({hazard.pos, hazard.clear});

    Position const from = bot->GetPosition();
    EncounterHelpers::HazardCircle const contact{add->GetPosition(),
                                                 std::min(reach, std::max(0.0f, add->GetExactDist2d(from) - 0.5f))};
    auto accept = [&from, &contact](float x, float y)
    {
        Position const to(x, y, from.GetPositionZ());
        return to.GetExactDist2d(ICC_LDW_HOME) <= LDW_ROOM_RADIUS &&
               to.GetExactDist2d(LDW_ROOM_CENTER) <= LDW_KITE_OPEN && !OnPlatform(x, y) &&
               !EncounterHelpers::SegmentCrossesCircle(from, to, contact);
    };

    Position prefer = from;
    LdwTankJob const job = LdwJobOf(bot, boss, BotTanks(bot));
    if (job == LdwTankJob::Low || job == LdwTankJob::High)
        prefer = LDW_KITE_ANCHORS[job == LdwTankJob::High ? 1 : 0];
    else if (job == LdwTankJob::Spare)
        prefer = from.GetExactDist2d(LDW_KITE_ANCHORS[0]) <= from.GetExactDist2d(LDW_KITE_ANCHORS[1])
                     ? LDW_KITE_ANCHORS[0]
                     : LDW_KITE_ANCHORS[1];

    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, circles, LDW_KITE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f, &prefer, accept);
    if (!LdwIsEmpty(spot))
        return spot;

    return FindLdwChaserEscape(bot, add, reach, reach + LDW_KITE_HOP, hazards);
}
}
