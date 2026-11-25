/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UldHodirStands.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <list>
#include <string>
#include <unordered_map>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "UldHodirCommon.h"
#include "UldHodirIcicles.h"
#include "UldHodirShed.h"
#include "UldHodirState.h"
#include "UldHodirStorm.h"
#include "UldHodirTanks.h"

using namespace EncounterHelpers;

namespace UldHodir
{
static float HodirBuffWalk(Player* bot)
{
    return bot->HasAura(SPELL_HODIR_STARLIGHT) || bot->HasAura(SPELL_HODIR_TOASTY_FIRE_AURA)
               ? ULDUAR_HODIR_BUFF_WALK
               : ULDUAR_HODIR_BUFF_WALK_UNBUFFED;
}

static bool FindHodirStarlightStand(PlayerbotAI* botAI, Player* bot, Position& out)
{
    std::unordered_map<ObjectGuid, HodirStarlightLatch>& latched = HodirLatchesFor(bot).starlight;

    std::vector<Position> const zones =
        GetDynamicObjectPositions(bot, ULDUAR_HODIR_STARLIGHT_SEARCH_RADIUS, SPELL_HODIR_STARLIGHT);
    if (zones.empty())
    {
        latched.erase(bot->GetGUID());

        if (RaidObs::Active())
            RaidObs::NoteDerived(bot, "hodir.starlight", "none");

        return false;
    }

    Unit* hodir = GetHodir(botAI);

    char const* how = "none";

    auto standRejects = [&](Position const& stand) -> char const*
    {
        if (hodir)
        {
            float const gap = stand.GetExactDist2d(hodir);
            if (gap < hodir->GetMeleeRange(bot) || gap > ULDUAR_HODIR_CASTER_MAX_BOSS_GAP)
                return "noreach";
        }

        return nullptr;
    };

    auto held = latched.find(bot->GetGUID());
    if (held != latched.end())
    {
        bool stillUp = false;
        for (Position const& zone : zones)
        {
            if (zone.GetExactDist2d(&held->second.zone) <= ULDUAR_HODIR_STARLIGHT_ZONE_MATCH)
            {
                stillUp = true;
                break;
            }
        }

        if (stillUp)
        {
            if (char const* reject = standRejects(held->second.stand))
            {
                uint32 const now = getMSTime();
                if (!held->second.rejectedSince)
                    held->second.rejectedSince = now;

                if (getMSTimeDiff(held->second.rejectedSince, now) < ULDUAR_HODIR_STAND_REJECT_DROP_MS)
                {
                    if (RaidObs::Active())
                        RaidObs::NoteDerived(bot, "hodir.starlight", std::string("held ") + reject);

                    return false;
                }
            }
            else
            {
                held->second.rejectedSince = 0;
                out = held->second.stand;

                if (RaidObs::Active())
                    RaidObs::NoteDerived(bot, "hodir.starlight",
                                         "stand " + RaidObs::DescribeDerived(held->second.zone));

                return true;
            }
        }

        latched.erase(held);
    }

    bool found = false;
    float bestWalk = 0.0f;
    Position bestZone;

    for (Position const& zone : zones)
    {
        float const walk = bot->GetExactDist2d(&zone);
        if (walk > HodirBuffWalk(bot))
        {
            if (!found)
                how = "far";

            continue;
        }

        if (found && walk >= bestWalk)
            continue;

        float const bearing = std::atan2(bot->GetPositionY() - zone.GetPositionY(),
                                         bot->GetPositionX() - zone.GetPositionX());

        Position const stand = ValidateStaticFloorPoint(
            bot, Position(zone.GetPositionX() + std::cos(bearing) * ULDUAR_HODIR_STARLIGHT_STAND_RADIUS,
                          zone.GetPositionY() + std::sin(bearing) * ULDUAR_HODIR_STARLIGHT_STAND_RADIUS,
                          zone.GetPositionZ()));

        if (char const* reject = standRejects(stand))
        {
            if (!found)
                how = reject;

            continue;
        }

        out = stand;
        bestZone = zone;
        bestWalk = walk;
        found = true;
    }

    if (found)
        latched[bot->GetGUID()] = HodirStarlightLatch{bestZone, out};

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "hodir.starlight",
                             found ? "stand " + RaidObs::DescribeDerived(bestZone) : std::string(how));

    return found;
}

