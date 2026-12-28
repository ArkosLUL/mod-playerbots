/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingSaves.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "LichKingMoments.h"
#include "LichKingPredict.h"
#include "LichKingTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccLichKing
{
using PredictiveHealing::TankForecast;

namespace
{
constexpr uint32 SIPHON_DEFENSIVE_STACKS = 15;
constexpr float HOLDER_EXTERNAL_PCT = 60.0f;
constexpr uint32 SPELL_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_HAND_OF_SACRIFICE = 6940;
constexpr uint32 SPELL_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_DIVINE_SACRIFICE = 64205;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr uint32 SPELL_ANTI_MAGIC_SHELL = 48707;
constexpr char const* EXTERNALS[] = {"pain suppression", "hand of sacrifice", "guardian spirit", "divine sacrifice"};
constexpr char const* LAY_ON_HANDS = "lay on hands";
constexpr size_t SACRIFICE_RANK = 1;
constexpr size_t GUARDIAN_RANK = 2;
constexpr size_t DIVINE_SACRIFICE_RANK = 3;
constexpr float DIVINE_SACRIFICE_RANGE = 30.0f;

constexpr uint32 OPENING_MS = 10000;
constexpr uint32 SAVE_WAIT_MS = 800;
constexpr uint32 SAVE_GAP_MS = 1500;
constexpr uint32 SAVE_MISSED_MS = 3000;
constexpr int32 SAVE_REACT_MS = 150;
constexpr uint8 EXTERNAL_CUT[] = {40, 30, 100, 30};
constexpr uint8 STRONG_RANK[] = {0, 2, 1, 3};
constexpr uint8 SOONEST_RANK[] = {1, 0, 2, 3};
constexpr uint8 STRONG_PCT = 30;
constexpr uint32 MOMENT_COVER_MS = 1500;
constexpr uint32 MOMENT_ONCE_MS = 15000;
constexpr uint32 SPELL_LAST_STAND = 12975;
constexpr uint32 SPELL_LAST_STAND_HEALTH = 12976;
constexpr size_t DRAIN_SAVES_MIN = 2;
constexpr uint8 SHELL_CUT_PCT = 75;
constexpr uint8 SHELL_CAP_PCT = 50;

struct ButtonWorth
{
    uint32 spell;
    uint8 cutPct;
    uint8 healthPct;
};

constexpr ButtonWorth BUTTONS[] = {
    {SPELL_LAST_STAND, 0, 30}, {871, 60, 0},   {498, 50, 0},   {22812, 20, 0}, {22842, 0, 10},
    {61336, 0, 30},            {55233, 0, 15}, {48792, 30, 0}, {SPELL_ANTI_MAGIC_SHELL, SHELL_CUT_PCT, 0}};

struct SavePick
{
    Player* by = nullptr;
    uint32 spell = 0;
    size_t rank = 0;
};

bool ExternalOn(Player* member)
{
    return member->HasAura(SPELL_PAIN_SUPPRESSION) || member->HasAura(SPELL_HAND_OF_SACRIFICE) ||
           member->HasAura(SPELL_GUARDIAN_SPIRIT) || member->HasAura(SPELL_DIVINE_SACRIFICE);
}

bool ExternalReaches(Player* member, Player* victim, size_t rank, SpellInfo const* info)
{
    if (rank == DIVINE_SACRIFICE_RANK)
        return member->GetGroup() && member->GetGroup() == victim->GetGroup() &&
               member->GetSubGroup() == victim->GetSubGroup() &&
               member->IsWithinDistInMap(victim, DIVINE_SACRIFICE_RANGE);

    return member->IsWithinCombatRange(victim, member->GetSpellMaxRangeForTarget(victim, info)) &&
           member->IsWithinLOSInMap(victim);
}

size_t ExternalRank(Player* member, Player* victim, bool sacrificeOnly, uint32* spellId = nullptr)
{
    PlayerbotAI* ai = member != victim && member->IsAlive() ? GET_PLAYERBOT_AI(member) : nullptr;
    for (size_t i = 0; ai && i < std::size(EXTERNALS); ++i)
    {
        if (sacrificeOnly && i != SACRIFICE_RANK)
            continue;

        uint32 const id = SpellIdOf(ai, EXTERNALS[i]);
        SpellInfo const* info = KnownReady(member, id);
        if (!info || !ExternalReaches(member, victim, i, info))
            continue;

        if (spellId)
            *spellId = id;

        return i;
    }

    return std::size(EXTERNALS);
}

Player* ReaperVictim(std::vector<Player*> const& members, Creature* boss)
{
    for (Player* member : members)
        if (member->IsAlive() && HasReaper(member, boss))
            return member;

    return nullptr;
}

Player* LowHolder(LkState const& st, Player* bot)
{
    Player* holder = PlayerOf(bot, st.holder);
    return holder && holder->IsAlive() && !UnableToAct(holder) && holder->GetHealthPct() < HOLDER_EXTERNAL_PCT
               ? holder
               : nullptr;
}

bool ReaperExternalsHeld(LkState const& st)
{
    return st.phase != IccLichKingPhaseId::One && st.phase != IccLichKingPhaseId::Outro;
}

bool SacrificeOnly(LkState const& st, Player* victim, Creature* boss)
{
    return !HasReaper(victim, boss) && ReaperExternalsHeld(st);
}

bool CutRunning(Player* tank)
{
    return std::any_of(std::begin(BUTTONS), std::end(BUTTONS), [tank](ButtonWorth const& button)
                       { return button.cutPct && button.spell != SPELL_ANTI_MAGIC_SHELL && tank->HasAura(button.spell); });
}

TankForecast const* ForecastOf(LkState const& st, Player* tank)
{
    auto const itr = std::find_if(st.prediction.forecast.begin(), st.prediction.forecast.end(),
                                  [&](TankForecast const& forecast) { return forecast.tank == tank->GetGUID(); });
    return itr != st.prediction.forecast.end() ? &*itr : nullptr;
}

char const* SaveReason(LkState const& st, Player* tank, Creature* boss, uint32 now)
{
    TankForecast const* forecast = ForecastOf(st, tank);
    if (forecast && forecast->shortBy)
        return "death";

    if (st.phase != IccLichKingPhaseId::One || !st.pullMs || getMSTimeDiff(st.pullMs, now) < OPENING_MS)
        return nullptr;

    return FrenzyOn(st, tank) ? "frenzy" : SiphonHigh(st, tank, boss) ? "siphon" : nullptr;
}

bool Covers(TankForecast const* forecast, uint32 cutPct, uint32 healthPct)
{
    return !forecast || !forecast->shortBy ||
           static_cast<uint64>(forecast->killSize) * cutPct + static_cast<uint64>(forecast->maxHealth) * healthPct >=
               static_cast<uint64>(forecast->shortBy) * 100;
}

uint32 ShellAbsorb(uint32 size, uint32 maxHealth)
{
    return std::min(CalculatePct(size, SHELL_CUT_PCT), CalculatePct(maxHealth, SHELL_CAP_PCT));
}

bool ButtonCovers(TankForecast const* forecast, ButtonWorth const& button)
{
    if (button.spell == SPELL_ANTI_MAGIC_SHELL && forecast &&
        forecast->shortBy > ShellAbsorb(forecast->killSize, forecast->maxHealth))
        return false;

    return Covers(forecast, button.cutPct, button.healthPct);
}

bool ButtonCovers(TankForecast const* forecast, uint32 spellId)
{
    auto const itr = std::find_if(std::begin(BUTTONS), std::end(BUTTONS),
                                  [spellId](ButtonWorth const& button) { return button.spell == spellId; });
    return itr != std::end(BUTTONS) && ButtonCovers(forecast, *itr);
}

SavePick PickExternal(LkState const& st, std::vector<Player*> const& members, Player* tank,
                      TankForecast const* forecast, uint32 now, uint8 const* order)
{
    SavePick best;
    auto const rank = [tank, order](SavePick const& pick)
    {
        size_t const place = order && pick.rank < std::size(EXTERNALS) ? order[pick.rank] : pick.rank;
        return std::make_tuple(place, IsLkTankPlayer(pick.by), pick.by->GetExactDist(tank));
    };
    for (Player* member : members)
    {
        auto const missed = st.saveMissedMs.find(member->GetGUID());
        PlayerbotAI* ai = member != tank && IsLkDutyBot(member) && !UnableToAct(member) ? GET_PLAYERBOT_AI(member)
                                                                                        : nullptr;
        if (!ai || (missed != st.saveMissedMs.end() && getMSTimeDiff(missed->second, now) < SAVE_MISSED_MS) ||
            std::any_of(st.saves.begin(), st.saves.end(),
                        [&](auto const& save) { return save.second.by == member->GetGUID(); }))
            continue;

        for (size_t i = 0; i < std::size(EXTERNALS); ++i)
        {
            SavePick const pick{member, SpellIdOf(ai, EXTERNALS[i]), i};
            SpellInfo const* info = KnownReady(member, pick.spell);
            if (info && (!best.by || rank(pick) < rank(best)) && ExternalReaches(member, tank, i, info) &&
                Covers(forecast, EXTERNAL_CUT[i], i == GUARDIAN_RANK ? 100 : 0))
                best = pick;
        }

        SavePick const hands{member, SpellIdOf(ai, LAY_ON_HANDS), std::size(EXTERNALS)};
        if (forecast && forecast->shortBy && !best.by && !tank->HasAura(SPELL_FORBEARANCE))
            if (SpellInfo const* info = KnownReady(member, hands.spell);
                info && ExternalReaches(member, tank, hands.rank, info))
                best = hands;
    }

    return best;
}

bool Presses(LkState const& st, Player* tank, uint32 now)
{
    auto const missed = st.saveMissedMs.find(tank->GetGUID());
    return IsLkDutyBot(tank) && !UnableToAct(tank) &&
           (missed == st.saveMissedMs.end() || getMSTimeDiff(missed->second, now) >= SAVE_MISSED_MS);
}

SavePick PickSave(LkState const& st, std::vector<Player*> const& members, Player* tank, Creature* boss, uint32 now)
{
    bool const physical = !ReaperKills(st, tank, boss);
    TankForecast const* forecast = ForecastOf(st, tank);
    bool const presses = Presses(st, tank, now);
    if (StrikesHarder(tank, boss))
    {
        uint32 const own = presses ? StrongSave(GET_PLAYERBOT_AI(tank)) : 0;
        if (own && ButtonCovers(forecast, own))
            return {tank, own, 0};

        SavePick const external = PickExternal(st, members, tank, forecast, now, STRONG_RANK);
        if (external.by || own)
            return external.by ? external : SavePick{tank, own, 0};
    }

    uint32 const button = presses ? ReadyTankDefensiveSpell(tank, physical, 0, 0) : 0;
    if (button && ButtonCovers(forecast, button))
        return {tank, button, 0};

    if (button)
        for (ButtonWorth const& other : BUTTONS)
            if (!(physical && IsMagicOnlyTankDefensive(other.spell)) && KnownReady(tank, other.spell) &&
                ButtonCovers(forecast, other))
                return {tank, other.spell, 0};

    SavePick const external = PickExternal(st, members, tank, forecast, now, nullptr);
    if (external.by || !button)
        return external;

    return {tank, button, 0};
}

bool IsStrong(ButtonWorth const& button)
{
    return button.spell != SPELL_ANTI_MAGIC_SHELL && std::max(button.cutPct, button.healthPct) >= STRONG_PCT;
}

bool StrongRuns(Player* tank, uint32 forMs)
{
    auto const lasts = [tank, forMs](uint32 spellId)
    {
        Aura const* aura = tank->GetAura(spellId == SPELL_LAST_STAND ? SPELL_LAST_STAND_HEALTH : spellId);
        return aura && (aura->GetDuration() < 0 || static_cast<uint32>(aura->GetDuration()) >= forMs);
    };
    return lasts(SPELL_PAIN_SUPPRESSION) || lasts(SPELL_HAND_OF_SACRIFICE) || lasts(SPELL_GUARDIAN_SPIRIT) ||
           lasts(SPELL_DIVINE_SACRIFICE) ||
           std::any_of(std::begin(BUTTONS), std::end(BUTTONS),
                       [&lasts](ButtonWorth const& button) { return IsStrong(button) && lasts(button.spell); });
}

int32 CooldownOf(Player* tank, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    int32 cooldown = info ? static_cast<int32>(std::max(info->RecoveryTime, info->CategoryRecoveryTime)) : 0;
    tank->ApplySpellMod(spellId, SPELLMOD_COOLDOWN, cooldown);
    return cooldown;
}

uint32 OwnMomentSave(Player* tank, bool strong, bool magic)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(tank);
    uint32 best = 0;
    int32 soonest = 0;
    for (ButtonWorth const& button : BUTTONS)
    {
        if (IsStrong(button) != strong || (!magic && IsMagicOnlyTankDefensive(button.spell)) ||
            !KnownReady(tank, button.spell) || !ai->CanCastSpell(button.spell, tank))
            continue;

        int32 const cooldown = CooldownOf(tank, button.spell);
        if (!best || cooldown < soonest)
        {
            best = button.spell;
            soonest = cooldown;
        }
    }

    return best;
}

SavePick PickMomentSave(LkState const& st, std::vector<Player*> const& members, TankMoment const& moment, uint32 now)
{
    bool const presses = Presses(st, moment.tank, now);
    if (uint32 const own = presses ? OwnMomentSave(moment.tank, true, false) : 0)
        return {moment.tank, own, 0};

    SavePick const external = PickExternal(st, members, moment.tank, nullptr, now, SOONEST_RANK);
    if (external.by || !presses)
        return external;

    uint32 const weak = OwnMomentSave(moment.tank, false, moment.magic);
    return weak ? SavePick{moment.tank, weak, 0} : SavePick();
}

void BookSave(LkState& st, Player* tank, SavePick const& pick, LkMoment moment, std::string const& why, uint32 now)
{
    st.saves[tank->GetGUID()] = {pick.by->GetGUID(), pick.spell, now, moment};
    if (RaidObs::Active())
        RaidObs::Note(tank, "lk.save", why + " " + std::to_string(pick.spell) + " by " + Counter(pick.by->GetGUID()));
}

void CutCast(Player* by, uint32 inMs)
{
    Spell* cast = by->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (cast && cast->getState() == SPELL_STATE_PREPARING &&
        cast->GetCastTimeRemaining() + SAVE_REACT_MS >= static_cast<int32>(inMs))
        by->InterruptSpell(CURRENT_GENERIC_SPELL);
}

void SweepSaves(LkState& st, Player* bot, uint32 now)
{
    for (auto itr = st.saves.begin(); itr != st.saves.end();)
    {
        TankSave const& save = itr->second;
        Player* tank = PlayerOf(bot, itr->first);
        Player* by = PlayerOf(bot, save.by);
        bool const used = by && by->GetSpellHistory()->HasCooldown(save.spell);
        bool const late = getMSTimeDiff(save.sinceMs, now) >= SAVE_WAIT_MS;
        if (used)
        {
            st.momentSaves[static_cast<size_t>(save.moment)] = {itr->first, now};
            if (save.moment != LkMoment::Weak)
                st.savedMs[itr->first] = now;
        }
        else if (late)
            st.saveMissedMs[save.by] = now;

        if (used || late || !by || UnableToAct(by) || !tank || UnableToAct(tank))
            itr = st.saves.erase(itr);
        else
            ++itr;
    }
}

void MirrorExternals(LkState& st)
{
    std::vector<ObjectGuid> dropped;
    for (auto const& [caster, tank] : st.external)
    {
        auto const itr = st.saves.find(tank);
        if (itr == st.saves.end() || itr->second.by != caster)
            dropped.push_back(caster);
    }

    for (ObjectGuid const& guid : dropped)
        st.external.erase(guid);

    for (auto const& [tank, save] : st.saves)
        if (save.by != tank)
            st.external[save.by] = tank;
}
}

