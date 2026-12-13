/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangTargets.h"

#include <algorithm>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SaurfangState.h"
#include "SaurfangTanks.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr float RANGED_REACH = 32.0f;
constexpr uint32 MELEE_BEAST_PICK_MS = 2000;

struct TargetMemo
{
    uint32 ms = 0;
    bool set = false;
    uint32 instance = 0;
    ObjectGuid bot;
    Unit* pick = nullptr;
};

bool IsDbsBeast(Unit* unit) { return unit && unit->GetEntry() == NPC_DBS_BLOOD_BEAST; }

bool IsDbsUnit(Unit* unit) { return unit && (unit->GetEntry() == NPC_DBS_SAURFANG || IsDbsBeast(unit)); }

Unit* MeleeBeast(PlayerbotAI* botAI, std::vector<Creature*> const& beasts)
{
    Player* bot = botAI->GetBot();
    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Creature* pick = nullptr;
    for (Creature* beast : beasts)
    {
        if (!bot->IsWithinMeleeRange(beast))
            continue;

        if (beast == current)
            return beast;

        if (!pick || beast->GetHealthPct() < pick->GetHealthPct() ||
            (beast->GetHealthPct() == pick->GetHealthPct() && beast->GetGUID() < pick->GetGUID()))
            pick = beast;
    }

    return pick;
}

Unit* BeastOn(Player* bot, std::vector<Creature*> const& beasts)
{
    for (Creature* beast : beasts)
        if (beast->GetVictim() == bot)
            return beast;

    return nullptr;
}

Creature* StunBeast(DbsState const& state, Player* bot, std::vector<Creature*> const& beasts)
{
    auto const duty = state.stun.find(bot->GetGUID());
    for (Creature* beast : beasts)
        if (duty != state.stun.end() && beast->GetGUID() == duty->second)
            return beast;

    return nullptr;
}

bool TakesMeleeBeast(DbsState const& state, Player* member)
{
    uint8 const cls = member->getClass();
    return IsDutyBot(member) && member->IsAlive() && IsRaidDpsBot(member) && !PlayerbotAI::IsRanged(member) &&
           cls != CLASS_ROGUE && cls != CLASS_DRUID && !HoldsDbsSlot(state, member);
}

Creature* LeashedMeleeBeast(DbsState const& state, std::vector<Creature*> const& beasts)
{
    for (Creature* beast : beasts)
        if (state.meleeBeast.count(beast->GetGUID()) &&
            beast->GetExactDist2d(ICC_DBS_BOSS_SPOT) <= DBS_MELEE_BEAST_LEASH)
            return beast;

    return nullptr;
}

std::vector<Creature*> HeldBeasts(DbsState const& state, std::vector<Creature*> const& beasts)
{
    std::vector<Creature*> held;
    for (Creature* beast : beasts)
        if (state.heldBeasts.count(beast->GetGUID()))
            held.push_back(beast);

    return held;
}

bool HeldNow(Creature* beast)
{
    Unit* victim = beast->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    return beast->HasUnitState(UNIT_STATE_STUNNED) || (player && IsTankPlayer(player));
}

bool MeleeBeastDown(DbsState const& state, std::vector<Creature*> const& beasts)
{
    return state.wave && state.meleeWave == state.wave &&
           std::none_of(beasts.begin(), beasts.end(),
                        [&state](Creature* beast) { return state.meleeBeast.count(beast->GetGUID()); });
}

Creature* FrontBeast(DbsState const& state, std::vector<Creature*> const& beasts)
{
    Creature* pick = nullptr;
    for (Creature* beast : beasts)
    {
        if (!state.heldBeasts.count(beast->GetGUID()) ||
            beast->GetExactDist2d(ICC_DBS_BOSS_SPOT) > DBS_MELEE_BEAST_LEASH)
            continue;

        if (!pick || beast->GetHealthPct() < pick->GetHealthPct() ||
            (beast->GetHealthPct() == pick->GetHealthPct() && beast->GetGUID() < pick->GetGUID()))
            pick = beast;
    }

    return pick;
}

