/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaTombModel.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SindragosaState.h"
#include "SindragosaTargets.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 RELEASE_LAND_MS = 400;
constexpr float MARGIN_PCT_25 = 1.0f;
constexpr float MARGIN_PCT_10 = 2.0f;
constexpr float OPEN_SPARE_PCT = 1.0f;
constexpr float DRAIN_PRIOR_PCT_S = 0.5f;
constexpr float DRAIN_MIN_PCT_S = 0.5f;
constexpr float DRAIN_TAU_MS = 1500.0f;
constexpr int32 SOON_MS = 1000;
constexpr int32 MAX_TICKS = 64;
constexpr float CHAIN_REACH = 10.0f;
constexpr float CLEAVE_REACH = 5.0f;
constexpr float AROUND_REACH = 10.0f;
constexpr float AREA_RADIUS_FALLBACK = 8.0f;
constexpr float SWING_CRIT = 1.5f;
constexpr float PET_HITS = 2.0f;
constexpr float MIN_TRAVEL = 5.0f;
constexpr uint32 NOTE_MS = 500;
constexpr uint32 SPELL_SG_BLADE_FLURRY = 13877;
constexpr uint32 SPELL_SG_SWEEPING_STRIKES = 12328;
constexpr uint32 NPC_SG_FELGUARD = 17252;

struct Cut
{
    Player* bot = nullptr;
    uint32 spellId = 0;
    int32 remainMs = 0;
    std::vector<std::pair<size_t, float>> hits;
};

struct Pass
{
    uint32 now = 0;
    int32 left = 0;
    std::vector<TombLedger>& ledgers;
    std::vector<Creature*> units;
    std::vector<std::vector<std::pair<uint32, float>>> soon;
    std::vector<Cut> cuts;
};

uint32 HorizonMs(SgState const& st)
{
    if (st.phase != IccSindragosaPhaseId::Air || st.released)
        return 0;

    if (st.lastBlastMs)
        return st.lastBlastMs + RELEASE_LAND_MS;

    size_t const seen = st.airMarkers.size();
    uint32 horizon = 0;
    if (seen && st.lastMarkerMs)
        horizon = st.lastMarkerMs + static_cast<uint32>(BOMBS_PER_AIR_PHASE - std::min(seen, BOMBS_PER_AIR_PHASE)) *
                                        BOMB_GAP_MS +
                  BOMB_LANDS_MS + RELEASE_LAND_MS;

    if (seen >= BOMBS_PER_AIR_PHASE)
        return horizon;

    uint32 firstTomb = 0;
    for (TombInfo const& tomb : st.tombs)
        if (tomb.air && (!firstTomb || tomb.seenMs < firstTomb))
            firstTomb = tomb.seenMs;

    if (firstTomb)
        horizon = std::max(horizon,
                           firstTomb + static_cast<uint32>(BOMBS_PER_AIR_PHASE) * BOMB_GAP_MS + RELEASE_LAND_MS);

    return horizon;
}

float WeaponHit(Unit* unit, WeaponAttackType att, bool top)
{
    uint16 low = UNIT_FIELD_MINDAMAGE;
    uint16 high = UNIT_FIELD_MAXDAMAGE;
    if (att == OFF_ATTACK)
    {
        low = UNIT_FIELD_MINOFFHANDDAMAGE;
        high = UNIT_FIELD_MAXOFFHANDDAMAGE;
    }
    else if (att == RANGED_ATTACK)
    {
        low = UNIT_FIELD_MINRANGEDDAMAGE;
        high = UNIT_FIELD_MAXRANGEDDAMAGE;
    }

    float const most = unit->GetFloatValue(high);
    return top ? most : (unit->GetFloatValue(low) + most) / 2.0f;
}

WeaponAttackType AttackOf(SpellInfo const* info)
{
    return info->IsRangedWeaponSpell() ? RANGED_ATTACK : BASE_ATTACK;
}

float Scaled(Unit* caster, SpellInfo const* info, Unit* victim, float hit, bool top)
{
    if (hit <= 0.0f)
        return 0.0f;

    float const crit =
        static_cast<float>(Unit::SpellCriticalDamageBonus(caster, info, static_cast<uint32>(hit), victim));
    if (top)
        return std::max(crit, hit);

    float const chance =
        std::clamp(caster->SpellDoneCritChance(victim, info, info->GetSchoolMask(), AttackOf(info), false), 0.0f,
                   100.0f) /
        100.0f;
    return hit + chance * std::max(crit - hit, 0.0f);
}

