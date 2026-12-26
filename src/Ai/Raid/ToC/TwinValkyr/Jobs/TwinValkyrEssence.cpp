/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrEssence.h"

#include <algorithm>

#include "EncounterHelpers.h"
#include "LastMovementValue.h"
#include "RaidObs.h"
#include "TwinValkyrCamp.h"
#include "TwinValkyrState.h"
#include "TwinValkyrVortex.h"
#include "TwinValkyrWalks.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr float NITRO_MIN_WALK = 15.0f;
constexpr float NEXT_PORTAL_DIST = 10.0f;
constexpr float PREPULL_PORTAL_CLEAR = 42.0f;

char const* ReasonName(TwinEssenceReason reason)
{
    constexpr std::array<char const*, 6> NAMES = {"none", "tank", "stack", "soak", "hold", "vortex"};
    return NAMES[static_cast<std::size_t>(reason)];
}

bool NearIdleTwin(Player* bot, TwinPortal const& portal)
{
    TwinView const& view = ViewOf(bot);
    return !view.fight->pull.engaged &&
           std::ranges::any_of(view.twins,
                               [&](Creature* twin)
                               {
                                   return twin && !twin->IsInCombat() &&
                                          twin->GetExactDist2d(portal.position) < PREPULL_PORTAL_CLEAR;
                               });
}

void BoostVortexWalk(Player* bot, Creature* portal)
{
    if (!FightOf(bot).pull.engaged || bot->HasAura(EncounterHelpers::NITRO_BOOSTS_SPEED_SPELL) ||
        !EncounterHelpers::NitroBoostsReady(bot))
        return;

    float const walk = bot->GetExactDist2d(portal);
    if (walk > NITRO_MIN_WALK && !VortexWalkFits(bot, walk) && EncounterHelpers::UseNitroBoosts(bot) &&
        RaidObs::Active())
        RaidObs::Note(bot, "tv.nitro", ReasonName(TwinEssenceReason::Vortex));
}
}

TwinEssenceWant BaseWantOf(Player* bot)
{
    TwinView const& view = ViewOf(bot);
    if (view.role != TwinTankRole::None)
        return {view.role == TwinTankRole::Eydis ? TwinColour::Light : TwinColour::Dark, TwinEssenceReason::Tank};

    TwinPull const& pull = view.fight->pull;
    if (view.stand.role == TwinStandRole::Soak)
        return {SoakColourOf(pull), TwinEssenceReason::Soak};

    return {pull.raid, TwinEssenceReason::Stack};
}

TwinEssenceWant const& WantOf(Player* bot)
{
    TwinView& view = ViewOf(bot);
    return Once(view.want,
                [&]() -> TwinEssenceWant
                {
                    TwinColour const vortex = view.fight->vortex;
                    if (!view.twins[1] && !view.twins[2])
                        return {};

                    if (vortex == TwinColour::None)
                        return BaseWantOf(bot);

                    if (view.role != TwinTankRole::None && view.held == OtherColour(vortex))
                        return {view.held, TwinEssenceReason::Hold};

                    return {vortex, TwinEssenceReason::Vortex};
                });
}

TwinEssenceWant const& NotedWant(Player* bot)
{
    TwinEssenceWant const& want = WantOf(bot);
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "tv.essence", std::string(ReasonName(want.reason)) + ":" + ColourName(want.colour));

    return want;
}

bool ClickDue(Player* bot, TwinEssenceWant const& want)
{
    return want.colour != TwinColour::None && want.colour != ViewOf(bot).held;
}

bool MustSwap(Player* bot, TwinEssenceWant const& want, bool urgentOnly)
{
    return (!urgentOnly || want.reason == TwinEssenceReason::Vortex) && ClickDue(bot, want);
}

