/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimPredict.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "ThorimHealing.h"
#include "ThorimLateHolds.h"
#include "ThorimLightning.h"
#include "ThorimState.h"
#include "Timer.h"
#include "Trigger.h"

namespace UldThorim
{
namespace
{
constexpr float LATER_SWING_SHARE = 0.4f;
constexpr size_t HEALERS_FOR_ONE_AHEAD = 2;
constexpr size_t HEALERS_FOR_TWO_AHEAD = 4;
constexpr uint8 RANK_SHAMAN = 1;
constexpr char const* BEACON = "beacon of light";
constexpr char const* BEACON_TRIGGER = "beacon of light on tank";

uint8 AheadRank(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_SHAMAN:
            return RANK_SHAMAN;
        case CLASS_DRUID:
            return 2;
        default:
            return 3;
    }
}

std::vector<PredictiveHealing::Healer> PredictedHealers(std::vector<Player*> const& members)
{
    std::vector<Player*> bots;
    size_t count = 0;
    for (Player* member : members)
    {
        if (!PlayerbotAI::IsHeal(member) || PlayerbotAI::IsTank(member))
            continue;

        ++count;
        if (IsBotPlayer(member) && GET_PLAYERBOT_AI(member))
            bots.push_back(member);
    }

    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              { return std::make_tuple(AheadRank(a), a->GetGUID()) < std::make_tuple(AheadRank(b), b->GetGUID()); });

    size_t const places = count >= HEALERS_FOR_TWO_AHEAD ? 2 : count >= HEALERS_FOR_ONE_AHEAD ? 1 : 0;
    std::vector<PredictiveHealing::Healer> healers;
    for (size_t i = 0; i < bots.size(); ++i)
    {
        bool const named = i < places && (!i || AheadRank(bots[i]) <= RANK_SHAMAN);
        healers.push_back({bots[i], named && !ThorimHealHeldForChain(GET_PLAYERBOT_AI(bots[i]), bots[i])});
    }

    return healers;
}

void AddLightningCharge(PredictiveHealing::Fight& fight, PlayerbotAI* botAI, Creature* boss)
{
    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    AuraEffect const* lit = orb ? orb->GetAuraEffect(SPELL_THORIM_LIGHTNING_ORB_VISUAL, EFFECT_0) : nullptr;
    SpellInfo const* charge = lit ? sSpellMgr->GetSpellInfo(SPELL_THORIM_LIGHTNING_CHARGE) : nullptr;
    if (!charge)
        return;

    uint32 const inMs = static_cast<uint32>(std::max(lit->GetPeriodicTimer(), 0));
    float const coneBearing = BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY());
    for (Player* tank : fight.tanks)
        if (InLightningChargeConeRanged(BearingFromBoss(boss, tank->GetPositionX(), tank->GetPositionY()),
                                        coneBearing))
            fight.casts.push_back(
                {tank->GetGUID(), {boss->GetGUID(), inMs, PredictiveHealing::CastHitSize(boss, tank, charge)}});
}

Player* LowestHurt(std::vector<Player*> const& members, Player* healer, Unit* holder)
{
    Player* lowest = nullptr;
    float below = sPlayerbotAIConfig.AlmostFullHealth;
    for (Player* member : members)
    {
        float const health = member->GetHealthPct();
        if (member == holder || health >= below || !PredictiveHealing::InHealReach(healer, member))
            continue;

        lowest = member;
        below = health;
    }

    return lowest;
}

bool BeaconFirst(PlayerbotAI* botAI, Player* bot)
{
    if (bot->getClass() != CLASS_PALADIN)
        return false;

    AiObjectContext* context = botAI->GetAiObjectContext();
    Trigger* beacon = context->GetTrigger(BEACON_TRIGGER);
    return beacon && beacon->IsActive() &&
           !ThorimOverdrawsExternal(botAI, context->GetValue<uint32>("spell id", BEACON)->Get());
}
}

void ThorimTickPrediction(ThorimEncounterState& state, PlayerbotAI* botAI)
{
    uint32 const now = getMSTime();
    if (!PredictiveHealing::BeginRun(state.prediction, now))
        return;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    Unit* unit = group && ThorimPhase2Active(botAI) ? GetThorim(botAI) : nullptr;
    Creature* boss = unit && unit->IsAlive() && unit->IsInCombat() ? unit->ToCreature() : nullptr;
    if (!boss)
    {
        PredictiveHealing::Stop(state.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!MemberCounts(member, bot->GetInstanceId()))
            continue;

        fight.members.push_back(member);
        if (PlayerbotAI::IsTank(member) && !member->GetVehicle())
            fight.tanks.push_back(member);
    }

    Unit* holder = boss->GetVictim();
    std::stable_partition(fight.tanks.begin(), fight.tanks.end(), [holder](Player* tank) { return tank == holder; });
    fight.attackers.push_back({boss, LATER_SWING_SHARE});
    AddLightningCharge(fight, botAI, boss);
    fight.healers = PredictedHealers(fight.members);
    fight.instantsOnly = [](Player* healer) { return ThorimHealHeldForChain(GET_PLAYERBOT_AI(healer), healer); };
    fight.spellHeld = [](Player* healer, uint32 spellId)
    { return ThorimOverdrawsExternal(GET_PLAYERBOT_AI(healer), spellId); };
    fight.beaconFeed = [&fight, holder](Player* healer) { return LowestHurt(fight.members, healer, holder); };
    fight.dying = [](Player* member)
    { return member->GetHealthPct() < sPlayerbotAIConfig.CriticalHealth && !PlayerbotAI::IsTank(member); };
    PredictiveHealing::Run(state.prediction, bot, fight, now);
}

Player* ThorimHealAheadTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::HealAhead& plan, bool& hold)
{
    ThorimEncounterState const* state = bot && bot->IsAlive() && !bot->isMoving() ? ThorimStateOf(bot) : nullptr;
    PredictiveHealing::HealAhead const* due =
        state ? PredictiveHealing::DueAhead(state->prediction, bot, hold) : nullptr;
    if (!due || !ThorimPhase2Active(botAI) || ThorimHealHeldForChain(botAI, bot) || BeaconFirst(botAI, bot))
        return nullptr;

    plan = *due;
    Player* target = ObjectAccessor::GetPlayer(*bot, plan.target);
    return target && target->IsAlive() ? target : nullptr;
}

Player* ThorimSpikeHealTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::SpikeAnswer& answer)
{
    ThorimEncounterState const* state = bot && bot->IsAlive() ? ThorimStateOf(bot) : nullptr;
    PredictiveHealing::SpikeAnswer const* due = state ? PredictiveHealing::DueSpike(state->prediction, bot) : nullptr;
    if (!due || !ThorimPhase2Active(botAI))
        return nullptr;

    answer = *due;
    Player* tank = ObjectAccessor::GetPlayer(*bot, answer.tank);
    return tank && tank->IsAlive() && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
