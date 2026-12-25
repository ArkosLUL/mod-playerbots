/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaTanks.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "SindragosaBeacons.h"
#include "Spell.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;
constexpr int32 SWAP_TAUNT_AFTER_MS = 0;
constexpr float SWAP_TAUNT_NEAR = 5.0f;
constexpr uint32 SWAP_MISS_MS = 1000;
constexpr uint32 SWAP_BUFFET_MAX = 2;
constexpr uint32 SWAP_SHED_STACKS = 2;
constexpr uint32 SWAP_SHED_HOLDER_MAX = 4;
constexpr int32 SWAP_SHED_LANDS_MS = 2000;
constexpr float SWAP_HURT_PCT = 75.0f;
constexpr uint32 SWAP_HURT_WAIT_MS = 8000;
constexpr uint32 TRICKS_HOLD_MS = 45000;
constexpr uint32 SPELL_SG_ANTI_MAGIC_SHELL = 48707;
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 DEFENSIVE_BUFFET_STACKS = 3;
constexpr float HOLDER_LOW_PCT = 50.0f;
constexpr float TANK_LOW_PCT = 40.0f;
constexpr float TANK_LAST_RESORT_PCT = 25.0f;

bool FacesCold(SgState const& st, Player* tank, Creature* boss, uint32 now)
{
    return st.holder == tank->GetGUID() && ColdCoverDue(st, tank, boss, now);
}

bool BreathKills(SgState const& st, Player* tank)
{
    auto const itr = st.breathHit.find(tank->GetGUID());
    return st.phase == IccSindragosaPhaseId::Last && itr != st.breathHit.end() && itr->second >= tank->GetHealth();
}

bool BreathOver(SgState const& st)
{
    return st.lastBreathMs && st.breathEndMs && !st.breathCasting &&
           static_cast<int32>(st.breathEndMs - st.lastBreathMs) >= 0;
}

bool ShedsFirst(SgState const& st, Player* tank, Creature* boss)
{
    Player* holder = PlayerOf(tank, st.holder);
    if (BuffetStacks(tank, boss) < SWAP_SHED_STACKS || !holder || BuffetStacks(holder, boss) > SWAP_SHED_HOLDER_MAX)
        return false;

    int32 const landing = BeaconMs(st, tank);
    return landing >= 0 ? landing <= SWAP_SHED_LANDS_MS : FindTomb(st, st.newestTomb) != nullptr;
}

bool TooHurt(SgState const& st, Player* tank, uint32 now)
{
    Player* holder = PlayerOf(tank, st.holder);
    return holder && tank->GetHealthPct() < SWAP_HURT_PCT && tank->GetHealthPct() < holder->GetHealthPct() &&
           getMSTimeDiff(st.breathEndMs, now) < SWAP_HURT_WAIT_MS;
}

void CutHolderHeal(SgState const& st, Player* bot)
{
    Player* holder = st.phase == IccSindragosaPhaseId::Last ? PlayerOf(bot, st.holder) : nullptr;
    if (!holder || !IsDutyBot(holder) || holder->GetExactDist2d(st.stands.tank) <= SWAP_TAUNT_NEAR)
        return;

    Spell* spell = holder->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    PlayerbotAI* ai = GET_PLAYERBOT_AI(holder);
    if (ai && spell && spell->getState() == SPELL_STATE_PREPARING)
        ai->RequestSpellInterrupt();
}
}

std::vector<Player*> RankedTanks(std::vector<Player*> const& members)
{
    std::vector<std::pair<uint8, Player*>> ranked;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        uint8 rank = PlayerbotAI::IsMainTank(member) ? 0 : 10;
        for (uint8 index = 0; rank == 10 && index < 4; ++index)
            if (PlayerbotAI::IsAssistTankOfIndex(member, index, true))
                rank = index + 1;

        ranked.emplace_back(rank, member);
    }

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });

    std::vector<Player*> tanks;
    for (auto const& entry : ranked)
        tanks.push_back(entry.second);

    return tanks;
}