float DirectHit(Unit* caster, SpellInfo const* info, Unit* victim, bool top)
{
    float school = 0.0f;
    float fixed = 0.0f;
    float pct = 1.0f;
    bool weapon = false;
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        SpellEffectInfo const& effect = info->Effects[i];
        switch (effect.Effect)
        {
            case SPELL_EFFECT_SCHOOL_DAMAGE:
            case SPELL_EFFECT_HEALTH_LEECH:
            {
                uint32 const base = static_cast<uint32>(std::max(effect.CalcValue(caster, nullptr, victim), 0));
                uint32 const done = caster->SpellDamageBonusDone(victim, info, base, SPELL_DIRECT_DAMAGE, i);
                school += static_cast<float>(victim->SpellDamageBonusTaken(caster, info, done, SPELL_DIRECT_DAMAGE));
                break;
            }
            case SPELL_EFFECT_WEAPON_DAMAGE:
            case SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL:
            case SPELL_EFFECT_NORMALIZED_WEAPON_DMG:
                weapon = true;
                fixed += static_cast<float>(effect.CalcValue(caster, nullptr, victim));
                break;
            case SPELL_EFFECT_WEAPON_PERCENT_DAMAGE:
                weapon = true;
                pct *= static_cast<float>(effect.CalcValue(caster, nullptr, victim)) / 100.0f;
                break;
            default:
                break;
        }
    }

    return school + (weapon ? std::max(WeaponHit(caster, AttackOf(info), top) + fixed, 0.0f) * pct : 0.0f);
}

bool HasPeriodic(SpellInfo const* info)
{
    for (SpellEffectInfo const& effect : info->Effects)
        if ((effect.Effect == SPELL_EFFECT_APPLY_AURA || effect.Effect == SPELL_EFFECT_PERSISTENT_AREA_AURA) &&
            effect.Amplitude > 0)
            return true;

    return false;
}

float Fallback(Unit* caster, SpellInfo const* info)
{
    float const swing = WeaponHit(caster, BASE_ATTACK, false) * 1.5f;
    float const power = caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.5f;
    float const spell = static_cast<float>(caster->SpellBaseDamageBonusDone(info->GetSchoolMask()));
    return std::max({swing, power, spell});
}

float TickHit(Unit* caster, SpellInfo const* info, uint8 index, Unit* victim, bool top)
{
    SpellEffectInfo const& effect = info->Effects[index];
    switch (effect.ApplyAuraName)
    {
        case SPELL_AURA_PERIODIC_DUMMY:
            if (effect.Effect != SPELL_EFFECT_PERSISTENT_AREA_AURA)
                return 0.0f;
            [[fallthrough]];
        case SPELL_AURA_PERIODIC_DAMAGE:
        case SPELL_AURA_PERIODIC_LEECH:
        {
            uint32 const base = static_cast<uint32>(std::max(effect.CalcValue(caster, nullptr, victim), 0));
            uint32 const done = caster->SpellDamageBonusDone(victim, info, base, DOT, index);
            float const taken = static_cast<float>(victim->SpellDamageBonusTaken(caster, info, done, DOT));
            return top ? Scaled(caster, info, victim, taken, true) : taken;
        }
        case SPELL_AURA_PERIODIC_DAMAGE_PERCENT:
            return static_cast<float>(victim->GetMaxHealth()) *
                   static_cast<float>(std::max(effect.CalcValue(caster, nullptr, victim), 0)) / 100.0f;
        case SPELL_AURA_PERIODIC_TRIGGER_SPELL:
        {
            SpellInfo const* trigger = sSpellMgr->GetSpellInfo(effect.TriggerSpell);
            return trigger ? Scaled(caster, trigger, victim, DirectHit(caster, trigger, victim, top), top) : 0.0f;
        }
        default:
            return 0.0f;
    }
}

float PeriodicLoad(Unit* caster, SpellInfo const* info, Unit* victim, int32 window, bool top)
{
    if (window <= 0)
        return 0.0f;

    int32 const duration = info->GetMaxDuration();
    float total = 0.0f;
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        SpellEffectInfo const& effect = info->Effects[i];
        if ((effect.Effect != SPELL_EFFECT_APPLY_AURA && effect.Effect != SPELL_EFFECT_PERSISTENT_AREA_AURA) ||
            effect.Amplitude <= 0)
            continue;

        int32 const amplitude = static_cast<int32>(effect.Amplitude);
        int32 const ticks = std::min(window / amplitude, duration > 0 ? duration / amplitude : 1);
        if (ticks > 0)
            total += static_cast<float>(ticks) * TickHit(caster, info, i, victim, top);
    }

    return total;
}

