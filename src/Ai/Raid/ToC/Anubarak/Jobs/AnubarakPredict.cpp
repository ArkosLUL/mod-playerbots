/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakPredict.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "AiObjectContext.h"
#include "AnubarakCommon.h"
#include "AnubarakHealing.h"
#include "AnubarakState.h"
#include "Creature.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Playerbots.h"
#include "Timer.h"
#include "Trigger.h"

namespace ToCAnubarak
{
namespace
{
constexpr float AHEAD_FLOOR_PCT = 20.0f;
constexpr size_t HEALERS_FOR_ONE_AHEAD = 2;
constexpr size_t HEALERS_FOR_ALL_AHEAD = 4;
constexpr size_t MOST_AHEAD = 3;
constexpr uint8 RANK_PRIEST = 3;
constexpr char const* BEACON_TRIGGER = "beacon of light on tank";

uint8 AheadRank(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_SHAMAN:
            return 1;
        case CLASS_DRUID:
            return 2;
        default:
            return RANK_PRIEST;
    }
}

std::vector<PredictiveHealing::Healer> PredictedHealers(std::vector<Player*> const& members)
{
    std::vector<Player*> bots;
    size_t count = 0;
    for (Player* member : members)
    {
        if (!PlayerbotAI::IsHeal(member) || IsAnubarakTankPlayer(member))
            continue;

        ++count;
        if (GET_PLAYERBOT_AI(member))
            bots.push_back(member);
    }

    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              { return std::make_tuple(AheadRank(a), a->GetGUID()) < std::make_tuple(AheadRank(b), b->GetGUID()); });

    size_t const places = count >= HEALERS_FOR_ALL_AHEAD ? MOST_AHEAD : count >= HEALERS_FOR_ONE_AHEAD ? 1 : 0;
    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
    {
        bool const named = healers.size() < places && (healers.empty() || AheadRank(healer) < RANK_PRIEST);
        healers.push_back({healer, named});
    }

    return healers;
}

bool GoesUnder(Creature* burrower)
{
    return burrower->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
           burrower->FindCurrentSpellBySpellId(SPELL_BURROWER_SUBMERGE);
}

bool OwnHealFirst(AnubarakState const& state, Player* healer)
{
    return state.coldOf.count(healer->GetGUID()) || SwarmFloorHeal(GET_PLAYERBOT_AI(healer));
}

bool BeaconFirst(PlayerbotAI* botAI)
{
    if (botAI->GetBot()->getClass() != CLASS_PALADIN)
        return false;

    Trigger* beacon = botAI->GetAiObjectContext()->GetTrigger(BEACON_TRIGGER);
    return beacon && beacon->IsActive();
}

AnubarakState const* SwarmStateOf(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    AnubarakState const* state = bot->IsAlive() && PlayerbotAI::IsHeal(bot) ? StateOf(botAI) : nullptr;
    return state && state->phaseValue == AnubarakPhase::Swarm && !OwnHealFirst(*state, bot) ? state : nullptr;
}

Player* LivingTank(Player* bot, ObjectGuid const& guid)
{
    Player* tank = ObjectAccessor::GetPlayer(*bot, guid);
    return tank && tank->IsAlive() && IsAnubarakTankPlayer(tank) ? tank : nullptr;
}
}

void RefreshTankPrediction(PlayerbotAI* botAI, AnubarakState* state)
{
    uint32 const now = getMSTime();
    if (!state || !PredictiveHealing::BeginRun(state->prediction, now))
        return;

    Player* bot = botAI->GetBot();
    Creature* boss = state->phaseValue == AnubarakPhase::Swarm ? GetAnubarak(bot) : nullptr;
    if (!boss)
    {
        PredictiveHealing::Stop(state->prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    fight.attackers.push_back({boss, 0.0f});
    for (Creature* burrower : ResolveAlive(bot, state->burrowers))
        if (!GoesUnder(burrower))
            fight.attackers.push_back({burrower, 0.0f});

    ForEachGroupMember(bot, [&fight](Player* member)
    {
        if (!member->IsAlive())
            return false;

        fight.members.push_back(member);
        if (IsAnubarakTankPlayer(member) &&
            std::any_of(fight.attackers.begin(), fight.attackers.end(),
                        [member](PredictiveHealing::Attacker const& attacker)
                        { return attacker.unit->GetVictim() == member; }))
            fight.tanks.push_back(member);

        return false;
    });

    fight.healers = PredictedHealers(fight.members);
    fight.floorPct = AHEAD_FLOOR_PCT;
    fight.busy = [state](Player* healer) { return healer->isMoving() || OwnHealFirst(*state, healer); };
    PredictiveHealing::Run(state->prediction, bot, fight, now);
}

Player* GetAnubarakHealAheadTarget(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    Player* bot = botAI->GetBot();
    AnubarakState const* state = !bot->isMoving() ? SwarmStateOf(botAI) : nullptr;
    PredictiveHealing::HealAhead const* due =
        state ? PredictiveHealing::DueAhead(state->prediction, bot, hold) : nullptr;
    if (!due || BeaconFirst(botAI))
        return nullptr;

    plan = *due;
    return LivingTank(bot, plan.target);
}

Player* GetAnubarakSpikeHealTarget(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer)
{
    Player* bot = botAI->GetBot();
    AnubarakState const* state = SwarmStateOf(botAI);
    PredictiveHealing::SpikeAnswer const* due = state ? PredictiveHealing::DueSpike(state->prediction, bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = LivingTank(bot, answer.tank);
    return tank && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
