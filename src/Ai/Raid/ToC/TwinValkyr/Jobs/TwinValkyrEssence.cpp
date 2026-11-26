/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrEssence.h"

#include <cmath>
#include <string>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "TwinValkyrDoor.h"
#include "TwinValkyrState.h"
#include "TwinValkyrTanks.h"
#include "TwinValkyrVortex.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCTwinValkyr
{
namespace
{
constexpr float TWIN_NITRO_MIN_WALK = 15.0f;
constexpr float TWIN_NEXT_PORTAL_DIST = 10.0f;

char const* ReasonName(TwinEssenceReason reason)
{
    switch (reason)
    {
        case TwinEssenceReason::Base:
            return "base";
        case TwinEssenceReason::Hold:
            return "hold";
        case TwinEssenceReason::Vortex:
            return "vortex";
        case TwinEssenceReason::Touch:
            return "touch";
        default:
            return "none";
    }
}

TwinColour TouchColourOf(Player* bot)
{
    if (HasLightTouch(bot))
        return TwinColour::Light;

    return HasDarkTouch(bot) ? TwinColour::Dark : TwinColour::None;
}
}

TwinColour BaseColourOf(Player* bot)
{
    return TankRoleOf(bot) == TwinTankRole::Eydis ? TwinColour::Light : TwinColour::Dark;
}

TwinEssenceWant WantedEssence(PlayerbotAI* botAI)
{
    TwinValkyrState const* state = StateOf(botAI);
    if (!state || (state->fjola.IsEmpty() && state->eydis.IsEmpty()))
        return {};

    Player* bot = botAI->GetBot();
    TwinColour const held = EssenceOf(bot);
    TwinColour const touch = TouchColourOf(bot);
    if (state->vortex != TwinColour::None)
    {
        bool const keeps = TankRoleOf(bot) != TwinTankRole::None ||
                           (state->pull.raidHold && state->vortex == TwinColour::Light);
        if (keeps && held != TwinColour::None && held != state->vortex)
            return {held, TwinEssenceReason::Hold};

        if (held == state->vortex && touch == held)
            return {held, TwinEssenceReason::Touch};

        return {state->vortex, TwinEssenceReason::Vortex};
    }

    if (touch != TwinColour::None)
        return {touch, TwinEssenceReason::Touch};

    return {BaseColourOf(bot), TwinEssenceReason::Base};
}

bool MustSwap(Player* bot, TwinEssenceWant const& want, bool urgentOnly)
{
    if (urgentOnly && want.reason != TwinEssenceReason::Touch && want.reason != TwinEssenceReason::Vortex)
        return false;

    return TwinEssenceGossipDue(bot, want);
}

Creature* NextPortal(PlayerbotAI* botAI, TwinValkyrState const& state, Position& spot, TwinEssenceReason& reason)
{
    Player* bot = botAI->GetBot();
    if (!state.pull.engaged || !bot->IsAlive() || state.vortex == TwinColour::None ||
        TankRoleOf(bot) != TwinTankRole::None || EssenceOf(bot) != state.vortex)
        return nullptr;

    TwinColour const touch = TouchColourOf(bot);
    TwinColour const next = touch != TwinColour::None ? touch : BaseColourOf(bot);
    if (next == state.vortex)
        return nullptr;

    Creature* portal = GetEssencePortal(bot, next);
    if (!portal)
        return nullptr;

    reason = touch != TwinColour::None ? TwinEssenceReason::Touch : TwinEssenceReason::Base;

    TwinDoorStand const stand = GetTwinDoorStand(bot);
    Position const toward = stand.role != TwinDoorRole::None ? stand.spot : bot->GetPosition();
    float const angle = portal->GetAngle(toward.GetPositionX(), toward.GetPositionY());
    spot.Relocate(portal->GetPositionX() + TWIN_NEXT_PORTAL_DIST * std::cos(angle),
                  portal->GetPositionY() + TWIN_NEXT_PORTAL_DIST * std::sin(angle), portal->GetPositionZ());
    return portal;
}

TwinEssenceWant GetWantedEssence(PlayerbotAI* botAI)
{
    if (!botAI)
        return {};

    TwinEssenceWant const want = WantedEssence(botAI);
    if (RaidObs::Active())
        RaidObs::NoteDerived(botAI->GetBot(), "tv.essence",
                             std::string(ReasonName(want.reason)) + ":" + ColourName(want.colour));
    return want;
}

bool TwinValkyrMustSwapEssence(PlayerbotAI* botAI, bool urgentOnly)
{
    return botAI && MustSwap(botAI->GetBot(), GetWantedEssence(botAI), urgentOnly);
}

bool TwinEssenceGossipDue(Player* bot, TwinEssenceWant const& want)
{
    return want.colour != TwinColour::None &&
           (want.reason == TwinEssenceReason::Touch || want.colour != EssenceOf(bot));
}

Creature* GetEssencePortal(Player* bot, TwinColour colour)
{
    if (!bot || colour == TwinColour::None)
        return nullptr;

    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    TwinValkyrState const* state = botAI ? StateOf(botAI) : nullptr;
    if (!state)
        return nullptr;

    TwinDoorStand const stand = GetTwinDoorStand(bot);
    auto const walk = [&](TwinPortal const& portal)
    {
        float const there = bot->GetExactDist2d(portal.position);
        return stand.role == TwinDoorRole::None ? there : there + portal.position.GetExactDist2d(stand.spot);
    };

    TwinPortal const* best = nullptr;
    for (TwinPortal const& portal : state->portals)
        if (portal.colour == colour && (!best || walk(portal) < walk(*best)))
            best = &portal;

    return best ? ResolveAlive(botAI, best->guid) : nullptr;
}

bool TwinValkyrArrived(PlayerbotAI* botAI)
{
    TwinValkyrState const* state = botAI ? StateOf(botAI) : nullptr;
    return state && !state->portals.empty();
}

bool TwinValkyrBoostEssenceWalk(PlayerbotAI* botAI, TwinEssenceReason reason, Creature* portal)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    TwinValkyrState const* state = bot && portal ? StateOf(botAI) : nullptr;
    if (!state || !state->pull.engaged || bot->HasAura(NITRO_BOOSTS_SPEED_SPELL) || !NitroBoostsReady(bot))
        return false;

    float walk = bot->GetExactDist2d(portal);
    if (reason == TwinEssenceReason::Base)
    {
        TwinDoorStand const stand = GetTwinDoorStand(bot);
        if (stand.role != TwinDoorRole::None)
            walk += portal->GetExactDist2d(stand.spot);
    }

    if (walk <= TWIN_NITRO_MIN_WALK)
        return false;

    switch (reason)
    {
        case TwinEssenceReason::Vortex:
            if (VortexWalkFits(botAI, *state, walk))
                return false;

            break;
        case TwinEssenceReason::Touch:
        case TwinEssenceReason::Base:
            if (!state->pull.lightVortexSeen)
                return false;

            break;
        default:
            return false;
    }

    if (!UseNitroBoosts(bot))
        return false;

    if (RaidObs::Active())
        RaidObs::Note(bot, "tv.nitro", ReasonName(reason));

    return true;
}

bool TwinValkyrNextPortalDue(PlayerbotAI* botAI, Position& spot, Creature*& portal, TwinEssenceReason& reason)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    TwinValkyrState const* state = bot ? StateOf(botAI) : nullptr;
    TwinValkyrMine* mine = state ? Mine(bot) : nullptr;
    if (!mine)
        return false;

    portal = NextPortal(botAI, *state, spot, reason);
    if (!portal)
    {
        mine->nextPortalParked = false;
        return false;
    }

    return ParkedWalkDue(mine->nextPortalParked, bot->GetExactDist2d(spot));
}
}
