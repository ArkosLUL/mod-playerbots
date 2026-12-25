/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaDrakesHazards.h"

#include <algorithm>
#include <list>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ObjectAccessor.h"
#include "SindragosaDrakesCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr float ICY_RADIUS = 7.0f;
constexpr float ICY_TRIGGER = ICY_RADIUS + 0.5f;
constexpr float ICY_CLEAR = 9.5f;
static_assert(ICY_CLEAR >= ICY_RADIUS + SG_DRAKE_STAND_PARK + 1.0f, "a parked bot must stay out of the impact");
constexpr uint32 BLAST_FLIGHT_MS = 4000;
constexpr float BLAST_LANDED = 3.0f;
constexpr float DODGE_SWEEP = 20.0f;
constexpr uint32 ROAR_FIRST_MS = 20000;
constexpr uint32 ROAR_NEXT_MS = 25000;
constexpr uint32 FEAR_LEAD_MS = 8000;
}

void ScanDrakes(DrakeState& st, Player* bot, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    st.puddles.clear();
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_SG_DRAKE_ICY_BLAST, SCAN_RANGE);
    for (Creature* puddle : found)
        if (puddle->IsAlive())
            st.puddles.push_back(puddle->GetPosition());

    auto const down = [&](Impact const& impact)
    {
        if (static_cast<int32>(impact.untilMs - now) <= 0)
            return true;

        return std::any_of(st.puddles.begin(), st.puddles.end(), [&](Position const& puddle)
                           { return puddle.GetExactDist2d(impact.spot) <= BLAST_LANDED; });
    };
    st.impacts.erase(std::remove_if(st.impacts.begin(), st.impacts.end(), down), st.impacts.end());

    Creature* rimefang = FightingDrake(bot, RIMEFANG);
    Spell* spell = nullptr;
    Unit* target = nullptr;
    bool casting = Casting(rimefang, SPELL_SG_DRAKE_ICY_BLAST, &spell);
    if (casting)
    {
        target = ObjectAccessor::GetUnit(*rimefang, spell->m_targets.GetUnitTargetGUID());
        if (spell->m_targets.HasDst())
            st.blastSpot = spell->m_targets.GetDstPos()->GetPosition();
        else if (target)
            st.blastSpot = target->GetPosition();
        else
            casting = false;
    }

    if (casting)
        st.blastTarget = target ? target->GetGUID() : ObjectGuid::Empty;
    else if (st.blastCasting)
        st.impacts.push_back({st.blastSpot, now + BLAST_FLIGHT_MS});

    st.blastCasting = casting;
}

void UpdateRoarClock(DrakeState& st, Player* bot, uint32 now)
{
    Creature* spinestalker = FightingDrake(bot, SPINESTALKER);
    if (!spinestalker)
    {
        st.roarClock = false;
        st.roarCasting = false;
        return;
    }

    if (!st.roarClock)
    {
        st.roarClock = true;
        st.roarDueMs = now + ROAR_FIRST_MS;
    }

    bool const casting = Casting(spinestalker, SPELL_SG_DRAKE_BELLOWING_ROAR);
    if (casting && !st.roarCasting)
        st.roarDueMs = now + ROAR_NEXT_MS;

    st.roarCasting = casting;
}

bool Fouled(DrakeState const& st, Position const& spot)
{
    auto const fouls = [&](Position const& hazard) { return hazard.GetExactDist2d(spot) < ICY_CLEAR; };
    return std::any_of(st.puddles.begin(), st.puddles.end(), fouls) ||
           std::any_of(st.impacts.begin(), st.impacts.end(),
                       [&](Impact const& impact) { return fouls(impact.spot); });
}

IcyKind StandingIn(DrakeState const& st, Player* bot)
{
    Position const pos = bot->GetPosition();
    if (st.blastCasting && st.blastTarget != bot->GetGUID() && st.blastSpot.GetExactDist2d(pos) < ICY_TRIGGER)
        return IcyKind::Blast;

    for (Impact const& impact : st.impacts)
        if (impact.spot.GetExactDist2d(pos) < ICY_TRIGGER)
            return IcyKind::Blast;

    for (Position const& puddle : st.puddles)
        if (puddle.GetExactDist2d(pos) < ICY_TRIGGER)
            return IcyKind::Puddle;

    return IcyKind::None;
}

bool IsSgDrakeInHazard(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    bool const inside = StandingIn(*st, bot) != IcyKind::None;
    if (!inside)
        NoteDerived(bot, "sg.drake.dodge", "none");

    return inside;
}

bool FindSgDrakeDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    DrakeState const* st = LiveDrakes(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    IcyKind const kind = StandingIn(*st, bot);
    if (kind == IcyKind::None)
        return false;

    std::vector<HazardCircle> hazards;
    for (Position const& puddle : st->puddles)
        hazards.emplace_back(puddle, ICY_CLEAR);
    for (Impact const& impact : st->impacts)
        hazards.emplace_back(impact.spot, ICY_CLEAR);
    if (st->blastCasting && st->blastTarget != bot->GetGUID())
        hazards.emplace_back(st->blastSpot, ICY_CLEAR);

    bool melee = false;
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Position const found = StepClearOf(bot, target, hazards, DODGE_SWEEP, melee);
    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "sg.drake.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "sg.drake.dodge", kind == IcyKind::Blast ? "blast" : "puddle");
    spot = found;
    return true;
}

bool IsSgSpinestalkerFearWindow(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    Creature* spinestalker = st ? FightingDrake(botAI->GetBot(), SPINESTALKER) : nullptr;
    if (!spinestalker || !st->roarClock)
        return false;

    return Casting(spinestalker, SPELL_SG_DRAKE_BELLOWING_ROAR) ||
           static_cast<int32>(st->roarDueMs - getMSTime()) <= static_cast<int32>(FEAR_LEAD_MS);
}
}
