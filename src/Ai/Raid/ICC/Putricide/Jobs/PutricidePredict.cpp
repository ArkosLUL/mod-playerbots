/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricidePredict.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideDodge.h"
#include "PutricidePlague.h"
#include "PutricideStack.h"
#include "Trigger.h"

namespace IccPutricide
{
namespace
{
constexpr float LATER_SWING_SHARE = 0.5f;
constexpr size_t HEALERS_FOR_ONE_AHEAD = 2;
constexpr size_t HEALERS_FOR_TWO_AHEAD = 4;
constexpr uint8 RANK_SHAMAN = 1;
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

bool PredictsHits(PpState const& st) { return st.phase == 3 && !st.passive; }

bool Busy(PpState const& st, Player* healer)
{
    PlayerbotAI* healerAI = GET_PLAYERBOT_AI(healer);
    return !healerAI || KiteCloud(st, healer) || IsCarrier(st, healer) || IsPpPlagueReceiving(healerAI) ||
           (healer->isMoving() && StackDuty(st, healer)) || GetPpHazardKind(healerAI);
}

std::vector<PredictiveHealing::Healer> PredictedHealers(PpState const& st, std::vector<Player*> const& members,
                                                        Player* held)
{
    std::vector<Player*> bots;
    size_t count = 0;
    for (Player* member : members)
    {
        if (!IcecrownHelpers::IsHealer(member) || IsTankPlayer(member))
            continue;

        ++count;
        if (IsDutyBot(member))
            bots.push_back(member);
    }

    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              { return std::make_tuple(AheadRank(a), a->GetGUID()) < std::make_tuple(AheadRank(b), b->GetGUID()); });

    size_t places = !held ? 0 : count >= HEALERS_FOR_TWO_AHEAD ? 2 : count >= HEALERS_FOR_ONE_AHEAD ? 1 : 0;
    bool first = true;
    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
    {
        bool const ahead = places && (first || AheadRank(healer) <= RANK_SHAMAN) && !Busy(st, healer) &&
                           PredictiveHealing::InHealReach(healer, held);
        if (ahead)
        {
            --places;
            first = false;
        }

        healers.push_back({healer, ahead});
    }

    return healers;
}

Player* LowestHurt(std::vector<Player*> const& members, Player* healer, Player* held)
{
    Player* lowest = nullptr;
    float below = sPlayerbotAIConfig.AlmostFullHealth;
    for (Player* member : members)
    {
        float const health = member->GetHealthPct();
        if (member == held || health >= below || member->GetVehicle() ||
            !PredictiveHealing::InHealReach(healer, member))
            continue;

        lowest = member;
        below = health;
    }

    return lowest;
}

bool IsDying(Player* member)
{
    return !IsTankPlayer(member) && !member->GetVehicle() &&
           member->GetHealthPct() < sPlayerbotAIConfig.CriticalHealth;
}

bool BeaconFirst(PlayerbotAI* botAI)
{
    if (botAI->GetBot()->getClass() != CLASS_PALADIN)
        return false;

    Trigger* beacon = botAI->GetAiObjectContext()->GetTrigger(BEACON_TRIGGER);
    return beacon && beacon->IsActive();
}
}

void UpdatePpPrediction(PpState& st, Player* bot, Creature* boss, uint32 now)
{
    if (!PredictiveHealing::BeginRun(st.prediction, now))
        return;

    if (!PredictsHits(st) || !boss->IsInCombat())
    {
        PredictiveHealing::Stop(st.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    fight.members = MembersOnMap(bot);
    for (Player* member : fight.members)
        if (member->IsAlive() && IsTankPlayer(member) && !member->GetVehicle())
            fight.tanks.push_back(member);

    Unit* const victim = boss->GetVictim();
    std::stable_partition(fight.tanks.begin(), fight.tanks.end(), [victim](Player* tank) { return tank == victim; });
    Player* const held = !fight.tanks.empty() && fight.tanks.front() == victim ? fight.tanks.front() : nullptr;
    fight.attackers.push_back({boss, LATER_SWING_SHARE});
    fight.healers = PredictedHealers(st, fight.members, held);
    fight.busy = [&st](Player* healer) { return Busy(st, healer); };
    fight.beaconFeed = [&fight, held](Player* healer) { return LowestHurt(fight.members, healer, held); };
    fight.dying = &IsDying;
    PredictiveHealing::Run(st.prediction, bot, fight, now);
}

Player* GetPpHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || bot->isMoving())
        return nullptr;

    PredictiveHealing::HealAhead const* due = PredictiveHealing::DueAhead(st->prediction, bot, hold);
    if (!due || Busy(*st, bot) || BeaconFirst(botAI))
        return nullptr;

    plan = *due;
    return MemberOf(bot, plan.target);
}

Player* GetPpSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    PredictiveHealing::SpikeAnswer const* due =
        st && bot->IsAlive() ? PredictiveHealing::DueSpike(st->prediction, bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = MemberOf(bot, answer.tank);
    return tank && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
