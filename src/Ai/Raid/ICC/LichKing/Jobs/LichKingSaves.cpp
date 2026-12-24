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
#include "LichKingPredict.h"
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
constexpr uint8 SHELL_CUT_PCT = 75;
constexpr uint8 SHELL_CAP_PCT = 50;

struct ButtonWorth
{
    uint32 spell;
    uint8 cutPct;
    uint8 healthPct;
};

constexpr ButtonWorth BUTTONS[] = {
    {12975, 0, 30}, {871, 60, 0},   {498, 50, 0},   {22812, 20, 0},                              {22842, 0, 10},
    {61336, 0, 30}, {55233, 0, 15}, {48792, 30, 0}, {SPELL_ANTI_MAGIC_SHELL, SHELL_CUT_PCT, 0}};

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
                      TankForecast const* forecast, uint32 now)
{
    SavePick best;
    auto const rank = [tank](SavePick const& pick)
    { return std::make_tuple(pick.rank, IsLkTankPlayer(pick.by), pick.by->GetExactDist(tank)); };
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

SavePick PickSave(LkState const& st, std::vector<Player*> const& members, Player* tank, Creature* boss, uint32 now)
{
    bool const physical = !ReaperKills(st, tank, boss);
    TankForecast const* forecast = ForecastOf(st, tank);
    auto const missed = st.saveMissedMs.find(tank->GetGUID());
    bool const presses = IsLkDutyBot(tank) && !UnableToAct(tank) &&
                         (missed == st.saveMissedMs.end() || getMSTimeDiff(missed->second, now) >= SAVE_MISSED_MS);
    uint32 const button = presses ? ReadyTankDefensiveSpell(tank, physical, 0, 0) : 0;
    if (button && ButtonCovers(forecast, button))
        return {tank, button, 0};

    if (button)
        for (ButtonWorth const& other : BUTTONS)
            if (!(physical && IsMagicOnlyTankDefensive(other.spell)) && KnownReady(tank, other.spell) &&
                ButtonCovers(forecast, other))
                return {tank, other.spell, 0};

    SavePick const external = PickExternal(st, members, tank, forecast, now);
    if (external.by || !button)
        return external;

    return {tank, button, 0};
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

bool ShellLasts(Player* tank, uint32 forMs)
{
    Aura const* shell = tank->GetAura(SPELL_ANTI_MAGIC_SHELL);
    return shell && shell->GetDuration() >= static_cast<int32>(forMs);
}

uint32 ShellAbsorb(uint32 size, uint32 maxHealth)
{
    return std::min(CalculatePct(size, SHELL_CUT_PCT), CalculatePct(maxHealth, SHELL_CAP_PCT));
}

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

void AssignSaves(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    for (auto itr = st.saves.begin(); itr != st.saves.end();)
    {
        TankSave const& save = itr->second;
        Player* tank = PlayerOf(bot, itr->first);
        Player* by = PlayerOf(bot, save.by);
        bool const used = by && by->GetSpellHistory()->HasCooldown(save.spell);
        bool const late = getMSTimeDiff(save.sinceMs, now) >= SAVE_WAIT_MS;
        if (used)
            st.savedMs[itr->first] = now;
        else if (late)
            st.saveMissedMs[save.by] = now;

        if (used || late || !by || UnableToAct(by) || !tank || UnableToAct(tank))
            itr = st.saves.erase(itr);
        else
            ++itr;
    }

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

        st.saves[forecast.tank] = {pick.by->GetGUID(), pick.spell, now};
        Spell* cast = pick.by->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (forecast.shortBy && cast && cast->getState() == SPELL_STATE_PREPARING &&
            cast->GetCastTimeRemaining() + SAVE_REACT_MS >= static_cast<int32>(forecast.killMs))
            pick.by->InterruptSpell(CURRENT_GENERIC_SPELL);

        if (RaidObs::Active())
            RaidObs::Note(tank, "lk.save",
                          std::string(why) + " " + std::to_string(pick.spell) + " by " + Counter(pick.by->GetGUID()));
    }

    MirrorExternals(st);
}

void AssignReaperExternal(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss)
{
    if (PredictsHits(st.phase))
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

    auto const itr = st->external.find(bot->GetGUID());
    Player* victim = itr != st->external.end() ? PlayerOf(bot, itr->second) : nullptr;
    bool self = false;
    if (victim && PredictsHits(st->phase))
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

bool IsLkExternalHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && ReaperExternalsHeld(*st);
}

bool IsLkSaveHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && PredictsHits(st->phase);
}
}
