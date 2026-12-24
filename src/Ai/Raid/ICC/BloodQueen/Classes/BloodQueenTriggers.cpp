/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenTriggers.h"

#include "BloodQueenBites.h"
#include "BloodQueenCommon.h"
#include "BloodQueenDefensives.h"
#include "BloodQueenFear.h"
#include "BloodQueenHeals.h"
#include "BloodQueenMana.h"
#include "BloodQueenMindControl.h"
#include "BloodQueenPact.h"
#include "BloodQueenShadows.h"
#include "BloodQueenStands.h"
#include "BloodQueenTanks.h"
#include "Creature.h"
#include "Playerbots.h"
#include "Position.h"
#include "RaidDefensive.h"

using namespace IccBloodQueen;

bool IccBqlDodgeTrigger::IsActive() { return IsBqlInShadow(botAI); }

bool IccBqlBiteTrigger::IsActive() { return GetBqlBiteTarget(botAI) != nullptr; }

bool IccBqlBiteMeetTrigger::IsActive()
{
    Position spot;
    return GetBqlBiteMeet(botAI, spot);
}

bool IccBqlShadowsTrigger::IsActive()
{
    Position spot;
    return GetBqlShadowsWalk(botAI, spot);
}

bool IccBqlPactTrigger::IsActive()
{
    Position spot;
    return GetBqlPactWalk(botAI, spot);
}

bool IccBqlWhirlDefensiveTrigger::IsActive() { return static_cast<bool>(GetBqlWhirlPersonal(botAI)); }

bool IccBqlWhirlCoverTrigger::IsActive() { return GetBqlWhirlCover(botAI) != RaidCover::None; }

bool IccBqlPactCoverTrigger::IsActive() { return GetBqlPactCover(botAI) != RaidCover::None; }

bool IccBqlTankDefensiveTrigger::IsActive() { return GetBqlTankDefensive(botAI, "bql.defensive") != 0; }

bool IccBqlAntiFearTrigger::IsActive()
{
    return bot->getClass() == CLASS_PRIEST && !IsBqlWardKeeper(botAI) &&
           (IsBqlSelfWardDue(botAI) || RaidAntiFearTrigger::IsActive());
}

bool IccBqlAntiFearTrigger::FearWindowActive() { return IsBqlFearWindow(botAI); }

bool IccBqlCarrierFearGuardTrigger::IsActive() { return GetBqlCarrierFearGuard(botAI) != 0; }

bool IccBqlKeeperWardTrigger::IsActive() { return GetBqlKeeperWardTarget(botAI) != nullptr; }

bool IccBqlTremorTrigger::IsActive() { return IsBqlTremorDue(botAI); }

bool IccBqlMassDispelTrigger::IsActive() { return GetBqlMassDispelTarget(botAI) != nullptr; }

bool IccBqlFrenzyCcTrigger::IsActive()
{
    uint32 spellId = 0;
    return GetBqlFrenzyCc(botAI, spellId) != nullptr;
}

bool IccBqlTankStanceTrigger::IsActive() { return GetBqlTankStance(botAI) != nullptr; }

bool IccBqlInnervateTrigger::IsActive() { return GetBqlInnervateTarget(botAI) != nullptr; }

bool IccBqlHealSpreadTrigger::IsActive() { return GetBqlHealSpreadTarget(botAI) != nullptr; }

bool IccBqlMirrorHealTrigger::IsActive()
{
    bool beacon = false;
    return GetBqlMirrorHealWork(botAI, urgent, beacon) != nullptr;
}

bool IccBqlRedirectTrigger::IsActive() { return IsBqlRedirectDue(botAI); }

bool IccBqlTauntTrigger::IsActive() { return GetBqlTauntTarget(botAI) != nullptr; }

bool IccBqlBrakeTrigger::IsActive()
{
    Creature* queen = IsBqlBraked(botAI) ? GetBqlQueen(botAI) : nullptr;
    return queen && (bot->GetVictim() == queen || AI_VALUE(Unit*, "current target") == queen);
}

bool IccBqlStandTrigger::IsActive()
{
    Position spot;
    return GetBqlStandWalk(botAI, spot) || (IsBqlStandPaused(botAI) && bot->isMoving());
}
