#include "HodirTriggers.h"

#include "HodirBuffs.h"
#include "HodirCommon.h"
#include "HodirIcicles.h"
#include "HodirShed.h"
#include "HodirStands.h"
#include "HodirStorm.h"
#include "HodirTanks.h"
#include "HodirTargets.h"
#include "HodirThreat.h"

using namespace UldHodir;

bool HodirBitingColdTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirBitingColdUp(botAI, bot);
}

bool HodirNearSnowpackedIcicleTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirShelterWalkDue(botAI, bot);
}

bool HodirFrostResistanceTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirFrostResistanceDue(botAI, bot);
}

bool HodirIcicleDodgeTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirIcicleDodgeDue(botAI, bot);
}

bool HodirRaidPositionTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirStandWalkDue(botAI, bot);
}

bool HodirSetDpsPriorityTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirDpsPriorityDue(botAI, bot);
}

bool HodirFrozenBlowsSwapTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirFrozenBlowsSwapDue(botAI, bot);
}

bool HodirTankDefensiveTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return GetHodirTankDefensive(botAI, bot, "hodir.defensive") != 0;
}

bool HodirRedirectThreatTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirRedirectDue(botAI, bot);
}

bool HodirThreatStepOutTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirThreatStepOutDue(botAI, bot);
}

bool HodirSpreadStormCloudTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirStormCloudSpreadDue(botAI, bot);
}

bool HodirCollectStormPowerTrigger::IsActive()
{
    HodirReadScope const read(botAI);
    return IsHodirStormCollectDue(botAI, bot);
}
