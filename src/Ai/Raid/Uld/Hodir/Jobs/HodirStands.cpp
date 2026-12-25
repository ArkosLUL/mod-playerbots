/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HodirStands.h"

#include <algorithm>
#include <cstdio>
#include <string>

#include "Creature.h"
#include "HodirIcicles.h"
#include "HodirShed.h"
#include "HodirStorm.h"
#include "HodirTanks.h"
#include "HodirTargets.h"
#include "HodirThreat.h"
#include "RaidObs.h"
#include "Timer.h"

namespace UldHodir
{
namespace
{
char const* StandRejected(Player* bot, Position const& stand, bool fire)
{
    Unit* hodir = ViewOf(bot).hodir;
    float const gap = stand.GetExactDist2d(hodir);
    if (gap < (fire ? ULDUAR_HODIR_RANGED_MIN_BOSS_GAP : hodir->GetMeleeRange(bot)) ||
        gap > ULDUAR_HODIR_CASTER_MAX_BOSS_GAP)
        return "noreach";

    return !fire && ThreatKeptOut(bot, stand) ? "threat" : nullptr;
}

std::string LatchBuffStand(Player* bot, std::vector<HodirBuffLatch> const& buffs, bool fire,
                           std::optional<HodirBuffLatch>& held)
{
    auto const isHeld = [&](HodirBuffLatch const& buff)
    {
        return fire ? buff.fire == held->fire
                    : buff.at.GetExactDist2d(&held->at) <= ULDUAR_HODIR_STARLIGHT_ZONE_MATCH;
    };
    if (held && std::ranges::any_of(buffs, isHeld))
    {
        char const* reject = StandRejected(bot, held->stand, fire);
        uint32 const now = getMSTime();
        if (!reject)
            held->rejectedSince = 0;
        else if (!held->rejectedSince)
            held->rejectedSince = now;

        if (!reject || getMSTimeDiff(held->rejectedSince, now) < ULDUAR_HODIR_STAND_REJECT_DROP_MS)
            return reject ? std::string("held ") + reject : std::string("stand ");
    }

    held.reset();
    std::string why = "none";
    float const farthest = bot->HasAura(SPELL_HODIR_STARLIGHT) || bot->HasAura(SPELL_HODIR_TOASTY_FIRE_AURA)
                               ? ULDUAR_HODIR_BUFF_WALK
                               : ULDUAR_HODIR_BUFF_WALK_UNBUFFED;
    float const ring = fire ? ULDUAR_HODIR_FIRE_STAND_RADIUS : ULDUAR_HODIR_STARLIGHT_STAND_RADIUS;
    for (HodirBuffLatch const& buff : buffs)
    {
        float const walk = bot->GetExactDist2d(&buff.at);
        if (held && walk >= bot->GetExactDist2d(&held->at))
            continue;

        if (walk > farthest + (fire ? ring : 0.0f))
        {
            why = "far";
            continue;
        }

        Position const stand = fire && walk <= ring ? bot->GetPosition()
                                                    : FloorAhead(bot, buff.at, BearingTo(buff.at, *bot), ring);
        char const* reject =
            fire && bot->GetExactDist2d(&stand) > farthest ? "far" : StandRejected(bot, stand, fire);
        if (reject)
            why = reject;
        else
            held = HodirBuffLatch{buff.fire, buff.at, stand};
    }
    return held ? "stand " : why;
}

std::optional<HodirAnchor> StarlightStand(Player* bot)
{
    std::vector<HodirBuffLatch> zones;
    for (Position const& zone : StarlightZones(bot))
        zones.push_back({ObjectGuid::Empty, zone, {}});

    std::optional<HodirBuffLatch>& held = Mine(bot).starlight;
    std::string const found = LatchBuffStand(bot, zones, false, held);
    bool const stands = found == "stand ";
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "hodir.starlight", stands ? found + RaidObs::DescribeDerived(held->at) : found);

    return stands ? std::optional(HodirAnchor{held->stand, ULDUAR_HODIR_STARLIGHT_STAND_TOLERANCE}) : std::nullopt;
}

std::optional<HodirAnchor> FireStand(Player* bot)
{
    std::vector<HodirBuffLatch> fires;
    for (Creature* fire : CreaturesNear(bot))
        if (fire->GetEntry() == NPC_TOASTY_FIRE)
            fires.push_back({fire->GetGUID(), fire->GetPosition(), {}});

    std::optional<HodirBuffLatch>& held = Mine(bot).fireStand;
    std::string const found = LatchBuffStand(bot, fires, true, held);
    bool const stands = found == "stand ";
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "hodir.firestand",
                             stands ? found + RaidObs::DescribeAssignment(held->fire) : held ? found : "none");

    return stands ? std::optional(HodirAnchor{held->stand, ULDUAR_HODIR_FIRE_STAND_TOLERANCE}) : std::nullopt;
}

