/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaTriggers.h"

#include <string>

#include "SindragosaHeals.h"
#include "SindragosaPredict.h"
#include "SindragosaSupport.h"
#include "SindragosaTanks.h"
#include "SindragosaUnchained.h"
#include "SindragosaWalks.h"
#include "Playerbots.h"
#include "Position.h"

using namespace IccSindragosa;

bool IccSindragosaColdTrigger::IsActive()
{
    Position spot;
    return GetSgColdWalk(botAI, spot);
}

bool IccSindragosaSplashTrigger::IsActive()
{
    Position spot;
    return GetSgSplashWalk(botAI, spot);
}

bool IccSindragosaBombHideTrigger::IsActive()
{
    Position spot;
    return GetSgBombHideWalk(botAI, spot);
}

bool IccSindragosaBeaconTrigger::IsActive()
{
    Position spot;
    return GetSgBeaconWalk(botAI, spot);
}

bool IccSindragosaTankDefensiveTrigger::IsActive() { return GetSgTankDefensive(botAI, "sg.defensive") != 0; }

bool IccSindragosaTauntTrigger::IsActive()
{
    bool swap = false;
    return GetSgTauntTarget(botAI, swap) != nullptr;
}

bool IccSindragosaTankStanceTrigger::IsActive() { return GetSgTankStance(botAI) != nullptr; }

bool IccSindragosaBuffetHideTrigger::IsActive()
{
    Position spot;
    return GetSgBuffetHideWalk(botAI, spot);
}

bool IccSindragosaUnchainedTrigger::IsActive()
{
    Position spot;
    return GetSgUnchainedWalk(botAI, spot);
}

bool IccSindragosaPurgeTrigger::IsActive()
{
    bool drop = false;
    return GetSgPurge(botAI, drop) != 0;
}

bool IccSindragosaFreedomTrigger::IsActive() { return GetSgFreedomTarget(botAI) != nullptr; }

bool IccSindragosaCoverTrigger::IsActive()
{
    std::string spell;
    return GetSgCoverTarget(botAI, spell) != nullptr;
}

bool IccSindragosaRaidCoverTrigger::IsActive() { return GetSgRaidCover(botAI) != RaidCover::None; }

bool IccSindragosaBeaconHealTrigger::IsActive()
{
    std::string spell;
    return GetSgBeaconHealTarget(botAI, spell) != nullptr;
}

bool IccSindragosaLightBeaconTrigger::IsActive() { return GetSgLightBeaconTarget(botAI) != nullptr; }

bool IccSindragosaLightJudgeTrigger::IsActive() { return GetSgLightJudgeTarget(botAI) != nullptr; }

bool IccSindragosaFlyInShieldTrigger::IsActive()
{
    std::string spell;
    return GetSgFlyInShieldTarget(botAI, spell) != nullptr;
}

bool IccSindragosaCircleSummonTrigger::IsActive()
{
    return IsSgCircleSummonDue(botAI) && botAI->CanCastSpell("demonic circle: summon", bot);
}

bool IccSindragosaCircleTeleportTrigger::IsActive() { return IsSgCircleTeleportDue(botAI); }

bool IccSindragosaColdLeapTrigger::IsActive()
{
    float facing = 0.0f;
    return GetSgColdLeap(botAI, facing) != 0;
}

bool IccSindragosaSpikeHealTrigger::IsActive()
{
    PredictiveHealing::SpikeAnswer answer;
    return GetSgSpikeHeal(botAI, answer) != nullptr;
}

bool IccSindragosaHealAheadTrigger::IsActive()
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    return GetSgHealAhead(botAI, plan, hold) != nullptr;
}

bool IccSindragosaHealTrigger::IsActive() { return GetSgHealTarget(botAI) != nullptr; }

bool IccSindragosaHoldTrigger::IsActive() { return GetSgHoldDue(botAI) != 0; }

bool IccSindragosaTombAoeTrigger::IsActive()
{
    uint32 spellId = 0;
    Position at;
    return GetSgTombAoe(botAI, spellId, at);
}

bool IccSindragosaStandTrigger::IsActive()
{
    Position spot;
    return GetSgStandWalk(botAI, spot) || (IsSgStandHalted(botAI) && bot->isMoving());
}
