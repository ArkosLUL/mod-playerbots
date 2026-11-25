/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimState.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "ThorimColossus.h"
#include "ThorimFrostAura.h"
#include "ThorimRing.h"
#include "ThorimTanks.h"

namespace UldThorim
{
void TickThorim(PlayerbotAI* botAI)
{
    ThorimTickBarrierBail(botAI, botAI->GetBot());
    ThorimTickHumanTankCalls(botAI);
    ThorimTickAnchorTank(botAI);
    ThorimTickFrostAuraPaladin(botAI);
    ThorimTickChainLightning(botAI);
}
}
