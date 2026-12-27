/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_THADDIUSSTATE_H
#define _PLAYERBOT_THADDIUSSTATE_H

#include "NaxxLead.h"
#include "ObjectGuid.h"
#include "RaidObs.h"
#include "ThaddiusFight.h"

class Player;
class PlayerbotAI;

namespace NaxxThaddius
{
struct ThaddiusEncounterState
{
    uint32 refreshedMs = 0;
    uint32 sharedTick = 0;

    RaidObs::ObsValue<Phase> phase{"thaddius.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"thaddius.holder"};

    RaidObs::ObsGuidMap<Side> sides{"thaddius.side"};
    RaidObs::ObsValue<ObjectGuid> stalaggTank{"thaddius.stalaggtank"};
    RaidObs::ObsValue<ObjectGuid> feugenTank{"thaddius.feugentank"};
    RaidObs::ObsValue<Side> held{"thaddius.held"};
    uint32 addsMs = 0;
    Naxxramas::TankLead stalaggLead{"thaddius.stalagg.opened", "thaddius.stalagg.braked"};
    Naxxramas::TankLead feugenLead{"thaddius.feugen.opened", "thaddius.feugen.braked"};

    uint32 crossingMs = 0;
    bool shifting = false;
    uint32 shiftMs = 0;
    RaidObs::ObsValue<uint32> shifts{"thaddius.shifts"};
    RaidObs::ObsValue<bool> burst{"thaddius.burst"};
};

ThaddiusEncounterState const& ThaddiusStateOf(Player* bot);

void TickThaddius(PlayerbotAI* botAI);
void ResetThaddius(PlayerbotAI* botAI);
}

#endif