Creature* StackBeast(DbsState const& state, Player* member, std::vector<Creature*> const& beasts)
{
    Creature* nearest = nullptr;
    for (Creature* beast : beasts)
    {
        float const distance = member->GetExactDist2d(beast);
        if (distance > RANGED_REACH)
            continue;

        if (state.meleeBeast.count(beast->GetGUID()))
            return beast;

        if (!nearest || distance < member->GetExactDist2d(nearest))
            nearest = beast;
    }

    Creature* front = MeleeBeastDown(state, beasts) ? FrontBeast(state, beasts) : nullptr;
    return front && member->GetExactDist2d(front) <= RANGED_REACH ? front : nearest;
}

Unit* ResolveTarget(PlayerbotAI* botAI, DbsState const& state, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (tank && boss->GetVictim() == bot)
    {
        NoteDerived(bot, "dbs.target", "boss");
        return boss;
    }

    bool const yielding = tank && RuneYields(bot, boss);
    char const* why = "skull";
    Unit* pick = GetRaidHumanSkull(botAI, yielding ? &IsDbsBeast : &IsDbsUnit);
    if (!pick)
    {
        std::vector<Creature*> const beasts = LiveBeasts(bot, state);
        if (tank)
        {
            why = "beast";
            pick = BeastOn(bot, beasts);
            if (!pick && yielding)
                pick = MeleeBeast(botAI, beasts);
        }
        else if (PlayerbotAI::IsRanged(bot))
        {
            why = "kill";
            auto const duty = state.kill.find(bot->GetGUID());
            for (Creature* beast : beasts)
                if (duty != state.kill.end() && beast->GetGUID() == duty->second)
                    pick = beast;
        }
        else if (Creature* stun = StunBeast(state, bot, beasts))
        {
            why = "stun";
            pick = stun;
        }
        else
        {
            std::vector<Creature*> const held = HeldBeasts(state, beasts);
            bool const melee = TakesMeleeBeast(state, bot);
            Creature* mine = melee ? LeashedMeleeBeast(state, held) : nullptr;
            Creature* front = melee && !mine && MeleeBeastDown(state, beasts) ? FrontBeast(state, held) : nullptr;
            why = mine ? "meleebeast" : front ? "front" : "reach";
            pick = mine ? mine : front ? front : MeleeBeast(botAI, held);
        }

        if (!pick && !yielding)
        {
            why = "boss";
            pick = boss;
        }
    }

    NoteDerived(bot, "dbs.target", pick ? why : "none");
    return pick;
}
}

void UpdateMeleeBeast(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts,
                      uint32 now)
{
    auto const live = [&beasts](ObjectGuid guid)
    { return std::any_of(beasts.begin(), beasts.end(), [guid](Creature* beast) { return beast->GetGUID() == guid; }); };

    std::vector<ObjectGuid> gone;
    for (ObjectGuid const& guid : state.meleeBeast)
        if (!live(guid))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.meleeBeast.erase(guid);

    gone.clear();
    for (ObjectGuid const& guid : state.heldBeasts)
        if (!live(guid))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        state.heldBeasts.erase(guid);
    for (Creature* beast : beasts)
        if (HeldNow(beast))
            state.heldBeasts.insert(beast->GetGUID());

    if (!state.wave || state.meleeWave == state.wave || beasts.size() < 2 ||
        getMSTimeDiff(state.waveStartMs, now) > MELEE_BEAST_PICK_MS ||
        std::none_of(members.begin(), members.end(),
                     [&state](Player* member) { return TakesMeleeBeast(state, member); }))
        return;

    Creature* pick = nullptr;
    float pickDistance = 0.0f;
    for (Creature* beast : beasts)
    {
        float const distance = beast->GetExactDist2d(ICC_DBS_STACK_SPOT);
        if (!pick || distance < pickDistance || (distance == pickDistance && beast->GetGUID() < pick->GetGUID()))
        {
            pick = beast;
            pickDistance = distance;
        }
    }

    state.meleeWave = state.wave;
    state.meleeBeast.insert(pick->GetGUID());
}