float Load(Unit* caster, SpellInfo const* info, Unit* victim, int32 land, int32 left, bool top)
{
    float hit = DirectHit(caster, info, victim, top);
    if (hit <= 0.0f && !HasPeriodic(info) && !info->IsPositive())
        hit = Fallback(caster, info);

    return Scaled(caster, info, victim, hit, top) + PeriodicLoad(caster, info, victim, left - land, top);
}

uint32 TravelMs(Unit* caster, SpellInfo const* info, Position const& at)
{
    return info->Speed > 0.0f
               ? static_cast<uint32>(std::max(caster->GetExactDist(at), MIN_TRAVEL) / info->Speed * 1000.0f)
               : 0;
}

float SpareOf(TombLedger const& ledger, float hp, int32 left)
{
    return hp - ledger.due - ledger.booked - ledger.drain * static_cast<float>(std::max(left, 0)) / 1000.0f -
           ledger.floorHp - ledger.marginHp;
}

float SpareNow(TombLedger const& ledger, Unit* unit, int32 left)
{
    return SpareOf(ledger, unit ? static_cast<float>(unit->GetHealth()) : ledger.hp, left);
}

bool SwingsMelee(Unit* unit, Unit* victim)
{
    return unit->IsWithinMeleeRange(victim) && (!unit->IsPlayer() || unit->HasUnitState(UNIT_STATE_MELEE_ATTACKING));
}

bool CleavesSwings(Unit* unit)
{
    return unit->GetEntry() == NPC_SG_FELGUARD || unit->HasAura(SPELL_SG_BLADE_FLURRY) ||
           unit->HasAura(SPELL_SG_SWEEPING_STRIKES);
}

TombLedger const* CleavePartner(std::vector<TombLedger> const& ledgers, Unit* unit, ObjectGuid const& victim)
{
    TombLedger const* best = nullptr;
    float bestGap = CLEAVE_REACH + SG_TOMB_REACH + unit->GetCombatReach();
    for (TombLedger const& ledger : ledgers)
    {
        float const gap = unit->GetExactDist2d(ledger.pos);
        if (ledger.guid != victim && gap <= bestGap)
        {
            best = &ledger;
            bestGap = gap;
        }
    }

    return best;
}

int IndexOf(Pass const& pass, Unit const* unit)
{
    if (!unit || unit->GetEntry() != NPC_SG_ICE_TOMB)
        return -1;

    for (size_t i = 0; i < pass.ledgers.size(); ++i)
        if (pass.ledgers[i].guid == unit->GetGUID())
            return static_cast<int>(i);

    return -1;
}

void Add(Pass& pass, size_t index, int32 landIn, float amount, int cut)
{
    if (amount <= 0.0f || landIn >= pass.left)
        return;

    TombLedger& ledger = pass.ledgers[index];
    (cut >= 0 ? ledger.booked : ledger.due) += amount;
    if (landIn <= SOON_MS)
        pass.soon[index].emplace_back(pass.now + static_cast<uint32>(std::max(landIn, 0)), amount);

    if (cut >= 0)
        pass.cuts[static_cast<size_t>(cut)].hits.emplace_back(index, amount);
}

void AddTicks(Pass& pass, size_t index, AuraEffect const* effect, float tick, int cut)
{
    int32 const amplitude = effect->GetAmplitude();
    if (amplitude <= 0 || tick <= 0.0f)
        return;

    int32 const duration = effect->GetBase()->GetDuration();
    int32 at = std::max(effect->GetPeriodicTimer(), 0);
    for (int32 n = 0; n < MAX_TICKS && at < pass.left && (duration < 0 || at <= duration); ++n, at += amplitude)
        Add(pass, index, at, tick, cut);
}

int CutOf(Pass& pass, Player* bot, Spell* spell)
{
    uint32 const spellId = spell->GetSpellInfo()->Id;
    for (size_t i = 0; i < pass.cuts.size(); ++i)
        if (pass.cuts[i].bot == bot && pass.cuts[i].spellId == spellId)
            return static_cast<int>(i);

    Cut cut;
    cut.bot = bot;
    cut.spellId = spellId;
    cut.remainMs = std::max(spell->GetCastTimeRemaining(), 0);
    pass.cuts.push_back(cut);
    return static_cast<int>(pass.cuts.size() - 1);
}

int ChannelCut(Pass& pass, Unit* caster, uint32 spellId)
{
    Player* bot = caster ? caster->ToPlayer() : nullptr;
    Spell* channel = bot && IsDutyBot(bot) ? bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL) : nullptr;
    return channel && channel->GetSpellInfo()->Id == spellId ? CutOf(pass, bot, channel) : -1;
}

