#include "VezaxTriggers.h"

#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "UldData.h"
#include "Unit.h"
#include "VezaxAnimus.h"
#include "VezaxCamp.h"
#include "VezaxCrash.h"
#include "VezaxHolds.h"
#include "VezaxInterrupts.h"
#include "VezaxMark.h"
#include "VezaxState.h"
#include "VezaxSurvival.h"

using namespace UldVezax;

bool VezaxResetEncounterStateTrigger::IsActive()
{
    if (bot->GetMapId() != ULDUAR_MAP_ID)
        return false;

    Unit* vezax = GetVezax(botAI);
    if (vezax && vezax->IsInCombat())
        return false;

    return VezaxHasEncounterState(bot);
}

bool VezaxTankBuffTrigger::IsActive() { return VezaxTankBuffTarget(botAI, spell) != nullptr; }

bool VezaxMarkOfTheFacelessTrigger::IsActive()
{
    return IsVezaxMarkOfTheFacelessDue(botAI, bot);
}

bool VezaxMarkOfTheFacelessBreakTrigger::IsActive()
{
    return IsVezaxMarkBreakDue(botAI, bot);
}

bool VezaxShadowCrashDodgeTrigger::IsActive()
{
    return IsVezaxShadowCrashDodgeDue(botAI, bot);
}

bool VezaxSearingFlamesInterruptTrigger::IsActive()
{
    return IsVezaxSearingFlamesInterruptDue(botAI, bot);
}

bool VezaxSurgeOfDarknessTrigger::IsActive()
{
    return IsVezaxSurgeOfDarknessDue(botAI, bot);
}

bool VezaxLateSurgeExternalTrigger::IsActive()
{
    Player* holder = nullptr;
    return VezaxLateSurgeExternal(botAI, holder) != nullptr;
}

bool VezaxSaroniteAnimusTrigger::IsActive()
{
    return IsVezaxAnimusSwitchDue(botAI, bot, tankHold);
}

bool VezaxAnimusRedirectTrigger::IsActive()
{
    return IsVezaxAnimusRedirectDue(botAI, bot);
}

bool VezaxAnimusBringBackTrigger::IsActive()
{
    return IsVezaxAnimusBringBackDue(bot);
}

bool VezaxAnimusMeleeSpotTrigger::IsActive()
{
    return IsVezaxAnimusMeleeSpotDue(botAI, bot);
}

bool VezaxShadowCrashSoakTrigger::IsActive()
{
    return IsVezaxShadowCrashSoakDue(botAI, bot);
}

bool VezaxHoldTargetTrigger::IsActive()
{
    return IsVezaxHoldTargetDue(botAI);
}

bool VezaxDamageHoldTrigger::IsActive()
{
    return IsVezaxDamageHoldDue(botAI, bot);
}

bool VezaxRaidPositionTrigger::IsActive()
{
    return IsVezaxRaidPositionDue(botAI, bot);
}
