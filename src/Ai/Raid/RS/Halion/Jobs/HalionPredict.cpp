/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPredict.h"

#include <algorithm>
#include <iterator>
#include <tuple>
#include <vector>

#include "AiFactory.h"
#include "Creature.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RSData.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace RsHalion
{
namespace
{
constexpr float LATER_SWING_SHARE = 0.5f;
constexpr uint32 CLEAVE_EVERY_MS = 8000;
constexpr uint32 CLEAVE_AFTER_WAKE_MS = 10000;
constexpr int32 CLEAVE_AHEAD_MS = 600;
constexpr float ROLL_SPREAD = 0.23f;

uint32 AheadRank(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_SHAMAN:
            return 1;
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(healer) == PRIEST_TAB_DISCIPLINE ? 3 : 2;
        default:
            return 3;
    }
}

HalionStep StepOf(HalionState const& state, Player* player)
{
    auto const mine = state.mine.find(player->GetGUID());
    return mine != state.mine.end() ? mine->second.step : HalionStep::None;
}

bool HealsWithInstantsOnly(HalionState const& state, Player* healer)
{
    HalionStep const step = StepOf(state, healer);
    return step == HalionStep::Stand || step == HalionStep::Halt || step == HalionStep::Cross;
}

bool WalksForItsLife(HalionState const& state, Player* healer)
{
    return StepOf(state, healer) != HalionStep::None && !HealsWithInstantsOnly(state, healer);
}

std::vector<PredictiveHealing::Healer> HealersIn(HalionState const& state, std::vector<Player*> const& members)
{
    std::vector<Player*> bots;
    std::copy_if(members.begin(), members.end(), std::back_inserter(bots),
                 [](Player* member) { return IsDutyBot(member) && IsHealer(member); });
    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              { return std::make_tuple(AheadRank(a), a->GetGUID()) < std::make_tuple(AheadRank(b), b->GetGUID()); });

    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
        healers.push_back({healer, AheadRank(healer) < 3 && StepOf(state, healer) == HalionStep::None &&
                                       !HealsHimself(state, healer)});

    return healers;
}

uint32 CleaveInMs(HalionDragon const& dragon, HalionRealm realm, uint32 now)
{
    uint32 const first = realm == HalionRealm::Twilight ? dragon.firstVictimMs + CLEAVE_EVERY_MS
                                                        : dragon.activeMs + CLEAVE_AFTER_WAKE_MS;
    uint32 const due = dragon.cleaveMs ? dragon.cleaveMs + CLEAVE_EVERY_MS : first;
    return static_cast<uint32>(std::max(static_cast<int32>(due - now), CLEAVE_AHEAD_MS));
}

void AddDragon(PredictiveHealing::Fight& fight, HalionDragon const& dragon, HalionRealm realm, Creature* unit,
               Player* holder, uint32 now)
{
    fight.attackers.push_back({unit, LATER_SWING_SHARE});
    uint32 cleaveIn = CleaveInMs(dragon, realm, now);
    if (Spell* breath = BreathCast(unit))
    {
        uint32 const inMs = static_cast<uint32>(std::max(breath->GetCastTimeRemaining(), 0));
        PredictiveHealing::AddCast(fight, unit, holder, breath->GetSpellInfo(), inMs);
        cleaveIn = std::max(cleaveIn, inMs + static_cast<uint32>(CLEAVE_AHEAD_MS));
    }

    if (SpellInfo const* cleave = sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_HALION_CLEAVE, unit)))
        PredictiveHealing::AddCast(fight, unit, holder, cleave, cleaveIn);
}

void AddInfernos(PredictiveHealing::Fight& fight, HalionState const& state, Player* bot)
{
    for (auto const& [guid, sighting] : state.sightings)
        if (sighting.entry == NPC_LIVING_INFERNO)
            if (Creature* inferno = UnitOf(bot, guid))
                fight.attackers.push_back({inferno, LATER_SWING_SHARE});
}

Player* LowestHurt(std::vector<Player*> const& members, Player* healer, Player* holder)
{
    Player* lowest = nullptr;
    float below = static_cast<float>(sPlayerbotAIConfig.AlmostFullHealth);
    for (Player* member : members)
        if (member != holder && member->GetHealthPct() < below && PredictiveHealing::InHealReach(healer, member))
        {
            lowest = member;
            below = member->GetHealthPct();
        }

    return lowest;
}