void AddAround(Pass& pass, Position const& centre, float radius, ObjectGuid const& single, Unit* caster,
               SpellInfo const* trigger, AuraEffect const* effect, int cut)
{
    for (size_t j = 0; j < pass.ledgers.size(); ++j)
    {
        bool const reached = radius > 0.0f
                                 ? pass.ledgers[j].pos.GetExactDist2d(centre) <= radius + SG_TOMB_REACH
                                 : pass.ledgers[j].guid == single;
        if (reached)
            AddTicks(pass, j, effect,
                     Scaled(caster, trigger, pass.units[j], DirectHit(caster, trigger, pass.units[j], false), false),
                     cut);
    }
}

void TombAura(Pass& pass, size_t index, AuraEffect const* effect)
{
    Unit* caster = effect->GetCaster();
    if (!caster || !caster->GetCharmerOrOwnerPlayerOrPlayerItself())
        return;

    Creature* tomb = pass.units[index];
    SpellInfo const* info = effect->GetSpellInfo();
    uint8 const eff = static_cast<uint8>(effect->GetEffIndex());
    bool const dynamic = effect->GetBase()->GetType() == DYNOBJ_AURA_TYPE;
    AuraType const type = effect->GetAuraType();
    if (type == SPELL_AURA_PERIODIC_DUMMY && !dynamic)
        return;

    int const cut = ChannelCut(pass, caster, info->Id);
    if (type == SPELL_AURA_PERIODIC_TRIGGER_SPELL)
    {
        SpellInfo const* trigger = sSpellMgr->GetSpellInfo(info->Effects[eff].TriggerSpell);
        if (trigger)
            AddAround(pass, pass.ledgers[index].pos, SgAreaRadius(trigger, caster), tomb->GetGUID(), caster, trigger,
                      effect, cut);

        return;
    }

    float tick = 0.0f;
    if (type == SPELL_AURA_PERIODIC_DAMAGE_PERCENT)
        tick = static_cast<float>(tomb->GetMaxHealth()) * static_cast<float>(std::max(effect->GetAmount(), 0)) /
               100.0f;
    else
    {
        uint32 const stack = effect->GetBase()->GetStackAmount();
        uint32 amount = static_cast<uint32>(std::max(effect->GetAmount(), 0));
        if (dynamic)
            amount = caster->SpellDamageBonusDone(tomb, info, amount, DOT, eff, 0.0f, stack);

        amount = tomb->SpellDamageBonusTaken(caster, info, amount, DOT, stack);
        tick = static_cast<float>(amount) * (1.0f + std::clamp(effect->GetCritChance(), 0.0f, 100.0f) / 100.0f);
    }

    AddTicks(pass, index, effect, tick, cut);
}

// never m_targets.GetUnitTarget() on another unit's cast, it can still point at a despawned tomb
Unit* TargetOf(Unit* unit, Spell* spell)
{
    return ObjectAccessor::GetUnit(*unit, spell->m_targets.GetUnitTargetGUID());
}

void CastLoad(Pass& pass, Unit* unit, Spell* spell, int cut)
{
    SpellInfo const* info = spell->GetSpellInfo();
    Unit* target = TargetOf(unit, spell);
    bool const preparing = spell->getState() == SPELL_STATE_PREPARING;
    Position const aim = spell->m_targets.HasDst() ? spell->m_targets.GetDstPos()->GetPosition()
                         : target                  ? target->GetPosition()
                                                   : unit->GetPosition();
    int32 const land =
        preparing ? std::max(spell->GetCastTimeRemaining(), 0) + static_cast<int32>(TravelMs(unit, info, aim)) : 0;
    if (land >= pass.left)
        return;

    bool const area = info->IsTargetingArea() || info->IsAffectingArea();
    float radius = area ? SgAreaRadius(info, unit) : 0.0f;
    if (area && radius <= 0.0f)
        radius = AREA_RADIUS_FALLBACK;

    bool const atCaster =
        area && !(info->GetExplicitTargetMask() & (TARGET_FLAG_UNIT_MASK | TARGET_FLAG_DEST_LOCATION));
    Position const centre = atCaster ? unit->GetPosition() : aim;
    bool chains = false;
    for (SpellEffectInfo const& effect : info->Effects)
        chains = chains || effect.ChainTarget > 1;

    for (size_t j = 0; j < pass.ledgers.size(); ++j)
    {
        TombLedger const& ledger = pass.ledgers[j];
        bool const direct = target && ledger.guid == target->GetGUID();
        bool const splash = area && ledger.pos.GetExactDist2d(centre) <= radius + SG_TOMB_REACH;
        bool const chain = chains && target && !direct && target->GetExactDist2d(ledger.pos) <= CHAIN_REACH;
        if (!direct && !splash && !chain)
            continue;

        Creature* tomb = pass.units[j];
        float hit = DirectHit(unit, info, tomb, false);
        if (hit <= 0.0f && !HasPeriodic(info) && !info->IsPositive())
            hit = Fallback(unit, info);

        Add(pass, j, land, Scaled(unit, info, tomb, hit, false), cut);
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            SpellEffectInfo const& effect = info->Effects[i];
            if ((effect.Effect != SPELL_EFFECT_APPLY_AURA && effect.Effect != SPELL_EFFECT_PERSISTENT_AREA_AURA) ||
                effect.Amplitude <= 0)
                continue;

            float const tick = TickHit(unit, info, i, tomb, false);
            int32 const duration = info->GetMaxDuration();
            int32 const amplitude = static_cast<int32>(effect.Amplitude);
            for (int32 n = 1; n <= MAX_TICKS && (duration <= 0 ? n == 1 : n * amplitude <= duration); ++n)
                Add(pass, j, land + n * amplitude, tick, cut);
        }
    }
}