void AssignTanks(SgState& st, Player* bot, std::vector<Player*> const& members, std::vector<Player*> const& tanks,
                 Creature* boss)
{
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : members)
        roster.insert(member->GetGUID());

    auto const holds = [&](Player* player)
    {
        return player && player->IsAlive() && roster.count(player->GetGUID()) && IsTankPlayer(player) &&
               !IsTombed(player);
    };

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holds(holder))
        holder = PlayerOf(bot, st.holder);
    if (!holds(holder))
        holder = GetGroupMainTank(bot);
    for (auto itr = tanks.begin(); !holds(holder) && itr != tanks.end(); ++itr)
        holder = *itr;

    st.holder = holds(holder) ? holder->GetGUID() : ObjectGuid::Empty;

    std::unordered_set<ObjectGuid> current;
    for (Player* tank : tanks)
        current.insert(tank->GetGUID());

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.tank)
        if (!current.count(entry.first))
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.tank.erase(guid);

    for (Player* tank : tanks)
        st.tank[tank->GetGUID()] =
            static_cast<uint8>(tank->GetGUID() == st.holder ? TankRole::Holder : TankRole::Free);

    CutHolderHeal(st, bot);
}

void UpdateSwap(SgState& st, Player* bot, std::vector<Player*> const& tanks, Creature* boss, uint32 now)
{
    st.swapHurt.Clear();
    if (st.swapper)
    {
        Player* swapper = PlayerOf(bot, st.swapper);
        bool const done = st.swapper == st.holder;
        bool const stale = !swapper || st.breath.Get() != st.swapBreath || st.phase != IccSindragosaPhaseId::Last;
        if (!done && !stale)
        {
            if (st.swapTaunted && getMSTimeDiff(st.swapTauntMs, now) >= SWAP_MISS_MS)
                st.swapMissed = true;
            return;
        }

        st.swapper.Clear();
        st.swapTaunted = false;
        st.swapMissed = false;
    }

    if (st.phase != IccSindragosaPhaseId::Last || st.swappedBreath == st.breath.Get() || !BreathOver(st) ||
        !st.holder)
        return;

    for (Player* tank : tanks)
    {
        if (RoleOf(st, tank) != TankRole::Free || IsTombed(tank) || IsBeaconed(tank) ||
            BuffetStacks(tank, boss) > SWAP_BUFFET_MAX || ShedsFirst(st, tank, boss))
            continue;

        PlayerbotAI* ai = GET_PLAYERBOT_AI(tank);
        if (!ai || !ClassTauntReady(ai))
            continue;

        if (TooHurt(st, tank, now))
        {
            st.swapHurt = tank->GetGUID();
            continue;
        }

        st.swapper = tank->GetGUID();
        st.swapBreath = st.breath.Get();
        st.swapTaunted = false;
        st.swapMissed = false;
        return;
    }
}

void UpdateBrake(SgState& st, Player* bot, Creature* boss)
{
    bool hold = false;
    Player* holder = PlayerOf(bot, st.holder);
    bool const swapping = st.swapper == bot->GetGUID() && st.swapTaunted && !st.swapMissed;
    if (boss->IsInCombat() && !PlayerbotAI::IsHeal(bot) && holder && holder != bot && !swapping)
    {
        float const top = boss->GetThreatMgr().GetThreat(holder);
        float const own = boss->GetThreatMgr().GetThreat(bot);
        float const share = st.brake.count(bot->GetGUID()) ? BRAKE_RELEASE : BRAKE_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        st.brake.insert(bot->GetGUID());
    else
        st.brake.erase(bot->GetGUID());
}

void NoteSwap(SgState const& st, Player* bot)
{
    if (!RaidObs::Active() || !IsTankPlayer(bot))
        return;

    char const* value = "none";
    if (st.swapper == bot->GetGUID())
        value = st.swapMissed ? "missed" : st.swapTaunted ? "taunt" : "walk";
    else if (st.swapHurt == bot->GetGUID())
        value = "hurt";

    NoteDerived(bot, "sg.swap", value);
}

void CallHumanTank(SgState& st, Player* sender, Creature* boss, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    if (!boss->IsInCombat())
        return;

    bool const breath = BreathCast(boss);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        bool const low = member->GetHealthPct() < TANK_LOW_PCT;
        bool const window = member->GetGUID() == st.holder && breath &&
                            ((st.phase == IccSindragosaPhaseId::Last &&
                              BuffetStacks(member, boss) >= DEFENSIVE_BUFFET_STACKS) ||
                             member->GetHealthPct() < HOLDER_LOW_PCT || BreathKills(st, member));
        bool const cold = !low && !window && FacesCold(st, member, boss, now);
        if (!low && !window && !cold)
            continue;

        char const* const reason = low    ? "you are low"
                                   : cold ? "her swings resume after Blistering Cold"
                                          : "Frost Breath is coming";
        if (uint32 const spellId = ReadyTankDefensiveSpell(member, cold, 0, 0))
            CallHumanTankDefensive(sender, member, spellId, 0, reason, "sg.humancall");
    }
}