bool IsDying(Player* member)
{
    return !IsTankPlayer(member) && member->GetHealthPct() < static_cast<float>(sPlayerbotAIConfig.CriticalHealth);
}

PredictiveHealing::Prediction const& PredictionIn(HalionState const& state, HalionRealm realm)
{
    return realm == HalionRealm::Twilight ? state.hitsInside : state.hitsOutside;
}

void PredictIn(HalionState& state, Player* bot, HalionRealm realm, uint32 now)
{
    PredictiveHealing::Prediction& prediction = realm == HalionRealm::Twilight ? state.hitsInside : state.hitsOutside;
    if (!PredictiveHealing::BeginRun(prediction, now))
        return;

    if (state.stage == HalionStage::Physical || !IsHeroicRaid(bot))
    {
        PredictiveHealing::Stop(prediction);
        return;
    }

    HalionDragon const& dragon = DragonIn(state, realm);
    Player* const holder = dragon.active ? PlayerOf(bot, dragon.victim) : nullptr;
    PredictiveHealing::Fight fight;
    fight.members = LivingIn(MembersOf(bot), realm);
    for (Player* member : fight.members)
        if (member == holder || IsTankPlayer(member))
            fight.tanks.push_back(member);

    std::stable_partition(fight.tanks.begin(), fight.tanks.end(), [holder](Player* tank) { return tank == holder; });
    Player* const held = !fight.tanks.empty() && fight.tanks.front() == holder ? holder : nullptr;
    Creature* unit = held ? UnitOf(bot, dragon.guid) : nullptr;
    if (unit)
        AddDragon(fight, dragon, realm, unit, held, now);

    if (realm == HalionRealm::Physical)
        AddInfernos(fight, state, bot);

    fight.healers = HealersIn(state, fight.members);
    fight.busy = [&state](Player* healer) { return WalksForItsLife(state, healer) || HealsHimself(state, healer); };
    fight.instantsOnly = [&state](Player* healer) { return HealsWithInstantsOnly(state, healer); };
    fight.beaconFeed = [&fight, held](Player* healer) { return LowestHurt(fight.members, healer, held); };
    fight.dying = &IsDying;
    PredictiveHealing::Run(prediction, bot, fight, now);
}
}

void PredictHits(HalionState& state, Player* bot, uint32 now)
{
    PredictIn(state, bot, HalionRealm::Physical, now);
    PredictIn(state, bot, HalionRealm::Twilight, now);
}

bool IsHalionDeathDue(HalionState const& state, Player* tank)
{
    for (PredictiveHealing::TankForecast const& forecast : PredictionIn(state, RealmOf(tank)).forecast)
    {
        if (forecast.tank != tank->GetGUID() || !forecast.shortBy)
            continue;

        uint32 atMost = 0;
        for (PredictiveHealing::TankHit const& hit : forecast.hits)
            atMost += !hit.later && hit.inMs <= forecast.killMs ? hit.size : 0;

        return static_cast<float>(forecast.shortBy) > ROLL_SPREAD * static_cast<float>(atMost);
    }

    return false;
}

Player* GetHalionHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || bot->isMoving() || StepOf(*state, bot) != HalionStep::None)
        return nullptr;

    PredictiveHealing::HealAhead const* due =
        PredictiveHealing::DueAhead(PredictionIn(*state, RealmOf(bot)), bot, hold);
    if (!due)
        return nullptr;

    plan = *due;
    Player* target = PlayerOf(bot, plan.target);
    return target && target->InSamePhase(bot) ? target : nullptr;
}

Player* GetHalionSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    PredictiveHealing::SpikeAnswer const* due =
        state ? PredictiveHealing::DueSpike(PredictionIn(*state, RealmOf(bot)), bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = PlayerOf(bot, answer.tank);
    return tank && tank->InSamePhase(bot) && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}

bool CastHalionSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer, Player* tank)
{
    HalionState const* state = LiveState(botAI);
    return state && PredictiveHealing::CastSpike(botAI, answer, tank, HealsWithInstantsOnly(*state, botAI->GetBot()));
}
}