void Swing(Pass& pass, size_t index, Unit* unit, WeaponAttackType att)
{
    int32 const at = std::max(unit->getAttackTimer(att), 0);
    if (at >= pass.left)
        return;

    float const chance =
        std::clamp(unit->GetUnitCriticalChance(att, pass.units[index]), 0.0f, 100.0f) / 100.0f;
    float const hit = WeaponHit(unit, att, false) * (1.0f + chance);
    Add(pass, index, at, hit, -1);
    pass.ledgers[index].swings[unit->GetGUID()] += hit;
    if (att == RANGED_ATTACK || !CleavesSwings(unit))
        return;

    if (TombLedger const* partner = CleavePartner(pass.ledgers, unit, pass.ledgers[index].guid))
        Add(pass, static_cast<size_t>(partner - pass.ledgers.data()), at, hit, -1);
}

void Aim(Pass& pass, Unit const* target)
{
    int const index = IndexOf(pass, target);
    if (index >= 0)
        pass.ledgers[static_cast<size_t>(index)].aimed = true;
}

void UnitLoads(Pass& pass, Player* member, Unit* unit)
{
    bool const duty = unit == member && IsDutyBot(member);
    if (Spell* spell = unit->GetCurrentSpell(CURRENT_GENERIC_SPELL))
    {
        uint32 const state = spell->getState();
        if (state == SPELL_STATE_PREPARING || state == SPELL_STATE_DELAYED)
        {
            Aim(pass, TargetOf(unit, spell));
            CastLoad(pass, unit, spell, duty && state == SPELL_STATE_PREPARING ? CutOf(pass, member, spell) : -1);
        }
    }

    Spell* channel = unit->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (channel)
        Aim(pass, TargetOf(unit, channel));

    for (AuraEffect const* effect : unit->GetAuraEffectsByType(SPELL_AURA_PERIODIC_TRIGGER_SPELL))
    {
        if (effect->GetCasterGUID() != unit->GetGUID())
            continue;

        SpellInfo const* trigger =
            sSpellMgr->GetSpellInfo(effect->GetSpellInfo()->Effects[effect->GetEffIndex()].TriggerSpell);
        if (!trigger || !SgSpellDamages(trigger))
            continue;

        bool const channelled = channel && channel->GetSpellInfo()->Id == effect->GetId();
        Position centre = unit->GetPosition();
        ObjectGuid single;
        if (channelled && channel->m_targets.HasDst())
            centre = channel->m_targets.GetDstPos()->GetPosition();
        else if (Unit* aimed = channelled ? TargetOf(unit, channel) : nullptr)
        {
            centre = aimed->GetPosition();
            single = aimed->GetGUID();
        }

        AddAround(pass, centre, SgAreaRadius(trigger, unit), single, unit, trigger, effect,
                  channelled && duty ? CutOf(pass, member, channel) : -1);
    }

    Unit* victim = unit->GetVictim();
    int const index = IndexOf(pass, victim);
    if (index >= 0)
    {
        pass.ledgers[static_cast<size_t>(index)].aimed = true;
        if (SwingsMelee(unit, victim))
        {
            Swing(pass, static_cast<size_t>(index), unit, BASE_ATTACK);
            if (unit->haveOffhandWeapon())
                Swing(pass, static_cast<size_t>(index), unit, OFF_ATTACK);
        }
    }

    if (Spell* shot = unit->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL))
    {
        int const aimed = IndexOf(pass, TargetOf(unit, shot));
        if (aimed >= 0)
        {
            pass.ledgers[static_cast<size_t>(aimed)].aimed = true;
            Swing(pass, static_cast<size_t>(aimed), unit, RANGED_ATTACK);
        }
    }
}