Creature* EssencePortalOf(Player* bot, TwinColour colour, bool fastest)
{
    TwinFight const& fight = FightOf(bot);
    if (colour == TwinColour::None || !fight.valid)
        return nullptr;

    TwinStand const& stand = GetTwinCampStand(bot);
    TwinPortal const* best = nullptr;
    float shortest = 0.0f;
    for (TwinPortal const& portal : fight.portals)
    {
        if (portal.colour != colour || NearIdleTwin(bot, portal))
            continue;

        float walk = bot->GetExactDist2d(portal.position);
        if (!fastest && stand.role != TwinStandRole::None)
            walk += portal.position.GetExactDist2d(stand.spot);

        if (!best || walk < shortest)
        {
            best = &portal;
            shortest = walk;
        }
    }

    return best ? LivingCreature(bot, best->guid) : nullptr;
}

NextPortal const& NextPortalOf(Player* bot)
{
    TwinView& view = ViewOf(bot);
    return Once(view.next,
                [&]
                {
                    NextPortal next;
                    TwinColour const vortex = view.fight->vortex;
                    if (!view.fight->pull.engaged || !bot->IsAlive() || vortex == TwinColour::None ||
                        view.role != TwinTankRole::None || view.held != vortex)
                        return next;

                    TwinEssenceWant const want = BaseWantOf(bot);
                    next.reason = want.reason;
                    next.portal = want.colour != vortex ? EssencePortalOf(bot, want.colour, false) : nullptr;
                    if (!next.portal)
                        return next;

                    TwinStand const& stand = GetTwinCampStand(bot);
                    Point const toward = stand.role != TwinStandRole::None ? Flat(stand.spot) : At(bot);
                    Point const spot = Ahead(At(next.portal), Bearing(At(next.portal), toward), NEXT_PORTAL_DIST);
                    next.spot = Position(spot.x, spot.y, next.portal->GetPositionZ());
                    return next;
                });
}

bool NextPortalDue(Player* bot)
{
    if (!bot->GetInstanceId())
        return false;

    NextPortal const& next = NextPortalOf(bot);
    bool& parked = MineOf(bot).nextPortalParked;
    if (next.portal)
        return ParkedWalkDue(parked, bot->GetExactDist2d(next.spot));

    parked = false;
    return false;
}

bool WalkToNextPortal(RaidWalkAction& walk, Player* bot)
{
    if (!NextPortalDue(bot))
        return false;

    NextPortal const& next = NextPortalOf(bot);
    if (auto const waits = WaitFor(bot, next.spot, next.reason, TwinColour::None, MineOf(bot).nextPortalWait))
        return *waits;

    StopPinningCast(bot, false);
    return GoTo(walk, bot, next.spot, {});
}

bool TakeEssence(RaidWalkAction& walk, Player* bot, bool vortex)
{
    TwinEssenceWant const want = NotedWant(bot);
    Creature* portal = (want.reason == TwinEssenceReason::Vortex) == vortex
                           ? EssencePortalOf(bot, want.colour, vortex)
                           : nullptr;
    if (!portal)
        return false;

    Position const spot = portal->GetPosition();
    bool const atPortal = bot->GetDistance(portal) <= INTERACTION_DISTANCE;
    TwinWaitBudget& budget = vortex ? MineOf(bot).vortexWait : MineOf(bot).essenceWait;
    if (auto const waits = WaitFor(bot, spot, want.reason, atPortal ? want.colour : TwinColour::None, budget))
        return *waits;

    if (!atPortal)
    {
        StopPinningCast(bot, vortex);
        if (vortex)
            BoostVortexWalk(bot, portal);

        return GoTo(walk, bot, spot, {.dropOther = vortex});
    }

    bot->CastStop();
    bot->SetFacingToObject(portal);
    portal->HandleSpellClick(bot);
    ForgetView(bot);
    if (EssenceOf(bot) != want.colour)
        return false;

    if (bot->isMoving())
    {
        bot->StopMoving();
        walk.Booked().clear();
    }

    return true;
}
}
