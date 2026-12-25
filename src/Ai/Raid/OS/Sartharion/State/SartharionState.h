/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONSTATE_H
#define _PLAYERBOT_SARTHARIONSTATE_H

#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"
#include "SartharionCommon.h"

#include <unordered_map>
#include <unordered_set>

class Player;
class PlayerbotAI;

namespace OsSartharion
{
struct SartharionEncounterState
{
    uint32 fightStartMs = 0;
    uint32 refreshedMs = 0;

    RaidObs::ObsValue<bool> mainTankDragged{"sartharion.dragdone"};
    uint32 mainTankDragArrivedMs = 0;
    uint32 mainTankDragStartedMs = 0;

    RaidObs::ObsValue<bool> burstWindowOpen{"sartharion.burstwindow"};
    RaidObs::ObsValue<bool> lustWindowOpen{"sartharion.lustwindow"};
    RaidObs::ObsValue<bool> tormentWaveReached{"sartharion.tormentwave"};

    RaidObs::ObsValue<bool> loneOffTank{"sartharion.loneofftank"};
    RaidObs::ObsValue<bool> drakesGone{"sartharion.drakesgone"};

    bool portalSquadElected = false;
    RaidObs::ObsGuidSet portalSquad{"sartharion.portalsquad"};
    RaidObs::ObsGuidSet platformDealer{"sartharion.platformdealer"};

    RaidObs::ObsValue<bool> tenebronWait{"sartharion.tenebronwait"};
    bool tenebronWaitOver = false;
    uint32 tenebronWaitStartMs = 0;

    RaidObs::ObsValue<bool> giftUp{"sartharion.gift"};
    RaidObs::ObsValue<bool> shadronTripDone{"sartharion.shadrontrip"};
    RaidObs::ObsValue<bool> squadShort{"sartharion.squadshort"};
    RaidObs::ObsGuidSet realmRetreat{"sartharion.realmretreat"};

    bool tormentUp = false;
    RaidObs::ObsValue<bool> vesperonTripDone{"sartharion.vesperontrip"};
    RaidObs::ObsValue<bool> finishShadron{"sartharion.finishshadron"};
    RaidObs::ObsValue<bool> finishVesperon{"sartharion.finishvesperon"};

    RaidObs::ObsGuidSet threatBrake{"sartharion.brake"};
    RaidObs::ObsGuidSet pullHold{"sartharion.pullhold"};
    RaidObs::ObsGuidMap<ObjectGuid> drakeBrake{"sartharion.drakebrake"};
    std::unordered_set<ObjectGuid> drakeBrakeOver;

    ObjectGuid offTankDrake;
    RaidObs::ObsValue<bool> offTankChase{"sartharion.chase"};
    uint32 offTankChaseFlipMs = 0;
    RaidObs::ObsValue<bool> offTankHaul{"sartharion.haul"};

    uint32 waveSummonedMs = 0;
    TsunamiWave waveSide = TsunamiWave::None;

    bool offTankWarned = false;
    std::unordered_set<ObjectGuid> tsunamiTraced;

    std::unordered_map<ObjectGuid, uint32> shiftedMs;
    std::unordered_map<ObjectGuid, uint32> looseBlazes;

    PredictiveHealing::Prediction prediction{"sartharion.ahead", "sartharion.spike"};
};

SartharionEncounterState const* SartharionStateOf(Player* bot);
bool LoneOffTankRaid(Player* bot);
bool LeftRealmRecently(Player* bot);
bool DrakesGone(Player* bot);
bool SquadWaitsForTenebron(Player* bot);
bool ShadronTripDone(Player* bot);
bool SquadShort(Player* bot);
bool SquadFinishesShadron(Player* bot);
bool SquadFinishesVesperon(Player* bot);

void TickSartharion(PlayerbotAI* botAI);

void SartharionNoteDragStarted(Player* bot, uint32 startedMs);
void SartharionNoteDragArrived(Player* bot, uint32 arrivedMs);
void SartharionNoteDragDone(Player* bot);
void SartharionNoteHealAhead(Player* healer, PredictiveHealing::HealAhead const& plan);
void SartharionNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer);

void ResetSartharionEncounter(PlayerbotAI* botAI);
}

#endif
