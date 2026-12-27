/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipBoarding.h"

#include "Group.h"
#include "Gunship.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_NO_TANK_GO_MS = 2000;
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

bool TankAcross(Player* bot, GsbSide const& side)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && member->IsInWorld() && member->GetMapId() == bot->GetMapId() &&
            member->GetInstanceId() == bot->GetInstanceId() && IsTankPlayer(member) &&
            !member->HasAura(SPELL_GSB_ROCKET_PACK_FLIGHT) && GsbDeckOf(side, member) == GsbDeck::Enemy)
            return true;
    }

    return false;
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
    if (!state.boarding || !InBoardingParty(state, bot, duty))
        return deck == GsbDeck::Enemy ? GsbBoard::Back : GsbBoard::Home;

    if (state.retreat.Get())
        return GsbBoard::Retreat;

    if (duty == GsbDuty::BoardTank || deck == GsbDeck::Enemy)
        return GsbBoard::Go;

    uint32 const frozenMs = state.frozen ? getMSTimeDiff(state.frozenSinceMs, getMSTime()) : 0;
    if (frozenMs > GSB_BOARD_CAP_MS)
        return GsbBoard::Go;

    if (LandingClear(side, AliveCreature(bot, state.captain)) &&
        (frozenMs > GSB_NO_TANK_GO_MS || TankAcross(bot, side)))
        return GsbBoard::Go;

    return GsbBoard::Wait;
}

void UpdateFreeze(PlayerbotAI* botAI, GsbState& state, uint32 now)
{
    Player* bot = botAI->GetBot();
    bool const frozen = GsbCannonsFrozen(botAI);
    bool const boarding = frozen || AliveCreature(bot, state.mage);
    RaidObs::NoteDerived(bot, "gsb.phase", frozen ? "frozen" : boarding ? "mage" : "fight");
    Creature* captain = AliveCreature(bot, state.captain);
    if (frozen && !state.frozen)
    {
        state.frozenSinceMs = now;
        state.fury = 0u;
    }

    if (!frozen && state.frozen)
    {
        state.thawed = true;
        state.fury = captain ? FuryStacks(captain) : 0u;
    }

    if (boarding && !state.boarding)
        state.seatRush.clear();

    if (!boarding && state.boarding)
    {
        state.releasedMs = now;
        if (state.retreat.Get())
            state.retreat = 0u;
    }

    state.furyWindow = captain ? static_cast<uint32>(FuryWindow(captain)) : 0u;
    state.frozen = frozen;
    state.boarding = boarding;
    if (!boarding || !captain)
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
