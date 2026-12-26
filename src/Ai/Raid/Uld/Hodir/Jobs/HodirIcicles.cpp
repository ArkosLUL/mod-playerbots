/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HodirIcicles.h"

#include <algorithm>

#include "Creature.h"
#include "HodirShed.h"
#include "HodirStands.h"
#include "TemporarySummon.h"

namespace UldHodir
{
namespace
{
bool IsLethal(Creature* icicle)
{
    TempSummon* summon = icicle->ToTempSummon();
    uint32 const remaining = summon ? summon->GetTimer() : 0;
    return !remaining || remaining > ULDUAR_HODIR_ICICLE_SPENT_MS;
}

float ShelterPark(Creature* shelter)
{
    return shelter->GetEntry() == NPC_HODIR_ICICLE_DRIFT ? ULDUAR_HODIR_BIG_SHARDS_CLEAR
                                                         : ULDUAR_HODIR_SAFE_AREA_TOLERANCE;
}

Creature* FindShelter(Player* bot)
{
    bool const freezing = ViewOf(bot).freezing;
    auto const shelters = [freezing](Creature* icicle)
    {
        return icicle->GetEntry() == NPC_SNOWPACKED_ICICLE ||
               (freezing && icicle->GetEntry() == NPC_HODIR_ICICLE_DRIFT && IsLethal(icicle));
    };

    ObjectGuid& latched = Mine(bot).shelter;
    std::vector<Creature*> const& creatures = CreaturesNear(bot);
    Creature* shelter = NearestTo(
        bot, creatures, [&](Creature* icicle) { return icicle->GetGUID() == latched && shelters(icicle); });
    if (!shelter)
        shelter = NearestTo(bot, creatures, shelters);

    latched = shelter ? shelter->GetGUID() : ObjectGuid::Empty;
    NoteDerivedUnit(bot, "hodir.shelter", "", shelter);
    return shelter;
}
}

std::vector<HazardCircle> IcicleHazards(Player* bot, IcicleBerth berth)
{
    std::vector<HazardCircle> hazards;
    for (Creature* icicle : CreaturesNear(bot))
    {
        bool const big = icicle->GetEntry() == NPC_HODIR_ICICLE_DRIFT;
        if ((big || icicle->GetEntry() == NPC_HODIR_ICICLE_SMALL) && IsLethal(icicle))
            hazards.emplace_back(icicle->GetPosition(), big ? berth.big : berth.small);
    }
    return hazards;
}

bool ClearOf(Position const& spot, std::vector<HazardCircle> const& hazards)
{
    return std::ranges::none_of(hazards, [&spot](HazardCircle const& hazard)
                                { return hazard.first.GetExactDist2d(&spot) < hazard.second; });
}

bool WalkCrossesIcicle(Player* bot, Position const& dest, IcicleBerth berth)
{
    return std::ranges::any_of(IcicleHazards(bot, berth), [&](HazardCircle const& icicle)
                               { return EncounterHelpers::SegmentCrossesCircle(bot->GetPosition(), dest, icicle); });
}

bool TargetBehindIcicle(Player* bot)
{
    HodirView const& view = ViewOf(bot);
    Unit* target = view.engaged && !view.tank && !view.heal ? CurrentTargetOf(bot) : nullptr;
    return target && WalkCrossesIcicle(bot, target->GetPosition(), OUT_OF_ICICLES);
}

Creature* ShelterOf(Player* bot)
{
    HodirView& view = ViewOf(bot);
    return view.hodir ? Once(view.shelter, [bot] { return FindShelter(bot); }) : nullptr;
}

bool InLandedShelter(Player* bot)
{
    Creature* shelter = ShelterOf(bot);
    return shelter && shelter->GetEntry() == NPC_SNOWPACKED_ICICLE &&
           bot->GetExactDist2d(shelter) <= ShelterPark(shelter);
}

bool ShelterWalkDue(Player* bot)
{
    Creature* shelter = ViewOf(bot).freezing ? ShelterOf(bot) : nullptr;
    return shelter && bot->GetExactDist2d(shelter) >
                          ShelterPark(shelter) + (ULDUAR_HODIR_SAFE_AREA_RELEASE - ULDUAR_HODIR_SAFE_AREA_TOLERANCE);
}

bool RunToShelter(RaidWalkAction& act, Player* bot)
{
    act.BreakPinningCast();
    CutShedHop(bot);

    Creature* shelter = ShelterOf(bot);
    if (!shelter)
        return false;

    act.ReleaseStalledWalk(ULDUAR_HODIR_STALL_MS);
    return act.MoveInside(bot->GetMapId(), shelter->GetPositionX(), shelter->GetPositionY(), shelter->GetPositionZ(),
                          ShelterPark(shelter), MovementPriority::MOVEMENT_COMBAT);
}

bool IcicleDodgeDue(Player* bot)
{
    HodirView const& view = ViewOf(bot);
    if (!view.hodir || view.tank)
        return false;

    auto const strikes = [bot](Creature* icicle)
    {
        if (icicle->GetEntry() == NPC_HODIR_ICICLE_SMALL)
            return bot->IsWithinDist(icicle, OUT_OF_ICICLES.small) && IsLethal(icicle);

        return icicle->GetEntry() == NPC_HODIR_ICICLE_DRIFT && bot->IsWithinDist(icicle, OUT_OF_ICICLES.big) &&
               IsLethal(icicle) &&
               !NearestCreature(bot, icicle, NPC_SNOWPACKED_ICICLE, ULDUAR_HODIR_SAFE_AREA_RADIUS);
    };
    return std::ranges::any_of(CreaturesNear(bot), strikes);
}

bool DodgeIcicle(RaidWalkAction& act, Player* bot)
{
    act.BreakPinningCast();
    CutShedHop(bot);

    HodirLeg& leg = Mine(bot).dodge;
    std::vector<HazardCircle> const hazards = IcicleHazards(bot, CLEAR_OF_ICICLES);
    if (hazards.empty())
    {
        leg = {};
        return false;
    }

    if (ClearOf(leg.dest, hazards))
    {
        if (bot->GetExactDist2d(&leg.dest) <= ULDUAR_HODIR_DODGE_ARRIVE)
            return false;

        if (KeepsLeg(bot, leg))
        {
            act.ReleaseStalledWalk(ULDUAR_HODIR_STALL_MS);
            return act.WalkTo(leg.dest, MovementPriority::MOVEMENT_FORCED);
        }
    }

    std::optional<Position> const preference = DodgePreference(bot);
    Position dest = ClearSpot(bot, hazards, ULDUAR_HODIR_DODGE_LEASH, ULDUAR_HODIR_SWEEP_STEP, preference);
    if (IsEmptyPosition(dest))
        dest = ClearSpot(bot, IcicleHazards(bot, OUT_OF_ICICLES), ULDUAR_HODIR_DODGE_LEASH * 2.0f,
                         ULDUAR_HODIR_SWEEP_STEP, preference);

    leg = LegTo(bot, dest);
    return !IsEmptyPosition(dest) && act.WalkTo(dest, MovementPriority::MOVEMENT_FORCED);
}
}
