/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingPredict.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "LichKingHealers.h"
#include "LichKingInfest.h"
#include "LichKingSaves.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 PREDICT_MS = 50;
constexpr uint32 FORECAST_MS = 3500;
constexpr float HIT_REACH = 3.0f;

constexpr float AHEAD_FLOOR_PCT = 40.0f;
constexpr uint32 AHEAD_LAND_MS = 300;
constexpr uint32 AHEAD_LATER_MS = 200;
constexpr uint32 AHEAD_HOLD_MS = 400;
constexpr uint32 AHEAD_EARLY_MS = 100;
constexpr float AHEAD_ROOM = 0.7f;
constexpr uint32 LET_GO_MS = 200;
constexpr float LET_GO_PCT = 90.0f;
constexpr uint32 LANDED_SLACK_MS = 60;

constexpr uint32 SPIKE_MS = 2500;
constexpr uint32 REACT_MS = 150;
constexpr uint32 BREAK_FROM_MS = 300;
constexpr float UNREAD_HEAL_PCT = 15.0f;

constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 SPELL_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SWIFTMEND_HOTS = 0x50;

constexpr char const* AHEAD_HEALS[] = {"holy light", "greater heal", "healing wave", "nourish"};
constexpr char const* SHIELD = "power word: shield";
constexpr char const* SWIFTMEND = "swiftmend";
constexpr char const* PENANCE = "penance";
constexpr char const* SPIKE_HEALS[] = {"holy shock",   SWIFTMEND,       "riptide",      PENANCE,
                                       SHIELD,         "holy light",    "greater heal", "healing wave",
                                       "nourish",      "flash heal",    "lesser healing wave", "flash of light"};

struct Fall
{
    bool found = false;
    TankHit hit;
    int64 left = 0;
};

struct SpikeOption
{
    uint32 spell = 0;
    uint32 landMs = 0;
    uint32 amount = 0;
    bool instant = false;
    bool breaks = false;
};

Spell* Preparing(Player* member)
{
    Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return spell && spell->getState() == SPELL_STATE_PREPARING ? spell : nullptr;
}

uint32 CastLeftMs(Spell* spell) { return static_cast<uint32>(std::max(0, spell->GetCastTimeRemaining())); }

Player* HealTarget(Spell* cast)
{
    Unit* target =
        cast && cast->m_spellInfo->HasEffect(SPELL_EFFECT_HEAL) ? cast->m_targets.GetUnitTarget() : nullptr;
    return target ? target->ToPlayer() : nullptr;
}

bool Resurrects(Spell* cast)
{
    return cast->m_spellInfo->HasEffect(SPELL_EFFECT_RESURRECT) ||
           cast->m_spellInfo->HasEffect(SPELL_EFFECT_RESURRECT_NEW);
}

bool CanHeal(Player* healer)
{
    return IsLkDutyBot(healer) && IsLkHealer(healer) && !UnableToAct(healer) &&
           !healer->HasUnitState(UNIT_STATE_LOST_CONTROL) && !healer->HasUnitFlag(UNIT_FLAG_SILENCED);
}

uint32 PhysicalAbsorb(Player* tank)
{
    int64 sum = 0;
    for (AuraEffect const* shield : tank->GetAuraEffectsByType(SPELL_AURA_SCHOOL_ABSORB))
        if (shield->GetMiscValue() & SPELL_SCHOOL_MASK_NORMAL)
            sum += std::max(0, shield->GetAmount());

    return static_cast<uint32>(std::min<int64>(sum, tank->GetMaxHealth()));
}

uint32 HitSize(Creature* unit, Player* tank)
{
    uint32 const armored = Unit::CalcArmorReducedDamage(
        unit, tank, static_cast<uint32>(unit->GetFloatValue(UNIT_FIELD_MAXDAMAGE)), nullptr, 0, BASE_ATTACK);
    return static_cast<uint32>(armored * tank->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN,
                                                                                SPELL_SCHOOL_MASK_NORMAL));
}