void Collect(Pass& pass, std::vector<Player*> const& members)
{
    static AuraType const types[] = {SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_DAMAGE_PERCENT,
                                     SPELL_AURA_PERIODIC_LEECH, SPELL_AURA_PERIODIC_DUMMY,
                                     SPELL_AURA_PERIODIC_TRIGGER_SPELL};
    for (size_t i = 0; i < pass.ledgers.size(); ++i)
        for (AuraType type : types)
            for (AuraEffect const* effect : pass.units[i]->GetAuraEffectsByType(type))
                TombAura(pass, i, effect);

    for (Player* member : members)
    {
        if (!member->IsAlive())
            continue;

        UnitLoads(pass, member, member);
        for (Unit* controlled : member->m_Controlled)
            if (controlled && controlled->IsAlive() && controlled->IsInWorld())
                UnitLoads(pass, member, controlled);
    }
}

void UpdateDrains(SgState& st, Pass& pass)
{
    std::unordered_map<ObjectGuid, TombTrack> kept;
    for (size_t i = 0; i < pass.ledgers.size(); ++i)
    {
        TombLedger& ledger = pass.ledgers[i];
        TombTrack track;
        auto const known = st.tracks.find(ledger.guid);
        if (known != st.tracks.end())
            track = std::move(known->second);

        if (!track.ms)
            track.rate = ledger.maxHp * DRAIN_PRIOR_PCT_S / 100.0f;
        else if (!track.aimed && !ledger.aimed && pass.now > track.ms)
        {
            float explained = 0.0f;
            for (auto const& [ms, amount] : track.soon)
                if (ms <= pass.now)
                    explained += amount;

            float const dt = static_cast<float>(pass.now - track.ms);
            float const observed = std::max(track.hp - ledger.hp - explained, 0.0f) * 1000.0f / dt;
            track.rate += (1.0f - std::exp(-dt / DRAIN_TAU_MS)) * (observed - track.rate);
        }

        track.ms = pass.now;
        track.hp = ledger.hp;
        track.aimed = ledger.aimed;
        track.soon = std::move(pass.soon[i]);
        ledger.drain = std::max(track.rate, ledger.maxHp * DRAIN_MIN_PCT_S / 100.0f);
        kept.emplace(ledger.guid, std::move(track));
    }

    st.tracks = std::move(kept);
}

void CutOverdraft(Pass& pass, std::vector<bool>& cutHere)
{
    std::vector<float> over(pass.ledgers.size());
    bool any = false;
    for (size_t i = 0; i < pass.ledgers.size(); ++i)
    {
        over[i] = -SpareOf(pass.ledgers[i], pass.ledgers[i].hp, pass.left);
        any = any || over[i] > 0.0f;
    }

    if (!any)
        return;

    std::vector<Cut*> order;
    for (Cut& cut : pass.cuts)
        order.push_back(&cut);

    std::stable_sort(order.begin(), order.end(), [](Cut const* a, Cut const* b) { return a->remainMs > b->remainMs; });
    for (Cut* cut : order)
    {
        bool const hurts = std::any_of(cut->hits.begin(), cut->hits.end(),
                                       [&](std::pair<size_t, float> const& hit) { return over[hit.first] > 0.0f; });
        PlayerbotAI* ai = hurts ? GET_PLAYERBOT_AI(cut->bot) : nullptr;
        if (!ai)
            continue;

        ai->RequestSpellInterrupt();
        for (auto const& [index, amount] : cut->hits)
        {
            over[index] -= amount;
            pass.ledgers[index].booked = std::max(pass.ledgers[index].booked - amount, 0.0f);
            cutHere[index] = true;
        }
    }
}

int32 Permille(float hp, float maxHp)
{
    return maxHp > 0.0f ? static_cast<int32>(std::lround(hp * 1000.0f / maxHp)) : 0;
}

