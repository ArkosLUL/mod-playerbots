/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionPredict.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "GroupReference.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SartharionDodges.h"
#include "SartharionState.h"
#include "SartharionWindows.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

#include <algorithm>
#include <string>
#include <tuple>
#include <vector>

namespace OsSartharion
{
namespace
{
constexpr float AHEAD_FLOOR_PCT = 25.0f;
constexpr float LATER_SWING_SHARE = 0.6f;
constexpr std::size_t HEALERS_FOR_ONE_AHEAD = 2;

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
            return 3;
    }
}

bool Dodges(Player* healer)
{
    PlayerbotAI* healerAI = GET_PLAYERBOT_AI(healer);
    return !healerAI || LiveMechanic(healerAI) != SartharionMechanic::None;
}

std::vector<Player*> PlatformMembers(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
        if (Player* member = ref->GetSource();
            member && member->IsAlive() && member->IsInMap(bot) && OnThePlatform(member))
            members.push_back(member);

    return members;
}

std::vector<PredictiveHealing::Healer> PredictedHealers(std::vector<Player*> const& members, Player* kept)
{
    std::vector<Player*> bots;
    std::size_t count = 0;
    for (Player* member : members)
    {
        if (!PlayerbotAI::IsHeal(member) || PlayerbotAI::IsTank(member))
            continue;

        ++count;
        if (IsOsDutyBot(member))
            bots.push_back(member);
    }

    auto const order = [kept](Player* healer)
    {
        bool const beacon = kept && PredictiveHealing::HoldsBeacon(healer, kept);
        return std::make_tuple(!beacon, AheadRank(healer), healer->GetGUID());
    };
    std::sort(bots.begin(), bots.end(), [&order](Player* a, Player* b) { return order(a) < order(b); });

    bool open = kept && count >= HEALERS_FOR_ONE_AHEAD;
    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
    {
        bool const ahead =
            open && !Dodges(healer) &&
            (PredictiveHealing::HoldsBeacon(healer, kept) || PredictiveHealing::InHealReach(healer, kept));
        open = open && !ahead;
        healers.push_back({healer, ahead});
    }

    return healers;
}

void AddFlameBreath(PredictiveHealing::Fight& fight, Unit* boss)
{
    Spell* cast = FlameBreathCast(boss);
    uint32 const inMs = cast ? static_cast<uint32>(std::max(cast->GetCastTimeRemaining(), 0)) : 0;
    bool const noted = RaidObs::Active();
    for (Player* tank : fight.tanks)
    {
        uint32 const size = cast && InFrontArc(*boss, *tank, 0.0f)
                                ? PredictiveHealing::AddCast(fight, boss, tank, cast->GetSpellInfo(), inMs)
                                : 0;
        if (noted)
            RaidObs::NoteDerived(tank, "sartharion.breathhit", size ? std::to_string(size) : std::string("none"));
    }
}

Player* BeaconFeed(std::vector<Player*> const& members, Player* healer, Player* kept)
{
    Player* lowest = nullptr;
    for (Player* member : members)
        if (member != kept && (!lowest || member->GetHealthPct() < lowest->GetHealthPct()) &&
            PredictiveHealing::InHealReach(healer, member))
            lowest = member;

    return lowest;
}

bool IsDying(Player* member)
{
    return !PlayerbotAI::IsTank(member) && member->GetHealthPct() < sPlayerbotAIConfig.CriticalHealth;
}

SartharionEncounterState const* HealerState(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->IsAlive() && OnThePlatform(bot) && !Dodges(bot) ? SartharionStateOf(bot) : nullptr;
}

Player* LiveOnPlatform(Player* bot, ObjectGuid guid)
{
    Player* member = ObjectAccessor::GetPlayer(*bot, guid);
    return member && member->IsAlive() && OnThePlatform(member) ? member : nullptr;
}
}

void UpdatePrediction(SartharionEncounterState& state, Player* bot)
{
    uint32 const now = getMSTime();
    if (!PredictiveHealing::BeginRun(state.prediction, now))
        return;

    Unit* boss = GetSartharion(bot);
    if (!boss || !boss->IsInCombat())
    {
        PredictiveHealing::Stop(state.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    fight.members = PlatformMembers(bot);
    for (Player* tank : {EncounterHelpers::GetGroupMainTank(bot), GetOffTank(bot)})
        if (tank && std::find(fight.members.begin(), fight.members.end(), tank) != fight.members.end())
            fight.tanks.push_back(tank);

    Player* const kept = fight.tanks.empty() ? nullptr : fight.tanks.front();
    fight.attackers.push_back({boss->ToCreature(), LATER_SWING_SHARE});
    AddFlameBreath(fight, boss);
    fight.healers = PredictedHealers(fight.members, kept);
    fight.floorPct = AHEAD_FLOOR_PCT;
    fight.busy = &Dodges;
    fight.beaconFeed = [&fight, kept](Player* healer) { return BeaconFeed(fight.members, healer, kept); };
    fight.dying = &IsDying;
    PredictiveHealing::Run(state.prediction, bot, fight, now);
}

Player* HealAheadTarget(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    Player* bot = botAI->GetBot();
    SartharionEncounterState const* state = bot->isMoving() ? nullptr : HealerState(botAI);
    PredictiveHealing::HealAhead const* due =
        state ? PredictiveHealing::DueAhead(state->prediction, bot, hold) : nullptr;
    if (!due)
        return nullptr;

    plan = *due;
    return LiveOnPlatform(bot, plan.target);
}

Player* SpikeHealTarget(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer)
{
    Player* bot = botAI->GetBot();
    SartharionEncounterState const* state = HealerState(botAI);
    PredictiveHealing::SpikeAnswer const* due = state ? PredictiveHealing::DueSpike(state->prediction, bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = LiveOnPlatform(bot, answer.tank);
    return tank && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