void AddHit(TankForecast& forecast, Creature* unit, Player* tank)
{
    if (!unit || !unit->IsAlive() || unit->GetVictim() != tank || unit->HasReactState(REACT_PASSIVE) ||
        unit->HasUnitState(UNIT_STATE_STUNNED) || !unit->IsWithinMeleeRange(tank, HIT_REACH))
        return;

    uint32 inMs = static_cast<uint32>(std::max(0, static_cast<int32>(unit->getAttackTimer(BASE_ATTACK))));
    for (CurrentSpellTypes const slot : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
        if (Spell* cast = unit->GetCurrentSpell(slot))
            inMs = std::max(inMs, CastLeftMs(cast));

    if (inMs <= FORECAST_MS)
        forecast.hits.push_back({unit->GetGUID(), inMs, HitSize(unit, tank)});
}

uint32 HealAmount(Player* healer, SpellInfo const* info, Player* target)
{
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        if (info->Effects[i].Effect != SPELL_EFFECT_HEAL)
            continue;

        int32 const base = info->Effects[i].CalcValue(healer);
        if (base <= 1)
            break;

        uint32 const done = healer->SpellHealingBonusDone(target, info, static_cast<uint32>(base), HEAL, i);
        return target->SpellHealingBonusTaken(healer, info, done, HEAL);
    }

    return static_cast<uint32>(target->GetMaxHealth() * UNREAD_HEAL_PCT / 100.0f);
}

bool Helps(Player* healer, Player* target, Player* tank)
{
    return target == tank || HoldsLkBeacon(healer, tank);
}

void AddGain(LkState& st, Player* healer, Player* target, uint32 inMs, uint32 amount)
{
    for (TankForecast& forecast : st.forecast)
        if (Player* tank = PlayerOf(healer, forecast.tank); tank && Helps(healer, target, tank))
            forecast.gains.push_back({inMs, amount});
}

void BuildForecast(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members)
{
    st.forecast.clear();
    std::vector<Player*> tanks;
    for (Player* member : members)
        if (IsLkTankPlayer(member) && !member->GetVehicle() && !InFrostmourne(member))
            tanks.push_back(member);

    auto const rank = [&st](Player* tank)
    { return std::make_tuple(tank->GetGUID() != st.holder, tank->GetGUID() != st.freeTank, tank->GetGUID()); };
    std::sort(tanks.begin(), tanks.end(), [&rank](Player* a, Player* b) { return rank(a) < rank(b); });
    for (Player* tank : tanks)
    {
        TankForecast forecast;
        forecast.tank = tank->GetGUID();
        forecast.health = tank->GetHealth();
        forecast.maxHealth = std::max<uint32>(tank->GetMaxHealth(), 1);
        forecast.absorb = PhysicalAbsorb(tank);
        AddHit(forecast, boss, tank);
        for (AddInfo const& add : st.adds)
            if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged)
                AddHit(forecast, CreatureOf(bot, add.guid), tank);

        std::sort(forecast.hits.begin(), forecast.hits.end(),
                  [](TankHit const& a, TankHit const& b) { return a.inMs < b.inMs; });
        st.forecast.push_back(std::move(forecast));
    }

    for (Player* member : members)
    {
        Spell* spell = Preparing(member);
        if (Player* healed = HealTarget(spell))
            AddGain(st, member, healed, CastLeftMs(spell), HealAmount(member, spell->m_spellInfo, healed));
    }
}

Fall FirstUnder(TankForecast const& forecast, uint32 untilMs, int64 limit)
{
    std::vector<HealGain> gains = forecast.gains;
    std::sort(gains.begin(), gains.end(), [](HealGain const& a, HealGain const& b) { return a.inMs < b.inMs; });
    int64 health = forecast.health;
    int64 absorb = forecast.absorb;
    auto gain = gains.begin();
    for (TankHit const& hit : forecast.hits)
    {
        if (hit.inMs > untilMs)
            break;

        for (; gain != gains.end() && gain->inMs <= hit.inMs; ++gain)
            health = std::min<int64>(forecast.maxHealth, health + gain->amount);

        int64 const soaked = std::min<int64>(absorb, hit.size);
        absorb -= soaked;
        health -= hit.size - soaked;
        if (health <= limit)
            return {true, hit, health};
    }

    return {};
}