void NoteLedgers(SgState& st, Pass const& pass, std::vector<bool> const& cutHere)
{
    if (!RaidObs::Active())
        return;

    for (size_t i = 0; i < pass.ledgers.size(); ++i)
    {
        TombLedger const& ledger = pass.ledgers[i];
        float const spare = SpareOf(ledger, ledger.hp, pass.left);
        char const* state = spare < 0.0f                                      ? "danger"
                            : cutHere[i]                                      ? "cut"
                            : spare >= ledger.maxHp * OPEN_SPARE_PCT / 100.0f ? "open"
                                                                              : "closed";
        TombTrack& track = st.tracks[ledger.guid];
        if (track.noted == state && getMSTimeDiff(track.notedMs, pass.now) < NOTE_MS)
            continue;

        track.noted = state;
        track.notedMs = pass.now;
        std::string text = state;
        text += " hp=" + std::to_string(Permille(ledger.hp, ledger.maxHp));
        text += " due=" + std::to_string(Permille(ledger.due, ledger.maxHp));
        text += " book=" + std::to_string(Permille(ledger.booked, ledger.maxHp));
        text += " drain=" + std::to_string(Permille(ledger.drain, ledger.maxHp));
        text += " left=" + std::to_string(pass.left);
        text += " spare=" + std::to_string(Permille(spare, ledger.maxHp));
        RaidObs::NoteAssignment(ledger.guid, "sg.tombmodel", text);
    }
}
}

void UpdateTombModel(SgState& st, std::vector<Player*> const& members, uint32 now)
{
    st.horizonMs = HorizonMs(st);
    st.ledgers.clear();
    if (!st.horizonMs || members.empty())
    {
        st.tracks.clear();
        return;
    }

    Player* anchor = members.front();
    Map const* map = anchor->GetMap();
    bool const big = map && map->Is25ManRaid();
    Pass pass{now, static_cast<int32>(st.horizonMs - now), st.ledgers, {}, {}, {}};
    for (TombInfo const& tomb : st.tombs)
    {
        Creature* unit = tomb.air && IsSgTombHeld(st, tomb) ? ObjectAccessor::GetCreature(*anchor, tomb.guid) : nullptr;
        if (!unit || !unit->IsAlive())
            continue;

        TombLedger ledger;
        ledger.guid = tomb.guid;
        ledger.pos = tomb.pos;
        ledger.maxHp = static_cast<float>(unit->GetMaxHealth());
        ledger.hp = static_cast<float>(unit->GetHealth());
        ledger.floorHp = ledger.maxHp * HeldTombFloorPct(st, map, tomb) / 100.0f;
        ledger.marginHp = ledger.maxHp * (big ? MARGIN_PCT_25 : MARGIN_PCT_10) / 100.0f;
        st.ledgers.push_back(std::move(ledger));
        pass.units.push_back(unit);
    }

    pass.soon.resize(st.ledgers.size());
    if (pass.left > 0)
        Collect(pass, members);

    UpdateDrains(st, pass);
    std::vector<bool> cutHere(st.ledgers.size(), false);
    if (pass.left > 0)
        CutOverdraft(pass, cutHere);

    NoteLedgers(st, pass, cutHere);
}

int32 SgHorizonLeftMs(SgState const& st, uint32 now)
{
    return st.horizonMs ? static_cast<int32>(st.horizonMs - now) : -1;
}

TombLedger const* FindLedger(SgState const& st, ObjectGuid const& guid)
{
    for (TombLedger const& ledger : st.ledgers)
        if (ledger.guid == guid)
            return &ledger;

    return nullptr;
}

float SgTombSparePct(SgState const& st, TombInfo const& tomb)
{
    TombLedger const* ledger = FindLedger(st, tomb.guid);
    if (!ledger || ledger->maxHp <= 0.0f)
        return 100.0f;

    return SpareOf(*ledger, ledger->hp, SgHorizonLeftMs(st, getMSTime())) * 100.0f / ledger->maxHp;
}

bool SgTombOpen(SgState const& st, TombInfo const& tomb) { return SgTombSparePct(st, tomb) >= OPEN_SPARE_PCT; }

float SgAreaRadius(SpellInfo const* info, Unit* caster)
{
    float radius = 0.0f;
    if (!info)
        return radius;

    for (SpellEffectInfo const& effect : info->Effects)
    {
        if (effect.HasRadius())
            radius = std::max(radius, effect.CalcRadius(caster));

        if (effect.ApplyAuraName == SPELL_AURA_PERIODIC_TRIGGER_SPELL)
            if (SpellInfo const* trigger = sSpellMgr->GetSpellInfo(effect.TriggerSpell))
                for (SpellEffectInfo const& inner : trigger->Effects)
                    if (inner.HasRadius())
                        radius = std::max(radius, inner.CalcRadius(caster));
    }

    return radius;
}

uint32 SgLandMs(Unit* caster, SpellInfo const* info, Position const& at)
{
    return info->CalcCastTime(caster) + TravelMs(caster, info, at);
}

