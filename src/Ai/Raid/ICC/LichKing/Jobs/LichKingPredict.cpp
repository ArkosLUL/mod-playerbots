/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingPredict.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "LichKingControl.h"
#include "LichKingDefile.h"
#include "LichKingHealers.h"
#include "LichKingInfest.h"
#include "LichKingSaves.h"
#include "LichKingStands.h"
#include "LichKingTanks.h"
#include "LichKingVile.h"
#include "LichKingWalks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace IccLichKing
{
namespace
{
constexpr float HASTED_LAND_SHARE = 0.55f;
constexpr float POST_SPARE = 8.0f;
constexpr int32 STRIKE_SOON_MS = 500;

std::vector<Player*> PredictedTanks(LkState const& st, std::vector<Player*> const& members)
{
    std::vector<Player*> tanks;
    for (Player* member : members)
        if (IsLkTankPlayer(member) && !member->GetVehicle() && !InFrostmourne(member))
            tanks.push_back(member);

    auto const rank = [&st](Player* tank)
    { return std::make_tuple(tank->GetGUID() != st.holder, tank->GetGUID() != st.freeTank, tank->GetGUID()); };
    std::sort(tanks.begin(), tanks.end(), [&rank](Player* a, Player* b) { return rank(a) < rank(b); });
    return tanks;
}

std::vector<PredictiveHealing::Attacker> Attackers(LkState const& st, Player* bot, Creature* boss)
{
    std::vector<PredictiveHealing::Attacker> attackers;
    attackers.push_back({boss, boss->HasAura(SPELL_LK_SOUL_REAPER_HASTE) ? HASTED_LAND_SHARE : 0.0f});
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged)
            attackers.push_back({CreatureOf(bot, add.guid)});

    for (SpiritInfo const& spirit : st.spirits)
        if (spirit.inCombat && !spirit.passive)
            attackers.push_back({CreatureOf(bot, spirit.guid)});

    return attackers;
}

void AddReaperTick(PredictiveHealing::Fight& fight, Player* tank, Creature* boss)
{
    Aura const* reaper = ReaperOn(tank, boss);
    if (!reaper || reaper->GetDuration() < 0)
        return;

    uint32 const inMs = static_cast<uint32>(reaper->GetDuration());
    float size = 0.0f;
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        if (AuraEffect const* tick = reaper->GetEffect(i); tick && tick->GetAuraType() == SPELL_AURA_PERIODIC_DAMAGE)
            size = tick->GetAmount() * tank->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN,
                                                                             SPELL_SCHOOL_MASK_SHADOW);

    if (size > 0.0f)
        fight.casts.push_back(
            {tank->GetGUID(), {boss->GetGUID(), inMs, static_cast<uint32>(size), SPELL_SCHOOL_MASK_SHADOW}});
}

void AddReaperStrike(PredictiveHealing::Fight& fight, LkState const& st, Creature* boss, uint32 now)
{
    int32 dueInMs = 0;
    auto const struck = std::find(fight.tanks.begin(), fight.tanks.end(), boss->GetVictim());
    SpellInfo const* info =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_REAPER, boss));
    if (struck == fight.tanks.end() || !info || !LkReaperDueIn(st, now, dueInMs) ||
        dueInMs < -REAPER_STRIKE_LATE_MS)
        return;

    Player* tank = *struck;
    if ((st.holder && !PlayerOf(tank, st.holder)) ||
        std::any_of(fight.tanks.begin(), fight.tanks.end(), [boss](Player* other) { return HasReaper(other, boss); }))
        return;

    SpellSchoolMask const schools = info->GetSchoolMask();
    for (SpellEffectInfo const& effect : info->Effects)
    {
        if (effect.Effect != SPELL_EFFECT_WEAPON_PERCENT_DAMAGE)
            continue;

        uint32 size = static_cast<uint32>(boss->GetFloatValue(UNIT_FIELD_MAXDAMAGE) * effect.CalcValue(boss) / 100.0f);
        if (Unit::IsDamageReducedByArmor(schools, info))
            size = Unit::CalcArmorReducedDamage(boss, tank, size, info);

        size = static_cast<uint32>(
            size * tank->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, schools));
        fight.casts.push_back(
            {tank->GetGUID(),
             {boss->GetGUID(), static_cast<uint32>(std::max(dueInMs, STRIKE_SOON_MS)), size, schools}});
        return;
    }
}

void AddShockwaves(PredictiveHealing::Fight& fight, LkState const& st, Player* bot)
{
    for (AddInfo const& add : st.adds)
    {
        Creature* unit = add.entry == NPC_LK_SHAMBLING_HORROR ? CreatureOf(bot, add.guid) : nullptr;
        Unit* victim = unit && Shockwaving(unit) ? unit->GetVictim() : nullptr;
        Spell* cast = victim ? LkStunnableCast(unit) : nullptr;
        if (!cast)
            continue;

        uint32 const inMs = static_cast<uint32>(std::max(cast->GetCastTimeRemaining(), 0));
        for (Player* tank : fight.tanks)
            if (tank == victim ||
                InShockwave(unit->GetPosition(), victim->GetPosition(), tank->GetPosition()))
                PredictiveHealing::AddCast(fight, unit, tank, cast->GetSpellInfo(), inMs);
    }
}

void AddBursts(PredictiveHealing::Fight& fight, LkState const& st, Player* bot)
{
    for (Player* tank : fight.tanks)
        for (VileContact const& contact : VilesComing(st, tank))
            if (Creature* unit = CreatureOf(bot, contact.spirit))
                if (SpellInfo const* burst =
                        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SPIRIT_BURST, unit)))
                    PredictiveHealing::AddCast(fight, unit, tank, burst, contact.inMs);
}