bool HealsTank(LkState const& st, Player* healer, Spell* cast)
{
    Player* healed = HealTarget(cast);
    return healed && std::any_of(st.forecast.begin(), st.forecast.end(),
                                 [&](TankForecast const& forecast)
                                 {
                                     Player* tank = PlayerOf(healer, forecast.tank);
                                     return tank && Helps(healer, healed, tank);
                                 });
}

bool CanAnswer(Player* healer, std::string_view name, SpellInfo const* info, Player* tank)
{
    if (name == SHIELD)
        return !tank->HasAura(SPELL_WEAKENED_SOUL);

    if (name == SWIFTMEND)
        return tank->GetAuraEffect(SPELL_AURA_PERIODIC_HEAL, SPELLFAMILY_DRUID, SWIFTMEND_HOTS, 0, 0) != nullptr;

    bool const still = name == PENANCE || info->CalcCastTime(healer) > 0;
    return !still || (!healer->isMoving() && !HasPlague(healer));
}

bool Prolongs(TankForecast const& forecast, Fall const& fall, SpikeOption const& option)
{
    TankForecast healed = forecast;
    healed.gains.push_back({option.landMs, option.amount});
    Fall const next = FirstUnder(healed, SPIKE_MS, 0);
    return !next.found || next.hit.inMs > fall.hit.inMs || next.left > fall.left;
}

bool OptionFor(LkState const& st, Player* healer, Player* tank, TankForecast const& forecast, Fall const& fall,
               bool breaks, SpikeOption& best)
{
    PlayerbotAI* ai = CanHeal(healer) && !st.cover.count(healer->GetGUID()) ? GET_PLAYERBOT_AI(healer) : nullptr;
    if (!ai || !InHealReach(healer, tank))
        return false;

    uint32 busyMs = 0;
    Spell* cast = Preparing(healer);
    if (cast)
        busyMs = CastLeftMs(cast);
    else if (Spell* channel = healer->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        busyMs = CastLeftMs(channel);

    if (breaks && (!cast || busyMs < BREAK_FROM_MS || HealsTank(st, healer, cast) || Resurrects(cast)))
        return false;

    best = {};
    for (char const* name : SPIKE_HEALS)
    {
        SpellInfo const* info = KnownReady(healer, SpellIdOf(ai, name));
        if (!info || !CanAnswer(healer, name, info, tank))
            continue;

        uint32 const castMs = info->IsChanneled() ? 0 : info->CalcCastTime(healer);
        uint32 const lockMs = breaks ? 0 : std::max(busyMs, healer->GetSpellHistory()->GetRemainingGlobalCooldown(info));
        SpikeOption option{info->Id, lockMs + REACT_MS + castMs, HealAmount(healer, info, tank), !castMs, breaks};
        if (option.landMs >= fall.hit.inMs || (best.spell && best.instant && !option.instant) ||
            (best.spell && best.instant == option.instant && best.amount >= option.amount) ||
            !Prolongs(forecast, fall, option))
            continue;

        best = option;
    }

    return best.spell != 0;
}

void AnswerSpike(LkState& st, Player* bot, TankForecast& forecast, std::vector<Player*> const& healers,
                 std::unordered_map<ObjectGuid, SpikeAnswer>& answers)
{
    Player* tank = PlayerOf(bot, forecast.tank);
    if (!tank || tank->HasAura(SPELL_GUARDIAN_SPIRIT))
        return;

    Fall fall = FirstUnder(forecast, SPIKE_MS, 0);
    if (!fall.found)
        return;

    forecast.killMs = std::max<uint32>(fall.hit.inMs, 1);
    forecast.killSize = fall.hit.size;
    for (bool const breaks : {false, true})
        while (fall.found)
        {
            Player* pick = nullptr;
            SpikeOption picked;
            auto const rank = [&](Player* healer, SpikeOption const& option)
            {
                auto const itr = st.spikes.find(healer->GetGUID());
                return std::make_tuple(itr == st.spikes.end() || itr->second.tank != forecast.tank, !option.instant,
                                       option.landMs, healer->GetGUID());
            };
            for (Player* healer : healers)
            {
                SpikeOption option;
                if (answers.count(healer->GetGUID()) ||
                    !OptionFor(st, healer, tank, forecast, fall, breaks, option) ||
                    (pick && rank(pick, picked) < rank(healer, option)))
                    continue;

                pick = healer;
                picked = option;
            }

            if (!pick)
                break;

            if (picked.breaks)
                pick->InterruptSpell(CURRENT_GENERIC_SPELL);

            answers[pick->GetGUID()] = {forecast.tank, picked.spell, fall.hit.inMs, static_cast<uint32>(1 - fall.left)};
            AddGain(st, pick, tank, picked.landMs, picked.amount);
            fall = FirstUnder(forecast, SPIKE_MS, 0);
        }

    if (fall.found)
        forecast.shortBy = static_cast<uint32>(1 - fall.left);
}

void AssignSpikes(LkState& st, Player* bot, std::vector<Player*> const& healers)
{
    std::unordered_map<ObjectGuid, SpikeAnswer> answers;
    std::vector<std::pair<uint32, size_t>> order;
    for (size_t i = 0; i < st.forecast.size(); ++i)
    {
        Fall const fall = FirstUnder(st.forecast[i], SPIKE_MS, 0);
        if (fall.found)
            order.emplace_back(fall.hit.inMs, i);
    }

    std::sort(order.begin(), order.end());
    for (auto const& entry : order)
        AnswerSpike(st, bot, st.forecast[entry.second], healers, answers);

    st.spikes.swap(answers);
}

SpellInfo const* AheadHeal(Player* healer)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(healer);
    for (char const* name : AHEAD_HEALS)
        if (SpellInfo const* info = ai ? KnownReady(healer, SpellIdOf(ai, name)) : nullptr)
            return info;

    return nullptr;
}