Aura* ReaperOn(Player* member, Creature* boss)
{
    return member->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_REAPER, boss));
}

bool HasReaper(Player* member, Creature* boss) { return ReaperOn(member, boss) != nullptr; }

bool ReaperKills(LkState const& st, Player* tank, Creature* boss, uint32 staleMs)
{
    TankForecast const* forecast = ForecastOf(st, tank);
    Aura const* reaper = forecast && forecast->shortBy ? ReaperOn(tank, boss) : nullptr;
    uint32 const inMs = reaper ? static_cast<uint32>(std::max(1, reaper->GetDuration())) : 0;
    return reaper && forecast->killMs >= inMs && forecast->killMs - inMs <= staleMs;
}

bool FrenzyOn(LkState const& st, Player* tank)
{
    for (AddInfo const& add : st.adds)
        if (add.frenzied && add.victim == tank->GetGUID())
            if (Unit* unit = FoeOf(tank, add.guid); unit && !unit->HasUnitState(UNIT_STATE_STUNNED))
                return true;

    return false;
}

bool SiphonHigh(LkState const& st, Player* tank, Creature* boss)
{
    return st.holder == tank->GetGUID() && boss->GetVictim() == tank &&
           boss->GetAuraCount(SPELL_LK_PLAGUE_SIPHON) >= SIPHON_DEFENSIVE_STACKS;
}