std::optional<HodirAnchor> FindAnchor(Player* bot)
{
    if (!ViewOf(bot).hodir)
        return std::nullopt;

    if (TankSeatOf(bot) != TankSeat::None)
    {
        HodirHoldLatch const* hold = HoldOf(bot);
        return hold ? std::optional(HodirAnchor{TankSpot(bot, *hold), ULDUAR_HODIR_TANK_HOLD_TOLERANCE}) : std::nullopt;
    }

    if (!ViewOf(bot).ranged)
        return std::nullopt;

    char const* kind = "starlight";
    std::optional<HodirAnchor> anchor = StarlightStand(bot);
    if (!anchor)
    {
        kind = "fire";
        anchor = FireStand(bot);
    }
    NoteDerived(bot, "hodir.stand", anchor ? kind : "none");
    return anchor;
}

std::optional<HodirAnchor> const& AnchorOf(Player* bot)
{
    HodirView& view = ViewOf(bot);
    if (view.anchor)
        return *view.anchor;

    std::optional<HodirAnchor> const& anchor = view.anchor.emplace(FindAnchor(bot));
    if (RaidObs::Active())
    {
        char suffix[16] = "";
        if (anchor)
            snprintf(suffix, sizeof(suffix), " ~%.1f", anchor->tolerance);

        RaidObs::NoteDerived(bot, "hodir.anchor", anchor ? RaidObs::DescribeDerived(anchor->at) + suffix : "none");
    }
    return anchor;
}

bool IsCaster(Player* ally) { return PlayerbotAI::IsRanged(ally) || PlayerbotAI::IsHeal(ally); }
}

std::optional<Position> DodgePreference(Player* bot)
{
    HodirView const& view = ViewOf(bot);
    if (!view.ranged)
        return view.hodir ? std::optional(view.hodir->GetPosition()) : std::nullopt;

    std::optional<HodirAnchor> const& anchor = AnchorOf(bot);
    return anchor ? std::optional(anchor->at) : std::nullopt;
}

std::vector<HazardCircle> StandHazards(Player* bot, bool casters, float declump, IcicleBerth berth)
{
    std::vector<HazardCircle> hazards = IcicleHazards(bot, berth);
    for (Player* ally : AlliesNear(bot))
        if ((!casters || IsCaster(ally)) && bot->GetExactDist2d(ally) <= ULDUAR_HODIR_DODGE_LEASH)
            hazards.emplace_back(ally->GetPosition(), declump);

    HodirView const& view = ViewOf(bot);
    if (view.hodir && (casters || view.ranged))
        hazards.emplace_back(view.hodir->GetPosition(), ULDUAR_HODIR_RANGED_MIN_BOSS_GAP);

    return hazards;
}

bool StandWalkDue(Player* bot)
{
    HodirView const& view = ViewOf(bot);
    if (!view.engaged || bot->HasAura(SPELL_HODIR_FLASH_FREEZE_TRAPPED))
        return false;

    Unit* target = view.ranged && !view.heal ? CurrentTargetOf(bot) : nullptr;
    if (IsIceBlock(target) && target->IsAlive())
    {
        NoteDerived(bot, "hodir.stand", "block");
        return false;
    }

    if (ShelterWalkDue(bot) || IcicleDodgeDue(bot) || BitingColdShedArmed(bot) || StormCloudSpreadDue(bot) ||
        StormGatherOf(bot))
        return false;

    if (std::optional<HodirAnchor> const& anchor = AnchorOf(bot))
        return !WalkCrossesIcicle(bot, anchor->at, CLEAR_OF_ICICLES) &&
               bot->GetExactDist2d(&anchor->at) > anchor->tolerance;

    if (!view.ranged)
        return false;

    float const gap = bot->GetExactDist2d(view.hodir);
    return gap < ULDUAR_HODIR_RANGED_MIN_BOSS_GAP || gap > ULDUAR_HODIR_CASTER_MAX_BOSS_GAP ||
           std::ranges::any_of(AlliesNear(bot),
                               [bot](Player* ally) {
                                   return IsCaster(ally) &&
                                          bot->GetExactDist2d(ally) < ULDUAR_HODIR_DECLUMP_RADIUS;
                               });
}

bool WalkToStand(RaidWalkAction& act, Player* bot)
{
    if (std::optional<HodirAnchor> const& anchor = AnchorOf(bot))
        return bot->GetExactDist2d(&anchor->at) > anchor->tolerance && act.WalkTo(anchor->at);

    Unit* hodir = ViewOf(bot).hodir;
    Position const dest = ClearSpot(
        bot, StandHazards(bot, true, ULDUAR_HODIR_DECLUMP_RADIUS, CLEAR_OF_ICICLES), ULDUAR_HODIR_CASTER_MAX_BOSS_GAP,
        ULDUAR_HODIR_SWEEP_STEP, std::nullopt, [hodir](float x, float y)
        { return !hodir || hodir->GetExactDist2d(x, y) <= ULDUAR_HODIR_CASTER_MAX_BOSS_GAP; });
    if (IsEmptyPosition(dest))
        return false;

    act.ReleaseStalledWalk(ULDUAR_HODIR_STALL_MS);
    return act.WalkTo(dest);
}
}