Player* AheadTarget(LkState const& st, Player* healer, Player* tank)
{
    if (!HoldsLkBeacon(healer, tank))
        return InHealReach(healer, tank) ? tank : nullptr;

    if (Player* feed = LkBeaconFeed(st, healer))
        return feed;

    Player* lowest = nullptr;
    for (TankForecast const& forecast : st.forecast)
        if (Player* other = PlayerOf(healer, forecast.tank);
            other && other != tank && (!lowest || other->GetHealthPct() < lowest->GetHealthPct()) &&
            InHealReach(healer, other))
            lowest = other;

    return lowest ? lowest : InHealReach(healer, tank) ? tank : nullptr;
}

std::vector<Player*> DyingMembers(std::vector<Player*> const& members)
{
    std::vector<Player*> dying;
    for (Player* member : members)
    {
        uint32 const under = IsLkInfested(member) ? sPlayerbotAIConfig.LowHealth : sPlayerbotAIConfig.CriticalHealth;
        if (member->GetHealthPct() < under && !member->GetVehicle() && !IsLkTankPlayer(member) &&
            std::none_of(members.begin(), members.end(),
                         [member](Player* healer) { return HealTarget(Preparing(healer)) == member; }))
            dying.push_back(member);
    }

    return dying;
}

bool YieldsToDying(LkState const& st, Player* healer, std::vector<Player*>& dying)
{
    auto const itr = std::find_if(dying.begin(), dying.end(),
                                  [healer](Player* member) { return InHealReach(healer, member); });
    if (itr == dying.end() || IsLkTankHealDue(GET_PLAYERBOT_AI(healer)) ||
        std::any_of(st.forecast.begin(), st.forecast.end(), [](TankForecast const& forecast)
                    { return FirstUnder(forecast, FORECAST_MS, 0).found; }))
        return false;

    dying.erase(itr);
    return true;
}