namespace
{
bool SwingStopsAt(SgState const& st, TombLedger const& ledger, Unit* attacker, Unit* victim, WeaponAttackType att,
                  int32 left)
{
    int32 const at = std::max(attacker->getAttackTimer(att), 0);
    if (at >= left)
        return false;

    auto const own = ledger.swings.find(attacker->GetGUID());
    float const back = own == ledger.swings.end() ? 0.0f : own->second;
    float const top = WeaponHit(attacker, att, true) * SWING_CRIT * (attacker->IsPlayer() ? 1.0f : PET_HITS);
    if (top > SpareNow(ledger, victim, left) + back)
        return true;

    if (att == RANGED_ATTACK || !CleavesSwings(attacker))
        return false;

    TombLedger const* partner = CleavePartner(st.ledgers, attacker, ledger.guid);
    return partner && top > SpareNow(*partner, ObjectAccessor::GetCreature(*attacker, partner->guid), left);
}
}

bool SgAirActionFits(PlayerbotAI* botAI, SgActionShape const& shape, Unit* target)
{
    SgState const* st = LiveStateOf(botAI);
    if (!st || st->ledgers.empty())
        return true;

    int32 const left = SgHorizonLeftMs(*st, getMSTime());
    if (left <= 0)
        return true;

    Player* bot = botAI->GetBot();
    if (shape.around)
    {
        for (TombLedger const& ledger : st->ledgers)
            if (bot->GetExactDist2d(ledger.pos) <= std::max(shape.radius, AROUND_REACH) + SG_TOMB_REACH)
                return false;

        return true;
    }

    if (!shape.info)
    {
        TombLedger const* ledger = target ? FindLedger(*st, target->GetGUID()) : nullptr;
        return !ledger || !bot->IsWithinMeleeRange(target) ||
               !SwingStopsAt(*st, *ledger, bot, target, BASE_ATTACK, left);
    }

    Position const aim = target ? target->GetPosition() : bot->GetPosition();
    Position const centre = shape.atCaster ? bot->GetPosition() : aim;
    int32 land = -1;
    for (TombLedger const& ledger : st->ledgers)
    {
        bool const direct = target && ledger.guid == target->GetGUID();
        bool const splash = shape.area && ledger.pos.GetExactDist2d(centre) <= shape.radius + SG_TOMB_REACH;
        bool const chain = shape.chain && target && !direct && target->GetExactDist2d(ledger.pos) <= CHAIN_REACH;
        if (!direct && !splash && !chain)
            continue;

        if (land < 0)
            land = static_cast<int32>(SgLandMs(bot, shape.info, aim));

        if (land >= left)
            return true;

        Creature* tomb = ObjectAccessor::GetCreature(*bot, ledger.guid);
        if (tomb && Load(bot, shape.info, tomb, land, left, true) > SpareNow(ledger, tomb, left))
            return false;
    }

    return true;
}

bool SgAirAoeFits(PlayerbotAI* botAI, SpellInfo const* info, Position const& at)
{
    SgState const* st = LiveStateOf(botAI);
    if (!st || st->ledgers.empty() || !info)
        return true;

    int32 const left = SgHorizonLeftMs(*st, getMSTime());
    Player* bot = botAI->GetBot();
    int32 const land = static_cast<int32>(SgLandMs(bot, info, at));
    if (left <= 0 || land >= left)
        return true;

    float radius = SgAreaRadius(info, bot);
    if (radius <= 0.0f)
        radius = AREA_RADIUS_FALLBACK;

    for (TombLedger const& ledger : st->ledgers)
    {
        if (ledger.pos.GetExactDist2d(at) > radius + SG_TOMB_REACH)
            continue;

        Creature* tomb = ObjectAccessor::GetCreature(*bot, ledger.guid);
        if (tomb && Load(bot, info, tomb, land, left, true) > SpareNow(ledger, tomb, left))
            return false;
    }

    return true;
}

bool SgSwingStops(PlayerbotAI* botAI, Unit* attacker, Unit* victim, bool ranged)
{
    if (!attacker || !victim || victim->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombLedger const* ledger = st ? FindLedger(*st, victim->GetGUID()) : nullptr;
    int32 const left = ledger ? SgHorizonLeftMs(*st, getMSTime()) : -1;
    if (left <= 0)
        return false;

    if (ranged)
        return SwingStopsAt(*st, *ledger, attacker, victim, RANGED_ATTACK, left);

    if (!SwingsMelee(attacker, victim))
        return false;

    return SwingStopsAt(*st, *ledger, attacker, victim, BASE_ATTACK, left) ||
           (attacker->haveOffhandWeapon() && SwingStopsAt(*st, *ledger, attacker, victim, OFF_ATTACK, left));
}
}
