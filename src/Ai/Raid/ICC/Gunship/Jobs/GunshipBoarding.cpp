/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipBoarding.h"

#include "Gunship.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_NO_TANK_GO_MS = 15000;
constexpr uint32 GSB_BOARD_CAP_MS = 30000;
constexpr float GSB_LANDING_CLEAR = 12.0f;

char const* BoardName(GsbBoard board)
{
    switch (board)
    {
        case GsbBoard::Wait:
            return "wait";
        case GsbBoard::Go:
            return "go";
        case GsbBoard::Back:
            return "back";
        case GsbBoard::Retreat:
            return "retreat";
        default:
            return "home";
    }
}

bool BoardsAtFreeze(GsbState const& state, Player* bot, GsbDuty duty)
{
    switch (duty)
    {
        case GsbDuty::BoardTank:
        case GsbDuty::BoardHeal:
        case GsbDuty::Boarder:
            return true;
        case GsbDuty::Cannon:
            return !IsRangedDpsPlayer(bot) || state.rangedBoard;
        case GsbDuty::HomeRanged:
            return state.rangedBoard;
        default:
            return false;
    }
}

bool InBoardingParty(GsbState const& state, Player* bot, GsbDuty duty)
{
    return BoardsAtFreeze(state, bot, duty) && (duty != GsbDuty::Cannon || !bot->GetVehicle());
}

bool CaptainHeld(GsbSide const& side, Creature* captain)
{
    Unit* victim = captain ? captain->GetVictim() : nullptr;
    Player* player = victim ? victim->ToPlayer() : nullptr;
    return player && IsTankPlayer(player) && GsbDeckOf(side, player) == GsbDeck::Enemy;
}

bool LandingClear(GsbSide const& side, Creature* captain)
{
    if (!captain)
        return true;

    Unit* victim = captain->GetVictim();
    return captain->GetExactDist2d(side.landing) >= GSB_LANDING_CLEAR &&
           (!victim || victim->GetExactDist2d(side.landing) >= GSB_LANDING_CLEAR);
}

uint32 RetreatStacks(Creature* captain)
{
    int32 const perStack = FuryPerStack(captain);
    return static_cast<uint32>((GSB_FURY_RETREAT_BONUS + perStack - 1) / perStack);
}
}

GsbBoard DeriveBoard(GsbState const& state, GsbSide const& side, Player* bot)
{
    GsbDuty const duty = DutyIn(state, bot);
    GsbDeck const deck = GsbDeckOf(side, bot);
    if (!state.frozen || !InBoardingParty(state, bot, duty))
        return deck == GsbDeck::Enemy ? GsbBoard::Back : GsbBoard::Home;

    if (state.retreat.Get())
        return GsbBoard::Retreat;

    if (duty == GsbDuty::BoardTank || deck == GsbDeck::Enemy)
        return GsbBoard::Go;

    uint32 const frozenMs = getMSTimeDiff(state.frozenSinceMs, getMSTime());
    if (frozenMs > GSB_BOARD_CAP_MS)
        return GsbBoard::Go;

    Creature* captain = AliveCreature(bot, state.captain);
    if (LandingClear(side, captain) && (CaptainHeld(side, captain) || frozenMs > GSB_NO_TANK_GO_MS))
        return GsbBoard::Go;

    return GsbBoard::Wait;
}

void UpdateFreeze(PlayerbotAI* botAI, GsbState& state, uint32 now)
{
    Player* bot = botAI->GetBot();
    bool const frozen = GsbCannonsFrozen(botAI);
    Creature* captain = AliveCreature(bot, state.captain);
    if (frozen && !state.frozen)
    {
        state.frozenSinceMs = now;
        state.fury = 0u;
    }

    if (!frozen && state.frozen)
    {
        state.thawed = true;
        state.releasedMs = now;
        state.fury = captain ? FuryStacks(captain) : 0u;
        if (state.retreat.Get())
            state.retreat = 0u;
    }

    state.furyWindow = captain ? static_cast<uint32>(FuryWindow(captain)) : 0u;
    state.frozen = frozen;
    if (!frozen || !captain)
        return;

    uint32 const stacks = FuryStacks(captain);
    if (!state.retreat.Get() && stacks >= RetreatStacks(captain))
    {
        state.retreat = stacks;
        state.releasedMs = now;
    }
    else if (state.retreat.Get() && !stacks)
        state.retreat = 0u;
}

bool GsbCannonsFrozen(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbState const* state = StateOf(bot);
    if (!state || state->cannons.empty())
        return false;

    bool frozen = false;
    for (ObjectGuid const& guid : state->cannons)
        if (Creature* cannon = AliveCreature(bot, guid))
            frozen = frozen || cannon->HasAura(SPELL_BELOW_ZERO);

    RaidObs::NoteDerived(bot, "gsb.phase", frozen ? "frozen" : "fight");
    return frozen;
}

GsbBoard GsbBoardOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !GsbLive(botAI))
        return GsbBoard::Home;

    GsbBoard const board = DeriveBoard(*state, *side, bot);
    RaidObs::NoteDerived(bot, "gsb.board", BoardName(board));
    return board;
}

RaidBurstWindow IccGunshipBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || state->thawed || !PlayerbotAI::IsDps(bot) ||
        !BoardsAtFreeze(*state, bot, DutyIn(*state, bot)))
        return window;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    window.allowAll = target && state->mage && target->GetGUID() == state->mage &&
                      GsbDeckOf(*side, bot) == GsbDeck::Enemy;
    return window;
}
}
