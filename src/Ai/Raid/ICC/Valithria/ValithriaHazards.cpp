/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaHazards.h"

#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaKite.h"

using namespace EncounterHelpers;

namespace IccValithria
{
namespace
{
constexpr int32 BURST_HEALTH_PCT = 15;
constexpr float DODGE_SWEEP = 20.0f;

std::vector<HazardCircle> Hazards(VdState const& st, Player* bot, bool voids)
{
    std::vector<HazardCircle> hazards;
    uint32 const now = getMSTime();
    for (auto const& [guid, column] : st.columns)
        if (ColumnLive(column, now))
            hazards.emplace_back(column.pos, COLUMN_RADIUS + CLEAR_PAD);

    for (Creature* zombie : Resolve(bot, st.zombies))
        if (ZombieDying(zombie))
            hazards.emplace_back(zombie->GetPosition(), BURST_RADIUS + CLEAR_PAD);

    if (voids)
        for (Position const& manaVoid : st.voids)
            hazards.emplace_back(manaVoid, VOID_RADIUS + CLEAR_PAD);

    return hazards;
}

bool ClearSpot(Player* bot, Creature* valithria, std::vector<HazardCircle> const& hazards, Position& spot)
{
    Position const from = bot->GetPosition();
    std::vector<HazardCircle> columns;
    for (HazardCircle const& hazard : hazards)
        if (hazard.second <= COLUMN_RADIUS + CLEAR_PAD)
            columns.push_back(hazard);

    auto const onFloor = [valithria](float x, float y)
    { return valithria->GetExactDist2d(x, y) <= VD_FLOOR_RADIUS; };
    auto const onFloorNoCrossing = [&](float x, float y)
    {
        if (!onFloor(x, y))
            return false;

        Position const to(x, y, from.GetPositionZ());
        for (HazardCircle const& column : columns)
            if (SegmentCrossesCircle(from, to, column))
                return false;

        return true;
    };

    Position found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f,
                                                       static_cast<float>(M_PI) / 8.0f, &from, onFloorNoCrossing);
    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  &from, onFloor);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        return false;

    spot = found;
    return true;
}
}

bool ColumnLive(Column const& column, uint32 now) { return getMSTimeDiff(column.seenMs, now) < COLUMN_LIVE_MS; }

bool ZombieDying(Creature* zombie)
{
    if (zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
        return false;

    uint32 const acidBurst = sSpellMgr->GetSpellIdForDifficulty(SPELL_ACID_BURST, zombie);
    return zombie->HealthBelowPct(BURST_HEALTH_PCT) || zombie->FindCurrentSpellBySpellId(acidBurst);
}

char const* Danger(VdState const& st, Player* bot)
{
    if (Dreaming(bot) || Kiting(st, bot))
        return nullptr;

    uint32 const now = getMSTime();
    for (auto const& [guid, column] : st.columns)
        if (ColumnLive(column, now) && bot->GetExactDist2d(column.pos) < COLUMN_RADIUS + DANGER_PAD)
            return "column";

    for (Creature* zombie : Resolve(bot, st.zombies))
        if (zombie->GetVictim() != bot && ZombieDying(zombie) &&
            bot->GetExactDist2d(zombie) < BURST_RADIUS + DANGER_PAD)
            return "burst";

    return nullptr;
}

bool InVoid(VdState const& st, Player* bot)
{
    if (bot->getPowerType() != POWER_MANA || Dreaming(bot) || Kiting(st, bot))
        return false;

    for (Position const& manaVoid : st.voids)
        if (bot->GetExactDist2d(manaVoid) < VOID_RADIUS + DANGER_PAD)
            return true;

    return false;
}

bool IsVdInDanger(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    char const* danger = Danger(*st, bot);
    if (!danger)
        NoteDerived(bot, "vd.dodge", "none");

    return danger != nullptr;
}

bool FindVdDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    char const* danger = st ? Danger(*st, bot) : nullptr;
    if (!danger)
        return false;

    if (!ClearSpot(bot, valithria, Hazards(*st, bot, bot->getPowerType() == POWER_MANA), spot))
    {
        NoteDerived(bot, "vd.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "vd.dodge", danger);
    return true;
}

bool GetVdVoidStep(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || bot->getPowerType() != POWER_MANA)
        return false;

    if (!InVoid(*st, bot) || Danger(*st, bot))
    {
        NoteDerived(bot, "vd.void", "none");
        return false;
    }

    if (!ClearSpot(bot, valithria, Hazards(*st, bot, true), spot))
    {
        NoteDerived(bot, "vd.void", "blocked");
        return false;
    }

    NoteDerived(bot, "vd.void", "step");
    return true;
}
}