bool IsSaved(Player* tank) { return ExternalOn(tank) || RunningTankDefensive(tank, true, 0); }

bool StrikesHarder(Player* tank, Creature* boss)
{
    return boss->GetVictim() == tank && boss->HasAura(SPELL_LK_SOUL_REAPER_HASTE);
}

uint32 StrongSave(PlayerbotAI* botAI)
{
    Player* tank = botAI->GetBot();
    if (CutRunning(tank))
        return 0;

    bool const healthRuns = RunningTankDefensive(tank, true, 0) != nullptr;
    ButtonWorth const* best = nullptr;
    for (ButtonWorth const& button : BUTTONS)
        if (button.spell != SPELL_ANTI_MAGIC_SHELL && (button.cutPct || !healthRuns) &&
            (!best || std::tie(button.cutPct, button.healthPct) > std::tie(best->cutPct, best->healthPct)) &&
            KnownReady(tank, button.spell) && botAI->CanCastSpell(button.spell, tank))
            best = &button;

    return best ? best->spell : 0;
}

void AssignSaves(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    SweepSaves(st, bot, now);
    for (TankForecast const& forecast : st.prediction.forecast)
    {
        Player* tank = PlayerOf(bot, forecast.tank);
        auto const last = st.savedMs.find(forecast.tank);
        if (!tank || st.saves.count(forecast.tank) || IsSaved(tank) ||
            (last != st.savedMs.end() && getMSTimeDiff(last->second, now) < SAVE_GAP_MS))
            continue;

        char const* why = SaveReason(st, tank, boss, now);
        if (!why || (!IsLkDutyBot(tank) && !forecast.shortBy && ReadyTankDefensiveSpell(tank, true, 0, 0)))
            continue;

        SavePick const pick = PickSave(st, members, tank, boss, now);
        if (!pick.by)
            continue;

        BookSave(st, tank, pick, LkMoment::None, why, now);
        if (forecast.shortBy)
            CutCast(pick.by, forecast.killMs);
    }

    MirrorExternals(st);
}