Unit* GetSgTauntTarget(PlayerbotAI* botAI, bool& swap)
{
    swap = false;
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || st->phase == IccSindragosaPhaseId::Air || !IsDutyBot(bot) || IsTombed(bot))
        return nullptr;

    Unit* victim = boss->GetVictim();
    if (!victim || victim == bot || !ClassTauntReady(botAI) || bot->GetExactDist(boss) > TAUNT_RANGE ||
        !bot->IsWithinLOSInMap(boss))
        return nullptr;

    if (st->swapper == bot->GetGUID() && !st->swapTaunted && BreathOver(*st) &&
        static_cast<int32>(getMSTimeDiff(st->breathEndMs, getMSTime())) >= SWAP_TAUNT_AFTER_MS &&
        bot->GetExactDist2d(st->stands.tank) <= SWAP_TAUNT_NEAR)
    {
        swap = true;
        return boss;
    }

    Player* held = victim->ToPlayer();
    if (st->holder == bot->GetGUID() && !(held && IsTankPlayer(held) && !IsTombed(held)))
        return boss;

    return nullptr;
}

char const* GetSgTankStance(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || !bot->IsAlive() || IsTombed(bot) || !IsSgPresent(botAI))
        return nullptr;

    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (bot->getClass() == CLASS_WARRIOR)
        return form != FORM_DEFENSIVESTANCE && botAI->CanCastSpell("defensive stance", bot) ? "defensive stance"
                                                                                             : nullptr;

    if (bot->getClass() != CLASS_DRUID || form == FORM_BEAR || form == FORM_DIREBEAR)
        return nullptr;

    for (char const* spell : {"dire bear form", "bear form"})
        if (botAI->CanCastSpell(spell, bot))
            return spell;

    return nullptr;
}

uint32 GetSgTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || !IsTankPlayer(bot) || IsTombed(bot))
        return 0;

    bool const low = bot->GetHealthPct() < TANK_LOW_PCT;
    bool const breath = st->holder == bot->GetGUID() && BreathCast(boss);
    bool const kills = breath && BreathKills(*st, bot);
    bool const window = breath && (kills ||
                                   (st->phase == IccSindragosaPhaseId::Last &&
                                    BuffetStacks(bot, boss) >= DEFENSIVE_BUFFET_STACKS) ||
                                   bot->GetHealthPct() < HOLDER_LOW_PCT);
    bool const cold = !low && !window && FacesCold(*st, bot, boss, getMSTime());
    if (!low && !window && !cold)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    uint32 const spellId = NextTankDefensive(botAI, bot, noteKind, cold);
    if (spellId || !kills || bot->HasAura(SPELL_SG_ANTI_MAGIC_SHELL))
        return spellId;

    return ReadyTankDefensiveSpell(bot, false, 0, 0);
}

bool IsSgTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsSgLive(botAI) && botAI->GetBot()->GetHealthPct() >= TANK_LAST_RESORT_PCT;
}

bool IsSgTricksHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SgState const* st = bot->getClass() == CLASS_ROGUE && IsDutyBot(bot) ? LiveStateOf(botAI) : nullptr;
    if (!st || getMSTimeDiff(st->pullMs, getMSTime()) >= TRICKS_HOLD_MS)
        return false;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("tricks of the trade target")->Get();
    Player* member = pick ? pick->ToPlayer() : nullptr;
    return !member || !IsTankPlayer(member);
}
}