void UpdateKill(DbsState& state, Player* bot, std::vector<Creature*> const& all)
{
    std::vector<Creature*> beasts = all;
    if (Creature* melee = beasts.size() > 1 ? LeashedMeleeBeast(state, beasts) : nullptr)
        beasts.erase(std::find(beasts.begin(), beasts.end(), melee));

    std::unordered_map<ObjectGuid, ObjectGuid> wanted;
    std::vector<Player*> ranged;
    for (ObjectGuid const& guid : state.rangedDps)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, guid);
        if (!member || !member->IsAlive() || !IccSameInstance(bot, member))
            continue;

        auto const stand = state.slot.find(guid);
        if (stand == state.slot.end() || stand->second != DBS_STAND_STACK)
            ranged.push_back(member);
        else if (Creature* beast = StackBeast(state, member, all))
            wanted[guid] = beast->GetGUID();
    }

    if (!beasts.empty())
    {
        std::vector<size_t> const quota = IccBalancedGroupSizes(ranged.size(), beasts.size());
        std::vector<size_t> load(beasts.size(), 0);
        auto const indexOf = [&beasts](ObjectGuid guid)
        {
            for (size_t i = 0; i < beasts.size(); ++i)
                if (beasts[i]->GetGUID() == guid)
                    return static_cast<int32>(i);
            return -1;
        };

        std::vector<Player*> open;
        for (Player* member : ranged)
        {
            auto const held = state.kill.find(member->GetGUID());
            int32 const index = held == state.kill.end() ? -1 : indexOf(held->second);
            if (index >= 0 && load[index] < quota[index] && member->GetExactDist2d(beasts[index]) <= RANGED_REACH)
            {
                ++load[index];
                wanted[member->GetGUID()] = beasts[index]->GetGUID();
            }
            else
                open.push_back(member);
        }

        for (Player* member : open)
        {
            int32 pick = -1;
            bool pickUnder = false;
            float pickDistance = 0.0f;
            for (size_t i = 0; i < beasts.size(); ++i)
            {
                float const distance = member->GetExactDist2d(beasts[i]);
                if (distance > RANGED_REACH)
                    continue;

                bool const under = load[i] < quota[i];
                if (pick < 0 || (under && !pickUnder) || (under == pickUnder && distance > pickDistance))
                {
                    pick = static_cast<int32>(i);
                    pickUnder = under;
                    pickDistance = distance;
                }
            }

            if (pick >= 0)
            {
                ++load[pick];
                wanted[member->GetGUID()] = beasts[pick]->GetGUID();
            }
        }
    }

    std::vector<ObjectGuid> released;
    for (auto const& [guid, beast] : state.kill.Raw())
        if (!wanted.count(guid))
            released.push_back(guid);
    for (ObjectGuid const& guid : released)
        state.kill.erase(guid);
    for (auto const& [guid, beast] : wanted)
        state.kill.Set(guid, beast);
}

Unit* GetDbsTarget(PlayerbotAI* botAI)
{
    DbsState const* state = LiveState(botAI);
    Creature* boss = state ? GetDbsBoss(botAI) : nullptr;
    if (!boss)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (!memo.set || memo.ms != now || memo.instance != bot->GetInstanceId() || memo.bot != bot->GetGUID())
    {
        memo.set = true;
        memo.ms = now;
        memo.instance = bot->GetInstanceId();
        memo.bot = bot->GetGUID();
        memo.pick = ResolveTarget(botAI, *state, boss);
    }

    return memo.pick;
}
}