void AssignMomentSaves(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::Three)
        return;

    SweepSaves(st, bot, now);
    for (TankMoment const& moment : LkTankMoments(st, members, boss, now, MOMENT_LEAD_MS))
    {
        ObjectGuid const guid = moment.tank->GetGUID();
        MomentSave& done = st.momentSaves[static_cast<size_t>(moment.kind)];
        bool const once = moment.kind != LkMoment::Low;
        if (once && done.tank == guid && getMSTimeDiff(done.atMs, now) < MOMENT_ONCE_MS)
            continue;

        if (StrongRuns(moment.tank, moment.inMs + (once ? MOMENT_COVER_MS : 0)))
        {
            if (moment.kind != LkMoment::Strike)
                done = {guid, now};

            continue;
        }

        auto const booked = st.saves.find(guid);
        auto const last = st.savedMs.find(guid);
        if ((booked != st.saves.end() && booked->second.moment != LkMoment::Weak) ||
            (last != st.savedMs.end() && getMSTimeDiff(last->second, now) < SAVE_GAP_MS))
            continue;

        SavePick const pick = PickMomentSave(st, members, moment, now);
        if (!pick.by)
            continue;

        BookSave(st, moment.tank, pick, moment.kind, LkMomentName(moment.kind), now);
        CutCast(pick.by, std::min(moment.inMs, SAVE_WAIT_MS));
    }

    for (Player* tank : members)
    {
        bool const reaper = HasReaper(tank, boss);
        if (!IsLkTankPlayer(tank) || !tank->IsAlive() || st.saves.count(tank->GetGUID()) ||
            (!reaper && tank->GetHealthPct() >= LkLowPct(st, tank)) || !Presses(st, tank, now) || IsSaved(tank) ||
            RunningTankDefensive(tank, false, 0))
            continue;

        if (uint32 const weak = OwnMomentSave(tank, false, reaper))
            BookSave(st, tank, {tank, weak, 0}, LkMoment::Weak, LkMomentName(LkMoment::Weak), now);
    }

    MirrorExternals(st);
}

