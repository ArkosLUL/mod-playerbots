/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipJumps.h"

#include "GunshipBoarding.h"
#include "GunshipHazards.h"
#include "ICCEncounterGate.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "Transport.h"

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_TANK_LAST_MS = 10000;

bool CanRocket(Player* bot) { return GsbHasRocketPack(bot) && bot->HasAura(SPELL_ROCKET_PACK_USEABLE); }

GsbDeck WantedDeck(GsbState const& state, GsbSide const& side, Player* bot, GsbBoard board)
{
    if (board == GsbBoard::Go)
        return GsbDeck::Enemy;

    if ((board == GsbBoard::Back || board == GsbBoard::Retreat) && DutyIn(state, bot) == GsbDuty::BoardTank &&
        GsbDeckOf(side, bot) == GsbDeck::Enemy && OthersOnEnemyDeck(bot, side) &&
        getMSTimeDiff(state.releasedMs, getMSTime()) < GSB_TANK_LAST_MS)
        return GsbDeck::Enemy;

    return GsbDeck::Home;
}

bool Airborne(Player* bot, GsbSide const& side)
{
    return bot->HasAura(SPELL_GSB_ROCKET_PACK_FLIGHT) || GsbDeckOf(side, bot) == GsbDeck::Gap ||
           GsbOverGap(bot, side);
}

bool StoppedOverGap(Player* bot, GsbSide const& side)
{
    return GsbOverGap(bot, side) && !bot->HasAura(SPELL_GSB_ROCKET_PACK_FLIGHT) && !bot->isMoving();
}
}

bool GsbHasRocketPack(Player* bot)
{
    Item* pack = bot->GetItemByEntry(ITEM_GOBLIN_ROCKET_PACK);
    return pack && pack->IsEquipped();
}

bool GsbNeedsRocketPack(Player* bot)
{
    Transport* transport = bot->GetTransport();
    if (!transport || bot->GetVehicle() || GsbHasRocketPack(bot))
        return false;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance || transport->GetGUID() != instance->GetGuidData(ICC_BOSS_GUNSHIP_BATTLE))
        return false;

    return bot->FindNearestCreature(NPC_ZAFOD_BOOMBOX, GSB_ZAFOD_RANGE) != nullptr;
}

GsbJump GsbJumpPlan(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !bot->IsAlive() || !GsbLive(botAI))
        return GsbJump::None;

    if (StoppedOverGap(bot, *side))
    {
        spot = GsbBoardOf(botAI) == GsbBoard::Go ? side->landing : side->launch;
        return GsbJump::Glide;
    }

    if (Airborne(bot, *side))
        return GsbJump::InFlight;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    if (deck != GsbDeck::Home && deck != GsbDeck::Enemy)
        return GsbJump::None;

    GsbDeck const wanted = WantedDeck(*state, *side, bot, GsbBoardOf(botAI));
    if (wanted == deck || !CanRocket(bot))
        return GsbJump::None;

    Position const& from = deck == GsbDeck::Home ? side->launch : side->landing;
    if (bot->GetExactDist2d(from) > GSB_JUMP_READY)
    {
        if (!bot->isMoving() && SpotUnderRocket(botAI, from))
            return GsbJump::None;

        spot = from;
        return GsbJump::Walk;
    }

    spot = deck == GsbDeck::Home ? side->landing : side->launch;
    return GsbJump::Fire;
}

bool GsbInFlight(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    return side && bot->IsAlive() && GsbLive(botAI) && Airborne(bot, *side);
}
}
