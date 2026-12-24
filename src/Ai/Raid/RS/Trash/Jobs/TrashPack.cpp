/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashPack.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "TrashTanks.h"

using namespace RsMiniboss;

namespace RsTrash
{
namespace
{
constexpr float PACK_RANGE = 100.0f;
constexpr float SHOUT_REACH = 20.0f;
constexpr int32 SPLIT_MIN_LEFT_MS = 8000;
constexpr size_t SPLIT_FROM = 2;
constexpr uint32 PICKUP_GRACE_MS = 3000;
constexpr uint32 AREA_AFTER_HOLD_MS = 3000;
constexpr uint32 AREA_ANYWAY_MS = 9000;

uint8 KillRank(Creature* mob) { return IsInvoker(mob) ? 0 : IsAssaulter(mob) ? 1 : IsElite(mob) ? 2 : 3; }

bool KillsBefore(Creature* a, Creature* b)
{
    if (KillRank(a) != KillRank(b))
        return KillRank(a) < KillRank(b);

    return a->GetHealthPct() < b->GetHealthPct();
}

bool IsReady(TrashState const& state, Creature* mob, uint32 now)
{
    auto const seen = state.seenMs.find(mob->GetGUID());
    return TankHolding(mob) || (seen != state.seenMs.end() && getMSTimeDiff(seen->second, now) >= PICKUP_GRACE_MS);
}

void PickPack(TrashState& state, std::vector<Creature*> const& mobs, uint32 now)
{
    if (state.pack.Get() != Pack::None &&
        std::any_of(mobs.begin(), mobs.end(), [&state](Creature* mob) { return PackOf(mob) == state.pack.Get(); }))
        return;

    auto const known = std::find_if(mobs.begin(), mobs.end(), [](Creature* mob) { return PackOf(mob) != Pack::None; });
    Pack const next = known == mobs.end() ? Pack::None : PackOf(*known);
    bool const same = next == state.pack.Get();
    state.pack = next;
    if (same)
        return;

    state.engagedMs = now;
    state.heldMs = 0;
    state.packPlaced = false;
    state.commanderPlaced = false;
    state.packSpot = TrashSpot();
    state.commanderSpot = TrashSpot();
}

void PickSecond(TrashState& state, std::vector<Creature*> const& mobs)
{
    if (std::any_of(mobs.begin(), mobs.end(), [&state](Creature* mob) { return mob->GetGUID() == state.second; }))
        return;

    state.second.Clear();
    std::vector<Creature*> elites;
    for (Creature* mob : mobs)
    {
        if (IsCommander(mob))
        {
            state.second = mob->GetGUID();
            return;
        }

        if (IsElite(mob))
            elites.push_back(mob);
    }

    if (elites.size() > 1)
        state.second = elites[1]->GetGUID();
}

void TrackShout(TrashState& state, std::vector<Creature*> const& mobs)
{
    auto const commander = std::find_if(mobs.begin(), mobs.end(), &IsCommander);
    uint32 nearby = 0;
    uint32 rallied = 0;
    std::vector<ObjectGuid> lasting;
    for (Creature* mob : mobs)
    {
        if (IsCommander(mob))
            continue;

        if (commander != mobs.end() && mob->GetExactDist2d(*commander) <= SHOUT_REACH)
            ++nearby;

        Aura const* shout = mob->GetAura(SPELL_TR_RALLYING_SHOUT);
        if (!shout)
            continue;

        ++rallied;
        if (shout->GetDuration() >= SPLIT_MIN_LEFT_MS)
            lasting.push_back(mob->GetGUID());
    }

    state.nearCommander = nearby;
    state.rallied = rallied;
    if (lasting.size() < SPLIT_FROM)
    {
        state.split.clear();
        return;
    }

    if (state.split.empty())
        for (size_t i = 1; i < lasting.size(); i += SPLIT_FROM)
            state.split.push_back(lasting[i]);
}

void PickFocus(TrashState& state, Player* bot, std::vector<Creature*> const& mobs, uint32 now)
{
    Creature* pick = CreatureOf(bot, state.focus.Get());
    if (pick && !IsCommander(pick) && std::find(mobs.begin(), mobs.end(), pick) != mobs.end())
        return;

    pick = nullptr;
    for (Creature* mob : mobs)
        if (IsReady(state, mob, now) && (!pick || KillsBefore(mob, pick)))
            pick = mob;

    bool const early =
        pick && IsCommander(pick) &&
        std::any_of(mobs.begin(), mobs.end(), [](Creature* mob) { return !IsCommander(mob); });
    state.focus = pick && !early ? pick->GetGUID() : ObjectGuid::Empty;
}

Creature* TankTarget(TrashState const& state, Player* bot)
{
    Creature* held = nullptr;
    Creature* away = nullptr;
    for (Creature* mob : TrashMobs(state, bot))
    {
        if (!OwnsTrashMob(state, bot, mob))
            continue;

        if (mob->GetVictim() != bot)
        {
            if (bot->IsWithinMeleeRange(mob))
                return mob;

            away = away ? away : mob;
        }
        else if (!held || mob->GetGUID() == state.focus.Get())
            held = mob;
    }

    if (held)
        return held;

    return away ? away : CreatureOf(bot, state.focus.Get());
}
}

std::vector<Creature*> TrashMobs(TrashState const& state, Player* bot)
{
    std::vector<Creature*> mobs;
    for (ObjectGuid const& guid : state.mobs)
        if (Creature* mob = CreatureOf(bot, guid))
            mobs.push_back(mob);

    return mobs;
}

void TrackTrashPack(TrashState& state, Player* bot, Creature* unit, uint32 now)
{
    std::vector<Creature*> mobs = CreaturesNear(
        unit, {NPC_CHARSCALE_INVOKER, NPC_CHARSCALE_ASSAULTER, NPC_CHARSCALE_ELITE, NPC_CHARSCALE_COMMANDER},
        PACK_RANGE);
    mobs.erase(std::remove_if(mobs.begin(), mobs.end(), [](Creature* mob) { return !mob->IsInCombat(); }), mobs.end());

    state.mobs.clear();
    for (Creature* mob : mobs)
    {
        state.mobs.push_back(mob->GetGUID());
        state.seenMs.emplace(mob->GetGUID(), now);
    }

    PickPack(state, mobs, now);
    PickSecond(state, mobs);
    TrackShout(state, mobs);
    PickFocus(state, bot, mobs, now);
    state.alive = static_cast<uint32>(mobs.size());

    bool const held = std::all_of(mobs.begin(), mobs.end(), [&state](Creature* mob)
                                  { return mob->GetGUID() == state.second || TankHolding(mob); });
    if (held && !state.heldMs)
        state.heldMs = now;

    bool const commanderLeft = !mobs.empty() && std::all_of(mobs.begin(), mobs.end(), &IsCommander);
    state.phase = commanderLeft ? TRASH_PHASE_COMMANDER : state.heldMs ? TRASH_PHASE_PACK : TRASH_PHASE_PICKUP;
}

bool IsTrashAreaHeld(PlayerbotAI* botAI)
{
    TrashState const* state = StateOf(botAI->GetBot());
    if (!state)
        return false;

    uint32 const now = getMSTime();
    bool const settled = state->heldMs && getMSTimeDiff(state->heldMs, now) >= AREA_AFTER_HOLD_MS;
    return !settled && getMSTimeDiff(state->engagedMs, now) < AREA_ANYWAY_MS;
}

bool OwnsTrashTargeting(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return IsTrashLive(botAI) && (IsTankPlayer(bot) || IsRaidDpsBot(bot));
}

Unit* GetTrashTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = bot->IsAlive() && OwnsTrashTargeting(botAI) ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    if (IsTankPlayer(bot))
    {
        Creature* mob = TankTarget(*state, bot);
        NoteDerived(bot, "rs.target", mob ? "tank" : "none");
        return mob;
    }

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsCharscale))
    {
        NoteDerived(bot, "rs.target", "skull");
        return skull;
    }

    Creature* focus = CreatureOf(bot, state->focus.Get());
    NoteDerived(bot, "rs.target", focus ? "focus" : "none");
    return focus;
}
}
