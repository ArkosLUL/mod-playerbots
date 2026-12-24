#include "AuriayaTriggers.h"

#include "GameObject.h"
#include "Object.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "AuriayaCommon.h"
#include "AuriayaCooldowns.h"
#include "AuriayaPositions.h"
#include "AuriayaTanks.h"
#include "AuriayaTargets.h"
#include "UldScripts.h"
#include "EncounterHelpers.h"
#include "ScriptedCreature.h"
#include "SharedDefines.h"
#include "Trigger.h"
#include "Vehicle.h"
#include <MovementActions.h>
#include <FollowMasterStrategy.h>

#include <cmath>

using namespace UldAuriaya;

bool AuriayaFallFromFloorTrigger::IsActive()
{
    return bot->GetPositionZ() < ULDUAR_AURIAYA_AXIS_Z_PATHING_ISSUE_DETECT && AuriayaEncounterActive(botAI);
}

bool AuriayaSeepingEssenceTrigger::IsActive()
{
    return IsInAuriayaPool(bot) && AuriayaEncounterActive(botAI);
}

bool AuriayaRaidPositionTrigger::IsActive() { return IsAuriayaRaidPositionDue(botAI, bot); }

bool AuriayaSetDpsPriorityTrigger::IsActive() { return IsAuriayaSetDpsPriorityDue(botAI, bot); }

bool AuriayaSentryTauntTrigger::IsActive() { return IsAuriayaSentryTauntDue(botAI, bot); }

bool AuriayaOffTankTargetTrigger::IsActive() { return IsAuriayaOffTankTargetDue(botAI, bot); }

bool AuriayaMainTankSentryTrigger::IsActive() { return IsAuriayaMainTankSentryDue(botAI, bot); }

bool AuriayaBearFormTrigger::IsActive() { return IsAuriayaBearFormDue(bot); }

bool AuriayaPrePullBearFormTrigger::IsActive() { return IsAuriayaPrePullBearFormDue(bot); }

bool AuriayaOffTankBraceTrigger::IsActive() { return IsAuriayaOffTankBraceDue(botAI, bot); }

bool AuriayaSentryCooldownTrigger::IsActive() { return GetAuriayaSentryCooldown(botAI, bot) != nullptr; }
