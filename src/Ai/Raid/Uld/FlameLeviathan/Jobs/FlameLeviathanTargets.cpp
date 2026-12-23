/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FlameLeviathanTargets.h"

#include <cmath>
#include <vector>

#include "AiObjectContext.h"
#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "UldScripts.h"
#include "Unit.h"

namespace UldFlameLeviathan
{
namespace
{
Unit* NearestFightingHostile(FlameLeviathanSight& sight, Unit* vehicleBase)
{
    PlayerbotAI* botAI = sight.BotAI();
    Unit* nearest = nullptr;
    for (auto const& guid : sight.PossibleTargets())
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive() || !unit->IsInCombat())
            continue;

        uint32 const entry = unit->GetEntry();
        if (entry == NPC_FLAME_LEVIATHAN || entry == NPC_FL_TURRET || entry == NPC_FL_DEFENSE_TURRET)
            continue;

        if (!nearest || vehicleBase->GetExactDist(unit) < vehicleBase->GetExactDist(nearest))
            nearest = unit;
    }

    return nearest;
}

// speed and elevation must match PlayerbotAI::CastVehicleSpell
float VehicleShotSeconds(Unit* from, Position const& at)
{
    float const dist = from->GetExactDist(&at);
    float const elevation = dist >= 110.0f ? 1.0f : std::pow((dist + 10.0f) / 120.0f, 2.0f);
    return from->GetExactDist2d(&at) / (30.0f * std::cos(elevation));
}

FlameLeviathanLiftShot LeadLift(Unit* from, Unit* lift)
{
    Position aim = lift->GetPosition();
    float seconds = VehicleShotSeconds(from, aim);
    if (lift->isMoving())
        for (uint8 pass = 0; pass < 2; ++pass)
        {
            float const lead = lift->GetSpeed(MOVE_RUN) * seconds;
            aim.Relocate(lift->GetPositionX() + std::cos(lift->GetOrientation()) * lead,
                         lift->GetPositionY() + std::sin(lift->GetOrientation()) * lead, lift->GetPositionZ(),
                         lift->GetOrientation());
            seconds = VehicleShotSeconds(from, aim);
        }

    return {lift, aim, static_cast<uint32>(seconds * IN_MILLISECONDS)};
}
}

Unit* FlameLeviathanWeaponTarget(PlayerbotAI* botAI, Player* bot, Unit* vehicleBase)
{
    FlameLeviathanSight sight(botAI);
    return FlameLeviathanWeaponTarget(sight, bot, vehicleBase);
}

Unit* FlameLeviathanBestAdd(PlayerbotAI* botAI, Unit* from, float minRange, float maxRange, float splash,
                            Position const* around, float aroundRadius)
{
    if (!botAI || !from)
        return nullptr;

    FlameLeviathanSight sight(botAI);
    return FlameLeviathanBestAdd(sight, from, minRange, maxRange, splash, around, aroundRadius);
}

std::optional<FlameLeviathanLiftShot> FlameLeviathanMechanolift(
    FlameLeviathanSight& sight, Unit* from, std::unordered_map<ObjectGuid, FlameLeviathanFlight> const& rockets)
{
    PlayerbotAI* botAI = sight.BotAI();
    Position const centre = FlameLeviathanArenaCentre();
    for (auto const& guid : sight.PossibleTargets())
    {
        if (guid.GetEntry() != NPC_FL_MECHANOLIFT)
            continue;

        auto const rocket = rockets.find(guid);
        if (rocket != rockets.end() && rocket->second.Flying())
            continue;

        Unit* unit = botAI->GetUnit(guid);
        if (!unit || unit->GetEntry() != NPC_FL_MECHANOLIFT || !unit->IsAlive())
            continue;

        FlameLeviathanLiftShot const shot = LeadLift(from, unit);
        if (!FlameLeviathanInArena(shot.aim) ||
            (shot.aim.GetExactDist2d(&centre) > ULDUAR_FL_LIFT_DROP_RADIUS && shot.aim.HasInArc(float(M_PI), &centre)))
            continue;

        return shot;
    }

    return std::nullopt;
}

