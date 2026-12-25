/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyPredict.h"

#include <algorithm>

#include "Group.h"
#include "IronAssemblyCommon.h"
#include "IronAssemblyDefensives.h"
#include "IronAssemblyHazards.h"
#include "IronAssemblyState.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "Timer.h"

namespace UldIronAssembly
{
namespace
{
bool DiesFirst(Player* tank, uint32 inMs)
{
    uint32 const left = IronAssemblyOverwhelmingPowerLeftMs(tank);
    return left && left <= inMs;
}
}

void IronAssemblyTickPrediction(IronAssemblyEncounterState& state, PlayerbotAI* botAI, Unit* steelbreaker)
{
    uint32 const now = getMSTime();
    if (!PredictiveHealing::BeginRun(state.prediction, now))
        return;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    Spell* punch = group ? IronAssemblyFusionPunchCast(steelbreaker) : nullptr;
    Unit* target =
        punch ? ObjectAccessor::GetUnit(*steelbreaker, punch->m_targets.GetUnitTargetGUID()) : nullptr;
    Player* tank = target ? target->ToPlayer() : nullptr;
    uint32 const inMs = punch ? static_cast<uint32>(std::max(punch->GetCastTimeRemaining(), 0)) : 0;
    if (!IronAssemblyMemberCounts(tank, bot->GetInstanceId()) || DiesFirst(tank, inMs))
    {
        PredictiveHealing::Stop(state.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IronAssemblyMemberCounts(member, bot->GetInstanceId()))
            continue;

        fight.members.push_back(member);
        if (PlayerbotAI::IsHeal(member) && GET_PLAYERBOT_AI(member))
            fight.healers.push_back({member, false});
    }

    fight.tanks.push_back(tank);
    PredictiveHealing::AddCast(fight, steelbreaker, tank, punch->GetSpellInfo(), inMs);
    fight.busy = [](Player* healer) { return IronAssemblyMemberMustMove(GET_PLAYERBOT_AI(healer), healer); };
    PredictiveHealing::Run(state.prediction, bot, fight, now);
}

Player* IronAssemblySpikeHealTarget(Player* bot, PredictiveHealing::SpikeAnswer& answer)
{
    IronAssemblyEncounterState const* state = bot && bot->IsAlive() ? IronAssemblyStateOf(bot) : nullptr;
    PredictiveHealing::SpikeAnswer const* due = state ? PredictiveHealing::DueSpike(state->prediction, bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = ObjectAccessor::GetPlayer(*bot, answer.tank);
    return tank && tank->IsAlive() && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}
}