void AssignReaperExternal(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss)
{
    if (BooksSaves(st.phase))
        return;

    st.saves.clear();
    Player* victim = nullptr;
    if (boss->IsInCombat())
    {
        victim = ReaperVictim(members, boss);
        if (!victim)
            victim = LowHolder(st, bot);
    }

    bool const sacrificeOnly = victim && SacrificeOnly(st, victim, boss);
    bool keep = false;
    std::vector<ObjectGuid> dropped;
    for (auto const& [caster, target] : st.external)
    {
        Player* member = PlayerOf(bot, caster);
        if (victim && !keep && target == victim->GetGUID() && !ExternalOn(victim) && member &&
            !UnableToAct(member) && ExternalRank(member, victim, sacrificeOnly) < std::size(EXTERNALS))
            keep = true;
        else
            dropped.push_back(caster);
    }

    for (ObjectGuid const& guid : dropped)
        st.external.erase(guid);

    if (keep || !victim || ExternalOn(victim))
        return;

    Player* best = nullptr;
    auto const rank = [victim, sacrificeOnly](Player* member)
    {
        return std::make_tuple(ExternalRank(member, victim, sacrificeOnly), IsLkTankPlayer(member),
                               member->GetExactDist(victim));
    };
    for (Player* member : members)
        if (IsLkDutyBot(member) && !UnableToAct(member) &&
            ExternalRank(member, victim, sacrificeOnly) < std::size(EXTERNALS) && (!best || rank(member) < rank(best)))
            best = member;

    if (best)
        st.external[best->GetGUID()] = victim->GetGUID();
}