void PlanAhead(LkState& st, Player* healer, std::vector<Player*>& dying, uint32 now)
{
    SpellInfo const* info = CanHeal(healer) && !healer->isMoving() && !st.cover.count(healer->GetGUID()) &&
                                    !healer->GetCurrentSpell(CURRENT_GENERIC_SPELL) &&
                                    !healer->GetCurrentSpell(CURRENT_CHANNELED_SPELL)
                                ? AheadHeal(healer)
                                : nullptr;
    if (!info || YieldsToDying(st, healer, dying))
        return;

    uint32 const castMs = info->CalcCastTime(healer);
    HealAhead plan;
    bool planFollowed = false;
    uint32 startIn = 0;
    uint32 amount = 0;
    for (TankForecast const& forecast : st.forecast)
    {
        Player* tank = PlayerOf(healer, forecast.tank);
        Player* target = tank && !forecast.hits.empty() ? AheadTarget(st, healer, tank) : nullptr;
        if (!target)
            continue;

        int64 const floor = static_cast<int64>(forecast.maxHealth * AHEAD_FLOOR_PCT / 100.0f);
        Fall const fall = FirstUnder(forecast, forecast.hits.front().inMs + castMs + AHEAD_LATER_MS, floor);
        int32 const leftPct = static_cast<int32>(fall.left * 100 / forecast.maxHealth);
        bool const followed = std::any_of(forecast.gains.begin(), forecast.gains.end(),
                                          [&](HealGain const& gain) { return gain.inMs > fall.hit.inMs; });
        if (!fall.found ||
            (plan.spell && std::make_tuple(followed, leftPct) >= std::make_tuple(planFollowed, plan.leftPct)))
            continue;

        planFollowed = followed;
        amount = HealAmount(healer, info, target);
        bool const room = forecast.health + amount * AHEAD_ROOM <= forecast.maxHealth;
        startIn = room || fall.hit.inMs + AHEAD_LAND_MS <= castMs ? 0 : fall.hit.inMs + AHEAD_LAND_MS - castMs;
        plan.tank = forecast.tank;
        plan.target = target->GetGUID();
        plan.by = fall.hit.by;
        plan.spell = info->Id;
        plan.startMs = now + startIn;
        plan.size = fall.hit.size;
        plan.leftPct = leftPct;
    }

    if (!plan.spell)
        return;

    st.aheads[healer->GetGUID()] = plan;
    if (Player* target = PlayerOf(healer, plan.target))
        AddGain(st, healer, target, startIn + castMs, amount);
}

void NoteAhead(Player* healer, char const* what, HealAhead const& cast)
{
    if (RaidObs::Active())
        RaidObs::Note(healer, "lk.ahead", Tag(what, cast.tank));
}

void EndAhead(Player* healer, HealAhead const& cast, uint32 now)
{
    NoteAhead(healer, cast.leftMs <= getMSTimeDiff(cast.seenMs, now) + LANDED_SLACK_MS ? "through" : "broken", cast);
}

bool SpareAhead(LkState const& st, Player* healer, Player* target, uint32 leftMs)
{
    if (!target || target->GetHealthPct() < LET_GO_PCT)
        return false;

    return std::none_of(st.forecast.begin(), st.forecast.end(),
                        [&](TankForecast const& forecast)
                        {
                            Player* tank = PlayerOf(healer, forecast.tank);
                            return tank && Helps(healer, target, tank) &&
                                   (tank->GetHealthPct() < LET_GO_PCT ||
                                    (!forecast.hits.empty() && forecast.hits.front().inMs <= leftMs));
                        });
}

void FollowAheads(LkState& st, Player* bot, uint32 now)
{
    for (auto itr = st.aheadCasts.begin(); itr != st.aheadCasts.end();)
    {
        HealAhead& cast = itr->second;
        Player* healer = PlayerOf(bot, itr->first);
        Spell* spell = healer ? Preparing(healer) : nullptr;
        if (!healer)
        {
            itr = st.aheadCasts.erase(itr);
            continue;
        }

        if (!spell || spell->m_spellInfo->Id != cast.spell)
        {
            EndAhead(healer, cast, now);
            itr = st.aheadCasts.erase(itr);
            continue;
        }

        cast.seenMs = now;
        cast.leftMs = CastLeftMs(spell);
        Unit* target = spell->m_targets.GetUnitTarget();
        if (cast.leftMs > LET_GO_MS || !SpareAhead(st, healer, target ? target->ToPlayer() : nullptr, cast.leftMs))
        {
            ++itr;
            continue;
        }

        healer->InterruptSpell(CURRENT_GENERIC_SPELL);
        NoteAhead(healer, "let go", cast);
        itr = st.aheadCasts.erase(itr);
    }
}
}

