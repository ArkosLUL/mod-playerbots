/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipTargets.h"

#include "GunshipState.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccGunship
{
namespace
{
bool HeldByTank(Unit* unit)
{
    Unit* victim = unit->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    return player && IsTankPlayer(player);
}

bool KillsBefore(Unit* a, Unit* b)
{
    uint8 const rankA = Rank(a);
    uint8 const rankB = Rank(b);
    if (rankA != rankB)
        return rankA > rankB;

    float const pctA = a->GetHealthPct();
    float const pctB = b->GetHealthPct();
    if (pctA != pctB)
        return pctA < pctB;

    return a->GetGUID() < b->GetGUID();
}

Unit* PickBoarder(PlayerbotAI* botAI, GsbState const& state, GsbSide const& side, bool tank, bool ranged,
                  float range)
{
    Player* bot = botAI->GetBot();
    Unit* best = nullptr;
    for (ObjectGuid const& guid : state.boarders)
    {
        Creature* boarder = AliveCreature(bot, guid);
        if (!boarder || !boarder->IsInCombat() || GsbDeckOf(side, boarder) != GsbDeck::Home ||
            !bot->IsValidAttackTarget(boarder) || (ranged && !bot->IsWithinCombatRange(boarder, range)))
            continue;

        if (!best)
        {
            best = boarder;
            continue;
        }

        if (tank)
        {
            bool const looseBest = !HeldByTank(best);
            bool const loose = !HeldByTank(boarder);
            if (loose != looseBest ? loose : bot->GetExactDist2d(boarder) < bot->GetExactDist2d(best))
                best = boarder;
        }
        else if (KillsBefore(boarder, best))
            best = boarder;
    }

    return best;
}

Unit* PickInRange(PlayerbotAI* botAI, std::vector<ObjectGuid> const& guids, float range)
{
    Player* bot = botAI->GetBot();
    Unit* best = nullptr;
    for (ObjectGuid const& guid : guids)
    {
        Creature* unit = AliveCreature(bot, guid);
        if (!unit || !unit->IsInCombat() || !bot->IsValidAttackTarget(unit) || !bot->IsWithinCombatRange(unit, range))
            continue;

        if (!best || Rank(unit) > Rank(best) ||
            (Rank(unit) == Rank(best) && bot->GetExactDist2d(unit) < bot->GetExactDist2d(best)))
            best = unit;
    }

    return best;
}

Unit* ResolveTarget(PlayerbotAI* botAI, char const*& why)
{
    why = "none";
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !bot->IsAlive() || bot->GetVehicle() || !GsbLive(botAI))
        return nullptr;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    if (deck != GsbDeck::Home && deck != GsbDeck::Enemy)
        return nullptr;

    bool const tank = IsTankPlayer(bot);
    if (!tank && IsHealPlayer(bot))
        return nullptr;

    bool const ranged = IsRangedDpsPlayer(bot);
    float const range = botAI->GetRange("spell");
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsGsbHostile))
        if (GsbDeckOf(*side, skull) == deck || (ranged && bot->IsWithinCombatRange(skull, range)))
        {
            why = "skull";
            return skull;
        }

    if (deck == GsbDeck::Enemy)
    {
        Creature* pick = AliveCreature(bot, tank ? state->captain : state->mage);
        if (!pick || !pick->IsInCombat() || GsbDeckOf(*side, pick) != GsbDeck::Enemy || !bot->IsValidAttackTarget(pick))
            return nullptr;

        why = tank ? "captain" : "mage";
        return pick;
    }

    if (Unit* boarder = PickBoarder(botAI, *state, *side, tank, ranged, range))
    {
        why = "boarder";
        return boarder;
    }

    if (!ranged)
        return nullptr;

    if (Unit* gunner = PickInRange(botAI, state->gunners, range))
    {
        why = "gunner";
        return gunner;
    }

    if (Unit* mortar = PickInRange(botAI, state->mortars, range))
    {
        why = "mortar";
        return mortar;
    }

    return nullptr;
}
}

Unit* GsbTarget(PlayerbotAI* botAI)
{
    struct Memo
    {
        ObjectGuid bot;
        uint32 ms = 0;
        Unit* pick = nullptr;
    };
    thread_local Memo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.bot != bot->GetGUID() || memo.ms != now)
    {
        char const* why = "none";
        memo.bot = bot->GetGUID();
        memo.ms = now;
        memo.pick = ResolveTarget(botAI, why);
        RaidObs::NoteDerived(bot, "gsb.target", why);
    }

    return memo.pick;
}

Unit* GsbTauntTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || !bot->IsAlive() || !IsTankPlayer(bot) || !GsbLive(botAI) ||
        !EncounterHelpers::ClassTauntReady(botAI))
        return nullptr;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    if (deck == GsbDeck::Enemy)
    {
        Creature* captain = AliveCreature(bot, state->captain);
        return captain && DutyIn(*state, bot) == GsbDuty::BoardTank && captain->IsInCombat() &&
                       !HeldByTank(captain) && bot->GetExactDist2d(captain) <= GSB_TAUNT_RANGE
                   ? captain
                   : nullptr;
    }

    if (deck != GsbDeck::Home)
        return nullptr;

    Unit* best = nullptr;
    for (ObjectGuid const& guid : state->boarders)
    {
        Creature* boarder = AliveCreature(bot, guid);
        if (!boarder || !boarder->IsInCombat() || !boarder->GetVictim() || HeldByTank(boarder) ||
            GsbDeckOf(*side, boarder) != GsbDeck::Home || bot->GetExactDist2d(boarder) > GSB_TAUNT_RANGE)
            continue;

        if (!best || bot->GetExactDist2d(boarder) < bot->GetExactDist2d(best))
            best = boarder;
    }

    return best;
}
}