void AssignDrainSave(LkState& st, Player* bot, std::vector<Player*> const& members)
{
    Player* victim = PlayerOf(bot, st.drained);
    Player* saver = PlayerOf(bot, st.drainSaver.Get());
    if (saver && victim && !UnableToAct(saver) && KnownReady(saver, st.drainSpell))
        return;

    st.drainSaver = ObjectGuid::Empty;
    st.drainSpell = 0;
    if (!victim || ExternalOn(victim))
        return;

    size_t ready = 0;
    Player* best = nullptr;
    auto bestRank = std::make_tuple(size_t(0), 0.0f);
    for (Player* member : members)
    {
        PlayerbotAI* ai = member != victim && IsLkDutyBot(member) && !UnableToAct(member) ? GET_PLAYERBOT_AI(member)
                                                                                          : nullptr;
        for (size_t i = 0; ai && i < DIVINE_SACRIFICE_RANK; ++i)
        {
            uint32 const spellId = SpellIdOf(ai, EXTERNALS[i]);
            SpellInfo const* info = KnownReady(member, spellId);
            if (!info)
                continue;

            ++ready;
            auto const rank = std::make_tuple(i == SACRIFICE_RANK ? size_t(0) : size_t(1), member->GetExactDist(victim));
            if (i == GUARDIAN_RANK || IsLkTankPlayer(member) || st.external.count(member->GetGUID()) ||
                !ExternalReaches(member, victim, i, info) || (best && !(rank < bestRank)))
                continue;

            best = member;
            bestRank = rank;
            st.drainSpell = spellId;
        }
    }

    if (!best || ready < DRAIN_SAVES_MIN)
        return;

    st.drainSaver = best->GetGUID();
    if (best->HasUnitState(UNIT_STATE_CASTING))
        GET_PLAYERBOT_AI(best)->RequestSpellInterrupt();
}

