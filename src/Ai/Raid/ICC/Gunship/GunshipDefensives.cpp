/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipDefensives.h"

#include <algorithm>

#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Timer.h"

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_HUMAN_CALL_MS = 1000;

uint8 WaveWindow(GsbState const& state, GsbSide const& side, Player* tank)
{
    uint32 held = 0;
    uint8 rank = 0;
    for (ObjectGuid const& guid : state.boarders)
    {
        Creature* boarder = AliveCreature(tank, guid);
        if (!boarder || boarder->GetVictim() != tank || GsbDeckOf(side, boarder) != GsbDeck::Home ||
            !tank->IsWithinMeleeRange(boarder))
            continue;

        ++held;
        rank = std::max(rank, Rank(boarder));
    }

    if (rank >= GSB_WAVE_RANK_SECOND)
        return 2;

    if (rank >= GSB_WAVE_RANK_FIRST || (held >= GSB_WAVE_ON_TANK && OthersOnEnemyDeck(tank, side)))
        return 1;

    return 0;
}

uint8 DefensiveWindow(GsbState const& state, GsbSide const& side, Player* tank, GsbDeck deck)
{
    if (deck == GsbDeck::Home)
        return WaveWindow(state, side, tank);

    if (deck != GsbDeck::Enemy)
        return 0;

    Creature* captain = AliveCreature(tank, state.captain);
    if (!captain || captain->GetVictim() != tank)
        return 0;

    return FuryWindow(captain);
}

uint8 SpentWindow(GsbState const& state, Player* tank, GsbDeck deck)
{
    auto const found = state.defensiveSpent.find(tank->GetGUID());
    if (found == state.defensiveSpent.end() || found->second.deck != deck)
        return 0;

    return found->second.window;
}

bool IsTankDuty(GsbDuty duty) { return duty == GsbDuty::BoardTank || duty == GsbDuty::HomeTank; }
}

void UpdateDefensive(PlayerbotAI* botAI, GsbState& state, GsbSide const& side)
{
    Player* bot = botAI->GetBot();
    if (!IsTankDuty(DutyIn(state, bot)))
        return;

    if (!DefensiveWindow(state, side, bot, GsbDeckOf(side, bot)))
        state.defensiveSpent.erase(bot->GetGUID());
}

void CallHumanTank(PlayerbotAI* botAI, GsbState& state, uint32 now)
{
    if (state.humanCallMs && getMSTimeDiff(state.humanCallMs, now) < GSB_HUMAN_CALL_MS)
        return;

    state.humanCallMs = now;
    Player* bot = botAI->GetBot();
    Creature* captain = AliveCreature(bot, state.captain);
    Unit* victim = captain ? captain->GetVictim() : nullptr;
    Player* human = victim ? victim->ToPlayer() : nullptr;
    if (!human || !human->IsAlive() || IsDutyBot(human))
        return;

    bool const low = human->GetHealthPct() < GSB_TANK_DEFENSIVE_PCT;
    if (!low && !FuryWindow(captain))
        return;

    uint32 const spellId = ReadyTankDefensiveSpell(human, true, 0, 0);
    if (spellId)
        CallHumanTankDefensive(bot, human, spellId, 0, low ? "you are low" : "Battle Fury is stacking",
                               "gsb.humancall");
}

uint32 GsbTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState* state = StateOf(bot);
    if (!side || !state || !bot->IsAlive() || bot->GetVehicle() || !IsTankDuty(DutyIn(*state, bot)) ||
        !GsbLive(botAI))
        return 0;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    if (deck != GsbDeck::Home && deck != GsbDeck::Enemy)
        return 0;

    bool const open = DefensiveWindow(*state, *side, bot, deck) > SpentWindow(*state, bot, deck);
    if (!open && bot->GetHealthPct() >= GSB_TANK_DEFENSIVE_PCT)
    {
        RaidObs::NoteDerived(bot, "gsb.defensive", "idle");
        return 0;
    }

    return NextTankDefensive(botAI, bot, "gsb.defensive", true);
}

void GsbSpentTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState* state = StateOf(bot);
    if (!side || !state)
        return;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    uint8 const window = std::max(SpentWindow(*state, bot, deck), DefensiveWindow(*state, *side, bot, deck));
    state->defensiveSpent[bot->GetGUID()] = GsbSpent{deck, window};
}

bool GsbTankDefensiveHeld(PlayerbotAI* botAI)
{
    return GsbLive(botAI) && botAI->GetBot()->GetHealthPct() >= GSB_TANK_LAST_RESORT_PCT;
}
}