static bool FindHodirFireStand(PlayerbotAI* botAI, Player* bot, Position& out)
{
    std::unordered_map<ObjectGuid, HodirFireLatch>& latched = HodirLatchesFor(bot).fireStand;

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_TOASTY_FIRE, ULDUAR_HODIR_ROOM_SEARCH_RADIUS);

    Unit* hodir = GetHodir(botAI);

    auto standRejects = [&](Position const& stand)
    {
        if (!hodir)
            return false;

        float const gap = stand.GetExactDist2d(hodir);
        return gap < ULDUAR_HODIR_RANGED_MIN_BOSS_GAP || gap > ULDUAR_HODIR_CASTER_MAX_BOSS_GAP;
    };

    auto standFor = [&](Creature* fire)
    {
        float const gap = bot->GetExactDist2d(fire);
        if (gap <= ULDUAR_HODIR_FIRE_STAND_RADIUS)
            return bot->GetPosition();

        float const bearing = std::atan2(bot->GetPositionY() - fire->GetPositionY(),
                                         bot->GetPositionX() - fire->GetPositionX());
        return ValidateStaticFloorPoint(
            bot, Position(fire->GetPositionX() + std::cos(bearing) * ULDUAR_HODIR_FIRE_STAND_RADIUS,
                          fire->GetPositionY() + std::sin(bearing) * ULDUAR_HODIR_FIRE_STAND_RADIUS,
                          fire->GetPositionZ()));
    };

    auto held = latched.find(bot->GetGUID());
    if (held != latched.end())
    {
        bool const burning = std::any_of(found.begin(), found.end(), [&](Creature* fire)
                                         { return fire && fire->IsAlive() && fire->GetGUID() == held->second.fire; });
        if (burning && !standRejects(held->second.stand))
        {
            held->second.rejectedSince = 0;
            out = held->second.stand;

            if (RaidObs::Active())
                RaidObs::NoteDerived(bot, "hodir.firestand", "stand " + RaidObs::DescribeAssignment(held->second.fire));

            return true;
        }

        if (burning)
        {
            uint32 const now = getMSTime();
            if (!held->second.rejectedSince)
                held->second.rejectedSince = now;

            if (getMSTimeDiff(held->second.rejectedSince, now) < ULDUAR_HODIR_STAND_REJECT_DROP_MS)
            {
                if (RaidObs::Active())
                    RaidObs::NoteDerived(bot, "hodir.firestand", "held noreach");

                return false;
            }
        }

        latched.erase(held);
    }

    bool picked = false;
    float bestWalk = 0.0f;
    ObjectGuid bestFire;

    for (Creature* fire : found)
    {
        if (!fire || !fire->IsAlive())
            continue;

        float const walk = bot->GetExactDist2d(fire);
        if (walk > HodirBuffWalk(bot) + ULDUAR_HODIR_FIRE_STAND_RADIUS)
            continue;

        if (picked && walk >= bestWalk)
            continue;

        Position const stand = standFor(fire);
        if (bot->GetExactDist2d(&stand) > HodirBuffWalk(bot) || standRejects(stand))
            continue;

        out = stand;
        bestFire = fire->GetGUID();
        bestWalk = walk;
        picked = true;
    }

    if (picked)
        latched[bot->GetGUID()] = HodirFireLatch{bestFire, out};

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "hodir.firestand",
                             picked ? "stand " + RaidObs::DescribeAssignment(bestFire) : std::string("none"));

    return picked;
}

bool GetHodirDodgePreference(PlayerbotAI* botAI, Player* bot, Position& out)
{
    if (!PlayerbotAI::IsMelee(bot))
    {
        float tolerance = 0.0f;
        return GetHodirAnchor(botAI, bot, out, tolerance);
    }

    Unit* boss = GetHodir(botAI);
    if (!boss)
        return false;

    out = boss->GetPosition();
    return true;
}

static bool DeriveHodirAnchor(PlayerbotAI* botAI, Player* bot, Position& out, float& tolerance)
{
    if (!GetHodir(botAI))
        return false;

    bool const mainTank = PlayerbotAI::IsMainTank(bot);
    if (mainTank || PlayerbotAI::IsAssistTankOfIndex(bot, 0, true))
    {
        HodirHoldLatch const* hold = DeriveHodirHold(botAI, bot);
        if (!hold)
            return false;

        out = HodirTankSpot(bot, GetHodir(botAI), *hold, !mainTank);
        tolerance = ULDUAR_HODIR_TANK_HOLD_TOLERANCE;
        return true;
    }

    if (!PlayerbotAI::IsRanged(bot))
        return false;

    bool found = false;
    char const* kind = "none";
    Position stand;
    if (FindHodirStarlightStand(botAI, bot, stand))
    {
        out = stand;
        tolerance = ULDUAR_HODIR_STARLIGHT_STAND_TOLERANCE;
        kind = "starlight";
        found = true;
    }
    else if (FindHodirFireStand(botAI, bot, stand))
    {
        out = stand;
        tolerance = ULDUAR_HODIR_FIRE_STAND_TOLERANCE;
        kind = "fire";
        found = true;
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "hodir.stand", kind);

    return found;
}