uint32 OwnSave(LkState const& st, Player* tank)
{
    auto const itr = st.saves.find(tank->GetGUID());
    return itr != st.saves.end() && itr->second.by == tank->GetGUID() ? itr->second.spell : 0;
}

char const* HumanSaveCall(LkState const& st, Player* tank, Creature* boss, uint32 now)
{
    return IsSaved(tank) || st.saves.count(tank->GetGUID()) ? nullptr : SaveReason(st, tank, boss, now);
}

Unit* GetLkReaperExternal(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot) || UnableToAct(bot))
        return nullptr;

    if (st->drainSaver.Get() == bot->GetGUID())
        if (Player* drained = PlayerOf(bot, st->drained);
            drained && !ExternalOn(drained) && botAI->CanCastSpell(st->drainSpell, drained))
        {
            spellId = st->drainSpell;
            return drained;
        }

    auto const itr = st->external.find(bot->GetGUID());
    Player* victim = itr != st->external.end() ? PlayerOf(bot, itr->second) : nullptr;
    bool self = false;
    if (victim && BooksSaves(st->phase))
    {
        auto const save = st->saves.find(victim->GetGUID());
        spellId = save != st->saves.end() && save->second.by == bot->GetGUID() ? save->second.spell : 0;
        self = spellId == SPELL_DIVINE_SACRIFICE;
    }
    else if (victim && !ExternalOn(victim))
        self = ExternalRank(bot, victim, SacrificeOnly(*st, victim, boss), &spellId) == DIVINE_SACRIFICE_RANK;

    Unit* target = self ? static_cast<Unit*>(bot) : victim;
    if (!spellId || !botAI->CanCastSpell(spellId, target))
    {
        spellId = 0;
        return nullptr;
    }

    return target;
}

bool IsLkMomentExternalDue(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    uint32 spellId = 0;
    return st && st->phase == IccLichKingPhaseId::Three && GetLkReaperExternal(botAI, spellId);
}

bool IsLkExternalHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && ReaperExternalsHeld(*st);
}

bool IsLkSaveHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && PredictsSaves(st->phase);
}

bool IsLkSacrificeHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->phase == IccLichKingPhaseId::Three;
}
}