void BreakInDefile(LkState const& st, Player* bot)
{
    LateState const* late = st.phase == IccLichKingPhaseId::Three ? LateStateIn(bot->GetInstanceId()) : nullptr;
    if (!late)
        return;

    for (auto const& ahead : st.prediction.aheadCasts)
    {
        Player* healer = PlayerOf(bot, ahead.first);
        PlayerbotAI* healerAI = healer ? GET_PLAYERBOT_AI(healer) : nullptr;
        if (healerAI && PuddleTrips(*late, healer->GetPosition()))
            healerAI->RequestSpellInterrupt();
    }
}

bool RunsOnly(Player* healer)
{
    Position spot;
    PlayerbotAI* healerAI = GET_PLAYERBOT_AI(healer);
    return GetLkTrapWalk(healerAI, spot) || GetLkDefileWalk(healerAI, spot);
}

bool IsDying(Player* member)
{
    uint32 const under = IsLkInfested(member) ? sPlayerbotAIConfig.LowHealth : sPlayerbotAIConfig.CriticalHealth;
    return member->GetHealthPct() < under && !IsTakenAway(member) && !IsLkTankPlayer(member);
}
}

bool PredictsHits(IccLichKingPhaseId phase) { return BooksSaves(phase); }

bool PredictsSaves(IccLichKingPhaseId phase)
{
    return phase == IccLichKingPhaseId::One || phase == IccLichKingPhaseId::Two;
}

bool BooksSaves(IccLichKingPhaseId phase)
{
    return PredictsSaves(phase) || phase == IccLichKingPhaseId::Three;
}

bool HealsWithInstantsOnly(LkState const& st, Player* healer)
{
    return HasPlague(healer) ||
           (st.phase == IccLichKingPhaseId::Three && IsLkLateWalkDue(GET_PLAYERBOT_AI(healer)));
}

bool StandsToHeal(LkState const& st, Player* healer, bool stood)
{
    if (!PredictiveHealing::IsOn(healer->GetInstanceId()))
        return false;

    if (!PredictsHits(st.phase) || !st.healsAhead.count(healer->GetGUID()))
        return false;

    if (st.prediction.aheadCasts.count(healer->GetGUID()))
        return true;

    float const reach = sPlayerbotAIConfig.HealDistance - (stood ? 0.0f : POST_SPARE);
    return std::any_of(st.prediction.forecast.begin(), st.prediction.forecast.end(),
                       [&](PredictiveHealing::TankForecast const& forecast)
                       {
                           Player* tank = forecast.hits.empty() ? nullptr : PlayerOf(healer, forecast.tank);
                           return tank && InHealReach(healer, tank) && healer->GetExactDist2d(tank) <= reach;
                       });
}

void UpdatePrediction(LkState& st, Player* bot, Creature* boss, uint32 now)
{
    if (!PredictiveHealing::BeginRun(st.prediction, now))
        return;

    if (!PredictsHits(st.phase) || !boss->IsInCombat())
    {
        PredictiveHealing::Stop(st.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    fight.members = LkMembersOnMap(bot);
    fight.tanks = PredictedTanks(st, fight.members);
    fight.attackers = Attackers(st, bot, boss);
    for (Player* tank : fight.tanks)
        AddReaperTick(fight, tank, boss);

    AddReaperStrike(fight, st, boss, now);
    AddShockwaves(fight, st, bot);
    AddBursts(fight, st, bot);
    for (Player* healer : LkHealerOrder(fight.members))
        fight.healers.push_back(
            {healer, st.healsAhead.count(healer->GetGUID()) && !IsLkLateWalkDue(GET_PLAYERBOT_AI(healer))});

    fight.busy = [&st](Player* healer)
    {
        return UnableToAct(healer) || st.cover.count(healer->GetGUID()) ||
               st.drainHealers.count(healer->GetGUID()) || RunsOnly(healer);
    };
    fight.instantsOnly = [&st](Player* healer) { return HealsWithInstantsOnly(st, healer); };
    fight.beaconFeed = [&st](Player* healer) { return LkBeaconFeed(st, healer); };
    fight.dying = &IsDying;
    fight.tankHealDue = [](Player* healer) { return IsLkTankHealDue(GET_PLAYERBOT_AI(healer)); };
    if (PredictsSaves(st.phase))
        fight.afterSpikes = [&] { AssignSaves(st, bot, fight.members, boss, now); };

    BreakInDefile(st, bot);
    PredictiveHealing::Run(st.prediction, bot, fight, now);
}

Player* GetLkHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !PredictsHits(st->phase) || UnableToAct(bot) || bot->isMoving())
        return nullptr;

    if (st->phase == IccLichKingPhaseId::Three && IsLkLateWalkDue(botAI))
        return nullptr;

    PredictiveHealing::HealAhead const* due = PredictiveHealing::DueAhead(st->prediction, bot, hold);
    uint32 shield = 0;
    if (!due || GetLkBeaconTarget(botAI) || GetLkInfestShieldTarget(botAI, shield))
        return nullptr;

    plan = *due;
    return PlayerOf(bot, plan.target);
}

Player* GetLkSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !PredictsHits(st->phase) || UnableToAct(bot))
        return nullptr;

    PredictiveHealing::SpikeAnswer const* due = PredictiveHealing::DueSpike(st->prediction, bot);
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = PlayerOf(bot, answer.tank);
    return tank && InHealReach(bot, tank) ? tank : nullptr;
}
}
