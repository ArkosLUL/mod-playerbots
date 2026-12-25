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
#include "LichKingHealers.h"
#include "LichKingInfest.h"
#include "LichKingSaves.h"
#include "LichKingStands.h"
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

bool HealsTanks(LkState const& st, Player* healer)
{
    auto const role = st.healer.find(healer->GetGUID());
    return role != st.healer.end() && static_cast<LkHealerRole>(role->second) == LkHealerRole::Tanks;
}

std::vector<PredictiveHealing::Attacker> Attackers(LkState const& st, Player* bot, Creature* boss)
{
    bool const two = st.phase == IccLichKingPhaseId::Two;
    std::vector<PredictiveHealing::Attacker> attackers;
    attackers.push_back({boss, two && boss->HasAura(SPELL_LK_SOUL_REAPER_HASTE) ? HASTED_LAND_SHARE : 0.0f});
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged)
            attackers.push_back({CreatureOf(bot, add.guid)});

    for (SpiritInfo const& spirit : st.spirits)
        if (two && spirit.inCombat && !spirit.passive)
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

    if (size <= 0.0f)
        return;

    uint32 const hit = static_cast<uint32>(size);
    uint32 const absorbed = ShellLasts(tank, inMs) ? ShellAbsorb(hit, tank->GetMaxHealth()) : 0;
    fight.casts.push_back({tank->GetGUID(), {boss->GetGUID(), inMs, hit - absorbed, false}});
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
                fight.casts.push_back(
                    {tank->GetGUID(),
                     {unit->GetGUID(), inMs, PredictiveHealing::CastHitSize(unit, tank, cast->GetSpellInfo())}});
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
    return member->GetHealthPct() < under && !member->GetVehicle() && !IsLkTankPlayer(member);
}
}

bool PredictsHits(IccLichKingPhaseId phase)
{
    return phase == IccLichKingPhaseId::One || phase == IccLichKingPhaseId::Two;
}

bool StandsToHeal(LkState const& st, Player* healer, bool stood)
{
    if (!PredictsHits(st.phase) || !HealsTanks(st, healer))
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

    AddShockwaves(fight, st, bot);
    for (Player* healer : LkHealerOrder(fight.members))
        fight.healers.push_back({healer, HealsTanks(st, healer) && !IsLkLateWalkDue(GET_PLAYERBOT_AI(healer))});

    fight.busy = [&st](Player* healer)
    { return UnableToAct(healer) || st.cover.count(healer->GetGUID()) || RunsOnly(healer); };
    fight.instantsOnly = [](Player* healer) { return HasPlague(healer); };
    fight.beaconFeed = [&st](Player* healer) { return LkBeaconFeed(st, healer); };
    fight.dying = &IsDying;
    fight.tankHealDue = [](Player* healer) { return IsLkTankHealDue(GET_PLAYERBOT_AI(healer)); };
    fight.afterSpikes = [&] { AssignSaves(st, bot, fight.members, boss, now); };
    PredictiveHealing::Run(st.prediction, bot, fight, now);
}

Player* GetLkHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !PredictsHits(st->phase) || UnableToAct(bot) || bot->isMoving())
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