bool GetHodirAnchor(PlayerbotAI* botAI, Player* bot, Position& out, float& tolerance)
{
    bool const found = DeriveHodirAnchor(botAI, bot, out, tolerance);

    if (RaidObs::Active())
    {
        std::string value = "none";
        if (found)
        {
            char suffix[16];
            snprintf(suffix, sizeof(suffix), " ~%.1f", tolerance);
            value = RaidObs::DescribeDerived(out) + suffix;
        }

        RaidObs::NoteDerived(bot, "hodir.anchor", value);
    }

    return found;
}

bool IsHodirStandWalkDue(PlayerbotAI* botAI, Player* bot)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    if (!IsHodirEngaged(botAI))
        return false;

    if (bot->HasAura(SPELL_HODIR_FLASH_FREEZE_TRAPPED))
        return false;

    if (PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot))
    {
        Unit* target = AI_VALUE(Unit*, "current target");
        if (target && target->IsAlive() &&
            (target->GetEntry() == NPC_HODIR_FLASH_FREEZE_BLOCK || target->GetEntry() == NPC_HODIR_FLASH_FREEZE_PLAYER))
        {
            if (RaidObs::Active())
                RaidObs::NoteDerived(bot, "hodir.stand", "block");

            return false;
        }
    }

    if (IsHodirShelterWalkDue(botAI, bot))
        return false;

    if (IsHodirIcicleDodgeDue(botAI, bot))
        return false;

    if (IsHodirBitingColdShedArmed(botAI, bot))
        return false;

    if (IsHodirStormCloudSpreadDue(botAI, bot))
        return false;

    HodirStormGather gather;
    if (GetHodirStormGather(botAI, bot, gather))
        return false;

    Position anchor;
    float tolerance = 0.0f;
    if (GetHodirAnchor(botAI, bot, anchor, tolerance))
    {
        if (IsHodirWalkThroughLiveIcicle(bot, anchor, ULDUAR_HODIR_ICE_SHARDS_CLEAR,
                                         ULDUAR_HODIR_BIG_SHARDS_CLEAR))
            return false;

        return bot->GetExactDist2d(&anchor) > tolerance;
    }

    if (!PlayerbotAI::IsRanged(bot))
        return false;

    Unit* hodir = GetHodir(botAI);
    if (hodir && bot->GetExactDist2d(hodir) < ULDUAR_HODIR_RANGED_MIN_BOSS_GAP)
        return true;

    if (hodir && bot->GetExactDist2d(hodir) > ULDUAR_HODIR_CASTER_MAX_BOSS_GAP)
        return true;

    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "nearest friendly players"))
    {
        Unit* ally = botAI->GetUnit(guid);
        if (!ally || ally == bot || !ally->IsAlive() || !ally->IsPlayer())
            continue;

        if (!PlayerbotAI::IsRanged(ally->ToPlayer()) && !PlayerbotAI::IsHeal(ally->ToPlayer()))
            continue;

        if (bot->GetExactDist2d(ally) < ULDUAR_HODIR_DECLUMP_RADIUS)
            return true;
    }

    return false;
}

Position FindHodirRangedSpot(PlayerbotAI* botAI, Player* bot)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    std::vector<HazardCircle> hazards;

    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "nearest friendly players"))
    {
        Unit* ally = botAI->GetUnit(guid);
        if (!ally || ally == bot || !ally->IsAlive() || !ally->IsPlayer())
            continue;

        if (!PlayerbotAI::IsRanged(ally->ToPlayer()) && !PlayerbotAI::IsHeal(ally->ToPlayer()))
            continue;

        if (bot->GetExactDist2d(ally) <= ULDUAR_HODIR_DODGE_LEASH)
            hazards.emplace_back(ally->GetPosition(), ULDUAR_HODIR_DECLUMP_RADIUS);
    }

    for (HazardCircle const& icicle : CollectHodirIcicleHazards(bot, ULDUAR_HODIR_ROOM_SEARCH_RADIUS,
                                                               ULDUAR_HODIR_ICE_SHARDS_CLEAR,
                                                               ULDUAR_HODIR_BIG_SHARDS_CLEAR))
        hazards.push_back(icicle);

    Unit* hodir = GetHodir(botAI);
    if (hodir)
        hazards.emplace_back(hodir->GetPosition(), ULDUAR_HODIR_RANGED_MIN_BOSS_GAP);

    auto inBand = [&](float x, float y)
    { return !hodir || hodir->GetExactDist2d(x, y) <= ULDUAR_HODIR_CASTER_MAX_BOSS_GAP; };

    Position const dest = FindNearestPositionClearOfHazards(
        bot, hazards, ULDUAR_HODIR_CASTER_MAX_BOSS_GAP, ULDUAR_HODIR_SWEEP_STEP, ULDUAR_HODIR_SWEEP_ANGLE_STEP, nullptr,
        inBand);

    return dest;
}
}