Unit* FlameLeviathanWeaponTarget(FlameLeviathanSight& sight, Player* bot, Unit* vehicleBase)
{
    PlayerbotAI* botAI = sight.BotAI();
    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* boss = FlameLeviathanBoss(botAI);

    Unit* add = nullptr;
    GuidVector attackers = context->GetValue<GuidVector>("attackers")->Get();
    for (auto const& guid : attackers)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
            continue;

        uint32 const entry = unit->GetEntry();
        if (entry == NPC_FL_TURRET || entry == NPC_FL_DEFENSE_TURRET || entry == NPC_FLAME_LEVIATHAN)
            continue;

        if (!add || bot->GetExactDist(add) > bot->GetExactDist(unit))
            add = unit;
    }

    Unit* target = boss && boss->IsInCombat() ? boss : add;

    if (!target)
        target = NearestFightingHostile(sight, vehicleBase);

    return target;
}

Unit* FlameLeviathanFrozenVehicle(Player* bot, Unit* from, float minRange, float maxRange)
{
    Group* group = bot ? bot->GetGroup() : nullptr;
    if (!group || !from)
        return nullptr;

    Unit* best = nullptr;
    float bestDist = maxRange;

    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (!member || !member->IsAlive())
            continue;

        Unit* base = FlameLeviathanRiddenVehicle(member);
        if (!base || base == from || !base->HasAura(SPELL_FL_HODIRS_FURY_STUN))
            continue;

        float const dist = from->GetExactDist2d(base);
        if (dist < minRange || dist > bestDist)
            continue;

        best = base;
        bestDist = dist;
    }

    return best;
}

static bool FlameLeviathanHeldByAnotherPost(Unit* add, Unit* from)
{
    Unit* victim = add->GetVictim();
    if (!victim || victim->GetEntry() != NPC_SALVAGED_SIEGE_ENGINE)
        return false;

    if (from == victim || from->GetVehicleBase() == victim)
        return false;

    bool posted = false;
    for (uint8 i = 0; i < ULDUAR_FL_ARENA_CORNERS.size(); ++i)
        if (victim->GetExactDist2d(FlameLeviathanCornerPostPoint(i)) <= ULDUAR_FL_CORNER_HOLD_RADIUS)
        {
            posted = true;
            break;
        }

    if (!posted)
        return false;

    if (add->GetExactDist2d(victim) >= ULDUAR_FL_FIRE_CANNON_MIN_RANGE)
        return true;

    return FlameLeviathanInCone(victim, add, ULDUAR_FL_RAM_CONE_HALF_ANGLE, ULDUAR_FL_RAM_CONE_RADIUS);
}

Unit* FlameLeviathanBestAdd(FlameLeviathanSight& sight, Unit* from, float minRange, float maxRange, float splash,
                            Position const* around, float aroundRadius)
{
    if (!from)
        return nullptr;

    PlayerbotAI* botAI = sight.BotAI();
    std::vector<Unit*> adds;
    for (auto const& guid : sight.PossibleTargets())
    {
        if (guid.GetEntry() != NPC_FL_WRITHING_LASHER && guid.GetEntry() != NPC_FL_WARD_OF_LIFE)
            continue;

        Unit* unit = botAI->GetUnit(guid);
        if (!unit || !unit->IsAlive())
            continue;

        uint32 const entry = unit->GetEntry();
        if (entry == NPC_FL_WRITHING_LASHER || entry == NPC_FL_WARD_OF_LIFE)
            adds.push_back(unit);
    }

    Unit* best = nullptr;
    uint32 bestCluster = 0;
    float bestDist = 0.0f;

    for (Unit* add : adds)
    {
        float const dist = from->GetExactDist2d(add);
        if (dist < minRange || dist > maxRange)
            continue;

        if (around && add->GetExactDist2d(*around) > aroundRadius)
            continue;

        if (FlameLeviathanHeldByAnotherPost(add, from))
            continue;

        uint32 cluster = 0;
        if (splash > 0.0f)
            for (Unit* other : adds)
                if (add->GetExactDist2d(other) <= splash)
                    ++cluster;

        if (!best || cluster > bestCluster || (cluster == bestCluster && dist < bestDist))
        {
            best = add;
            bestCluster = cluster;
            bestDist = dist;
        }
    }

    return best;
}

bool FlameLeviathanCrateTaken(Player* bot, Unit* crate)
{
    FlameLeviathanState const* state = FlameLeviathanStateOf(bot);
    return crate->GetVehicle() || (state && state->cratesTaken.count(crate->GetGUID()));
}
}
