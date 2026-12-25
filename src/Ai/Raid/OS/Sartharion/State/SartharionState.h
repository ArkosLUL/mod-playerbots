/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SARTHARIONSTATE_H
#define _PLAYERBOT_SARTHARIONSTATE_H

#include "OSGeometry.h"
#include "ObjectGuid.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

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
    std::unordered_set<ObjectGuid> squadHealers;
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
    ObsidianSanctum::Wave waveSide = ObsidianSanctum::Wave::None;

    bool offTankWarned = false;
    std::unordered_set<ObjectGuid> tsunamiTraced;

    std::unordered_map<ObjectGuid, uint32> shiftedMs;
    std::unordered_map<ObjectGuid, uint32> looseBlazes;

    PredictiveHealing::Prediction prediction{"sartharion.ahead", "sartharion.spike"};
};

struct SartharionTactics
{
    ObsidianSanctum::Point shadronTankSpot;
    float healerLineX;
    float healerLineTolerance;
    float pullThreatFloor;
    float twoDrakesCooldownPct;
    float realmEnterPct;
    float realmEnterHealerPct;
};

SartharionEncounterState const& SartharionStateOf(Player* bot);
SartharionTactics const& SartharionTacticsOf(SartharionEncounterState const& state);
uint32 EncounterElapsedMs(Player* bot);
void Mark(RaidObs::ObsGuidSet& marked, Player* player, bool wanted);

void TickSartharion(PlayerbotAI* botAI);
void ResetSartharionEncounter(PlayerbotAI* botAI);

void SartharionNoteDrag(Player* bot, uint32 startedMs, uint32 arrivedMs);
void SartharionNoteDragDone(Player* bot);
void SartharionNoteHealAhead(Player* healer, PredictiveHealing::HealAhead const& plan);
void SartharionNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer);
}

#endif
