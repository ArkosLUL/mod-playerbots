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
#include "LichKingHealers.h"
#include "LichKingInfest.h"
#include "LichKingSaves.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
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

bool IsDying(Player* member)
{
    uint32 const under = IsLkInfested(member) ? sPlayerbotAIConfig.LowHealth : sPlayerbotAIConfig.CriticalHealth;
    return member->GetHealthPct() < under && !member->GetVehicle() && !IsLkTankPlayer(member);
}
}

bool PredictsHits(IccLichKingPhaseId phase) { return phase == IccLichKingPhaseId::One; }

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
    fight.attackers.push_back({boss});
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged)
            fight.attackers.push_back({CreatureOf(bot, add.guid)});

    for (Player* healer : LkHealerOrder(fight.members))
        fight.healers.push_back({healer, HealsTanks(st, healer)});

    fight.busy = [&st](Player* healer) { return UnableToAct(healer) || st.cover.count(healer->GetGUID()); };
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
