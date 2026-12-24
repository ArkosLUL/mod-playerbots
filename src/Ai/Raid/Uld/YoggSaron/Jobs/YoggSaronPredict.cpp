/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronPredict.h"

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
#include "Timer.h"
#include "Trigger.h"
#include "YoggSaronCommon.h"
#include "YoggSaronState.h"
#include "YoggSaronTankSaves.h"

namespace UldYoggSaron
{
namespace
{
constexpr float AHEAD_FLOOR_PCT = 40.0f;
constexpr float COUNTED_GUARDIAN_PCT = 50.0f;
constexpr size_t HEALERS_FOR_ONE_AHEAD = 2;
constexpr size_t HEALERS_FOR_TWO_AHEAD = 4;
constexpr char const* BEACON = "beacon of light";
constexpr char const* BEACON_TRIGGER = "beacon of light on tank";

bool SaneOnPlatform(Player* member)
{
    return member && member->IsAlive() && !member->IsCharmed() &&
           YoggSaronRoomOf(member) == YOGG_SARON_ROOM_ARENA;
}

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

std::vector<PredictiveHealing::Healer> PredictedHealers(std::vector<Player*> const& members)
{
    std::vector<Player*> bots;
    size_t count = 0;
    for (Player* member : members)
    {
        if (!PlayerbotAI::IsHeal(member) || PlayerbotAI::IsTank(member))
            continue;

        ++count;
        if (IsYoggSaronBot(member))
            bots.push_back(member);
    }

    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              { return std::make_tuple(AheadRank(a), a->GetGUID()) < std::make_tuple(AheadRank(b), b->GetGUID()); });

    size_t const places = count >= HEALERS_FOR_TWO_AHEAD ? 2 : count >= HEALERS_FOR_ONE_AHEAD ? 1 : 0;
    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
        healers.push_back({healer, healers.size() < places});

    return healers;
}

void AddGuardians(PredictiveHealing::Fight& fight, Player* tank)
{
    for (Unit* attacker : tank->getAttackers())
    {
        Creature* guardian = attacker->ToCreature();
        if (guardian && guardian->IsAlive() && guardian->GetVictim() == tank &&
            (guardian->GetEntry() == NPC_IMMORTAL_GUARDIAN || guardian->GetEntry() == NPC_MARKED_IMMORTAL_GUARDIAN) &&
            guardian->GetHealthPct() >= COUNTED_GUARDIAN_PCT)
            fight.attackers.push_back({guardian, 0.0f});
    }
}

Player* LowestHurt(std::vector<Player*> const& members, Player* healer)
{
    Player* lowest = nullptr;
    float below = sPlayerbotAIConfig.AlmostFullHealth;
    for (Player* member : members)
    {
        float const health = member->GetHealthPct();
        if (health >= below || PredictiveHealing::HoldsBeacon(healer, member) ||
            !PredictiveHealing::InHealReach(healer, member))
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
           !YoggSaronHealSpellHeld(botAI, context->GetValue<uint32>("spell id", BEACON)->Get());
}
}

bool YoggSaronHealSpellHeld(PlayerbotAI* botAI, uint32 spellId)
{
    return YoggSaronSaveManaShort(botAI) && YoggSaronOverdrawsSave(botAI, spellId);
}

void YoggSaronTickPrediction(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (YoggSaronRoomOf(bot) != YOGG_SARON_ROOM_ARENA || !PredictiveHealing::BeginRun(state.prediction, now))
        return;

    Group* group = bot->GetGroup();
    if (!group || !YoggSaronInPhase3(botAI))
    {
        PredictiveHealing::Stop(state.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!SaneOnPlatform(member) || member->GetMap() != bot->GetMap())
            continue;

        fight.members.push_back(member);
        if (!PlayerbotAI::IsTank(member))
            continue;

        fight.tanks.push_back(member);
        AddGuardians(fight, member);
    }

    fight.healers = PredictedHealers(fight.members);
    fight.floorPct = AHEAD_FLOOR_PCT;
    fight.spellHeld = [](Player* healer, uint32 spellId)
    { return YoggSaronHealSpellHeld(GET_PLAYERBOT_AI(healer), spellId); };
    fight.beaconFeed = [&fight](Player* healer) { return LowestHurt(fight.members, healer); };
    fight.dying = [](Player* member)
    { return member->GetHealthPct() < sPlayerbotAIConfig.CriticalHealth && !PlayerbotAI::IsTank(member); };
    PredictiveHealing::Run(state.prediction, bot, fight, now);
}

Player* YoggSaronHealAheadTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::HealAhead& plan, bool& hold)
{
    YoggSaronEncounterState const* state = SaneOnPlatform(bot) && !bot->isMoving() ? YoggSaronStateOf(bot) : nullptr;
    PredictiveHealing::HealAhead const* due =
        state ? PredictiveHealing::DueAhead(state->prediction, bot, hold) : nullptr;
    if (!due || !YoggSaronInPhase3(botAI) || BeaconFirst(botAI, bot))
        return nullptr;

    plan = *due;
    Player* target = ObjectAccessor::GetPlayer(*bot, plan.target);
    return SaneOnPlatform(target) ? target : nullptr;
}

Player* YoggSaronSpikeHealTarget(PlayerbotAI* botAI, Player* bot, PredictiveHealing::SpikeAnswer& answer)
{
    YoggSaronEncounterState const* state = SaneOnPlatform(bot) ? YoggSaronStateOf(bot) : nullptr;
    PredictiveHealing::SpikeAnswer const* due = state ? PredictiveHealing::DueSpike(state->prediction, bot) : nullptr;
    if (!due || !YoggSaronInPhase3(botAI))
        return nullptr;

    answer = *due;
    Player* tank = ObjectAccessor::GetPlayer(*bot, answer.tank);
    return SaneOnPlatform(tank) && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
