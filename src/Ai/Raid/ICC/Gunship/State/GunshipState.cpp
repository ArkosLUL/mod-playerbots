/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipState.h"

#include <algorithm>

#include "GunshipDefensives.h"
#include "GunshipStateWrite.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "Timer.h"
#include "Transport.h"

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_STATE_STALE_MS = 1000;
}

RaidInstanceState<GsbState> sGsbState;

GsbState const* StateOf(Player* bot)
{
    GsbState const* state = bot->GetInstanceId() ? sGsbState.Find(bot->GetInstanceId()) : nullptr;
    if (!state || !state->unitsMs || getMSTimeDiff(state->unitsMs, getMSTime()) > GSB_STATE_STALE_MS)
        return nullptr;

    return state;
}

GsbDuty DutyIn(GsbState const& state, Player* bot)
{
    auto const found = state.duty.find(bot->GetGUID());
    return found != state.duty.end() ? found->second : GsbDuty::None;
}

void NoteGsbTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState* state = bot->GetInstanceId() ? sGsbState.Find(bot->GetInstanceId()) : nullptr;
    if (!side || !state)
        return;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    uint8 const window = std::max(SpentWindow(*state, bot, deck), DefensiveWindow(*state, *side, bot, deck));
    state->defensiveSpent[bot->GetGUID()] = GsbSpent{deck, window};
}

void NoteGsbJump(PlayerbotAI* botAI, Position const& landing)
{
    Player* bot = botAI->GetBot();
    GsbState* state = bot->GetInstanceId() ? sGsbState.Find(bot->GetInstanceId()) : nullptr;
    if (!state)
        return;

    state->flights[bot->GetGUID()] = GsbFlight{landing, getMSTime(), false};
    HoldGsbShip(botAI);
}

void HoldGsbShip(PlayerbotAI* botAI)
{
    if (Transport* ship = botAI->GetBot()->GetTransport())
        botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get().lastTransportEntry =
            ship->GetEntry();
}
}
