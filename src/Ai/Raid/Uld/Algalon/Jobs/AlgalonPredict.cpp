/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AlgalonPredict.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "AlgalonBigBang.h"
#include "AlgalonCommon.h"
#include "AlgalonDodge.h"
#include "AlgalonState.h"
#include "Creature.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Timer.h"

namespace UldAlgalon
{
namespace
{
constexpr float AHEAD_FLOOR_PCT = 25.0f;
constexpr float LATER_SWING_SHARE = 0.6f;
constexpr size_t HEALERS_FOR_ONE_AHEAD = 2;

uint8 AheadRank(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_DRUID:
            return 1;
        case CLASS_SHAMAN:
            return 2;
        default:
            return 3;
    }
}

bool PredictionOpen(AlgalonEncounterState const& state, Creature* boss)
{
    AlgalonPhase const phase = state.phase.Get();
    if (!state.engaged || (phase != AlgalonPhase::One && phase != AlgalonPhase::Two))
        return false;

    return !state.bigBangCasting && !CurrentBigBang(boss) &&
           (!state.lastBigBangEndMs ||
            getMSTimeDiff(state.lastBigBangEndMs, getMSTime()) >= ULDUAR_ALGALON_BIG_BANG_STILL_MS);
}

std::vector<Player*> PredictedTanks(AlgalonEncounterState const& state, Group* group, Player* holder)
{
    std::vector<Player*> tanks;
    if (holder && CanStayOut(holder))
        tanks.push_back(holder);

    for (ObjectGuid const& guid : state.swapPair)
        if (Player* tank = FindGroupMember(group, guid); tank && tank != holder && CanStayOut(tank))
            tanks.push_back(tank);

    return tanks;
}

std::vector<PredictiveHealing::Healer> PredictedHealers(AlgalonEncounterState const& state,
                                                        std::vector<Player*> const& members)
{
    std::vector<Player*> bots;
    size_t count = 0;
    for (Player* member : members)
    {
        if (!PlayerbotAI::IsHeal(member) || PlayerbotAI::IsTank(member) || !CanStayOut(member))
            continue;

        ++count;
        if (IsBot(member))
            bots.push_back(member);
    }

    auto const order = [&state](Player* healer)
    { return std::make_tuple(!state.tankHealers.count(healer->GetGUID()), AheadRank(healer), healer->GetGUID()); };
    std::sort(bots.begin(), bots.end(), [&order](Player* a, Player* b) { return order(a) < order(b); });

    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
        healers.push_back({healer, healers.empty() && count >= HEALERS_FOR_ONE_AHEAD});

    return healers;
}

bool RunsFromHazard(Player* healer)
{
    return AlgalonCosmicSmashThreatens(healer) || AlgalonDyingStarThreatens(healer) ||
           IsAlgalonLeaveBlackHoleDue(GET_PLAYERBOT_AI(healer), healer);
}
}

void AlgalonTickPrediction(AlgalonEncounterState& state, PlayerbotAI* botAI)
{
    uint32 const now = getMSTime();
    if (!PredictiveHealing::BeginRun(state.prediction, now))
        return;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    Creature* boss = group ? FindAlgalon(bot) : nullptr;
    if (!boss || !boss->IsAlive() || !boss->IsInCombat() || !PredictionOpen(state, boss))
    {
        PredictiveHealing::Stop(state.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        if (Player* member = ref->GetSource(); InFight(member))
            fight.members.push_back(member);

    fight.tanks = PredictedTanks(state, group, BossHolder(boss));
    fight.attackers.push_back({boss, LATER_SWING_SHARE});
    fight.healers = PredictedHealers(state, fight.members);
    fight.floorPct = AHEAD_FLOOR_PCT;
    fight.busy = &RunsFromHazard;
    PredictiveHealing::Run(state.prediction, bot, fight, now);
}

Player* AlgalonHealAheadTarget(Player* bot, PredictiveHealing::HealAhead& plan, bool& hold)
{
    AlgalonEncounterState const* state = bot && CanStayOut(bot) && !bot->isMoving() ? FindState(bot) : nullptr;
    PredictiveHealing::HealAhead const* due =
        state ? PredictiveHealing::DueAhead(state->prediction, bot, hold) : nullptr;
    if (!due)
        return nullptr;

    plan = *due;
    Player* target = ObjectAccessor::GetPlayer(*bot, plan.target);
    return target && CanStayOut(target) ? target : nullptr;
}

Player* AlgalonSpikeHealTarget(Player* bot, PredictiveHealing::SpikeAnswer& answer)
{
    AlgalonEncounterState const* state = bot && CanStayOut(bot) ? FindState(bot) : nullptr;
    PredictiveHealing::SpikeAnswer const* due = state ? PredictiveHealing::DueSpike(state->prediction, bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = ObjectAccessor::GetPlayer(*bot, answer.tank);
    return tank && CanStayOut(tank) && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