bool PredictsHits(IccLichKingPhaseId phase) { return phase == IccLichKingPhaseId::One; }

void UpdatePrediction(LkState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.predicted && getMSTimeDiff(st.predictMs, now) < PREDICT_MS)
        return;

    st.predicted = true;
    st.predictMs = now;
    if (!PredictsHits(st.phase) || !boss->IsInCombat())
    {
        st.forecast.clear();
        st.aheads.clear();
        st.aheadCasts.clear();
        st.spikes.clear();
        return;
    }

    std::vector<Player*> const members = LkMembersOnMap(bot);
    std::vector<Player*> const healers = LkHealerOrder(members);
    BuildForecast(st, bot, boss, members);
    FollowAheads(st, bot, now);
    AssignSpikes(st, bot, healers);
    AssignSaves(st, bot, members, boss, now);

    st.aheads.clear();
    std::vector<Player*> dying = DyingMembers(members);
    for (Player* healer : healers)
    {
        auto const role = st.healer.find(healer->GetGUID());
        if (role != st.healer.end() && static_cast<LkHealerRole>(role->second) == LkHealerRole::Tanks &&
            !st.spikes.count(healer->GetGUID()))
            PlanAhead(st, healer, dying, now);
    }
}

Player* GetLkHealAhead(PlayerbotAI* botAI, HealAhead& plan, bool& hold)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !PredictsHits(st->phase) || UnableToAct(bot) || bot->isMoving())
        return nullptr;

    auto const itr = st->aheads.find(bot->GetGUID());
    if (itr == st->aheads.end())
        return nullptr;

    int32 const leftMs = static_cast<int32>(itr->second.startMs - getMSTime());
    uint32 shield = 0;
    if (leftMs > static_cast<int32>(AHEAD_HOLD_MS) || GetLkBeaconTarget(botAI) || GetLkInfestShieldTarget(botAI, shield))
        return nullptr;

    plan = itr->second;
    hold = leftMs > static_cast<int32>(AHEAD_EARLY_MS);
    Player* target = PlayerOf(bot, plan.target);
    return target && target->IsAlive() ? target : nullptr;
}

void NoteLkHealAhead(PlayerbotAI* botAI, HealAhead const& plan)
{
    Player* bot = botAI->GetBot();
    Spell* spell = Preparing(bot);
    if (!spell)
        return;

    uint32 const now = getMSTime();
    HealAhead cast = plan;
    cast.seenMs = now;
    cast.leftMs = CastLeftMs(spell);
    HealAhead last;
    if (NoteLkAheadCast(botAI, cast, last))
        EndAhead(bot, last, now);

    if (RaidObs::Active())
        RaidObs::Note(bot, "lk.ahead",
                      "cast " + Counter(cast.tank) + " by " + Counter(cast.by) + " size " + std::to_string(cast.size) +
                          " left " + std::to_string(cast.leftPct));
}

Player* GetLkSpikeHeal(PlayerbotAI* botAI, SpikeAnswer& answer)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !PredictsHits(st->phase) || UnableToAct(bot))
        return nullptr;

    auto const itr = st->spikes.find(bot->GetGUID());
    if (itr == st->spikes.end())
        return nullptr;

    answer = itr->second;
    Player* tank = PlayerOf(bot, answer.tank);
    return tank && tank->IsAlive() && InHealReach(bot, tank) ? tank : nullptr;
}

void NoteLkSpikeHeal(PlayerbotAI* botAI, SpikeAnswer const& answer)
{
    Player* bot = botAI->GetBot();
    NoteLkSpikeAnswered(botAI);
    if (RaidObs::Active())
        RaidObs::Note(bot, "lk.spike",
                      Counter(answer.tank) + " with " + std::to_string(answer.spell) + " in " +
                          std::to_string(answer.killMs) + " short " + std::to_string(answer.shortBy));
}
}
