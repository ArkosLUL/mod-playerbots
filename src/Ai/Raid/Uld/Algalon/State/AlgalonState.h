/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDALGALONSTATE_H
#define PLAYERBOTS_ULDALGALONSTATE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "AlgalonCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

class Player;
class PlayerbotAI;

namespace UldAlgalon
{
// algalon.phase writes these numbers and algalon.py's PHASE_NAMES maps them back, renumber both together.
enum class AlgalonPhase : uint32
{
    Idle = 0,
    Intro = 1,
    One = 2,
    Two = 3,
    Won = 4,
};

enum class AlgalonKiteStage : uint8
{
    Stage,
    Wait,
    Cross,
    Parked,
};

struct AlgalonKite
{
    AlgalonKiteStage stage = AlgalonKiteStage::Stage;
    uint32 sinceMs = 0;
    Position spot;
    bool hasSpot = false;
    ObjectGuid looseTarget;
};

struct AlgalonDodgeGoal
{
    Position spot;
    float markerClearance = 0.0f;
    float pathClearance = 0.0f;
};

struct AlgalonScanUnit
{
    ObjectGuid guid;
    Position position;
    ObjectGuid victim;
    float healthPct = 0.0f;
    bool active = false;
    uint32 firstSeenMs = 0;
    float lossPctPerSec = ULDUAR_ALGALON_STAR_DRAIN_PCT_PER_SEC;
    bool lossMeasured = false;
    uint32 health = 0;
    uint32 pendingHp = 0;
    uint32 tickHp = 0;
    int32 nextTickMs = 0;
    bool under = false;
    uint32 underLo = 0;
    uint32 underHi = 0;
    bool underDying = false;
};

struct AlgalonEncounterState
{
    RaidObs::ObsGuidMap<uint8> slotAssignments{"algalon.slot"};
    RaidObs::ObsGuidMap<ObjectGuid> shelterAssignments{"algalon.shelter"};
    RaidObs::ObsGuidMap<ObjectGuid> kiteHoleAssignments{"algalon.kitehole"};
    RaidObs::ObsGuidMap<ObjectGuid> ownHoles{"algalon.ownhole"};

    RaidObs::ObsValue<AlgalonPhase> phase{"algalon.phase"};
    RaidObs::ObsValue<uint32> bigBang{"algalon.bigbang"};
    RaidObs::ObsValue<ObjectGuid> bigBangSoaker{"algalon.soaker"};
    RaidObs::ObsValue<ObjectGuid> bigBangBackup{"algalon.backup"};
    RaidObs::ObsValue<ObjectGuid> disperser{"algalon.disperser"};
    RaidObs::ObsValue<ObjectGuid> shadowAuraPaladin{"algalon.shadowaura"};
    RaidObs::ObsValue<ObjectGuid> fireTotemShaman{"algalon.firetotem"};
    RaidObs::ObsValue<ObjectGuid> lightJudge{"algalon.lightjudge"};
    RaidObs::ObsValue<ObjectGuid> berserkHold{"algalon.berserkhold"};
    RaidObs::ObsValue<bool> urgent{"algalon.urgent"};
    RaidObs::ObsValue<ObjectGuid> unreachable{"algalon.unreach"};
    RaidObs::ObsValue<uint32> holeCount{"algalon.holes"};
    RaidObs::ObsValue<ObjectGuid> focusStar{"algalon.focusstar"};
    RaidObs::ObsValue<ObjectGuid> finishStar{"algalon.finishstar"};
    RaidObs::ObsValue<ObjectGuid> finisher{"algalon.finisher"};
    RaidObs::ObsGuidSet finishHelp{"algalon.finishhelp"};
    RaidObs::ObsValue<ObjectGuid> pairStar{"algalon.pairstar"};
    RaidObs::ObsValue<ObjectGuid> healerFirst{"algalon.healerfirst"};
    RaidObs::ObsGuidSet starTeam{"algalon.starteam"};
    RaidObs::ObsValue<ObjectGuid> handler{"algalon.handler"};
    RaidObs::ObsGuidSet swapPair{"algalon.swappair"};
    RaidObs::ObsGuidSet tankHealers{"algalon.tankhealer"};
    RaidObs::ObsValue<uint32> tankHealerSlots{"algalon.tankhealslots"};

    ObjectGuid boss;
    bool engaged = false;
    bool engagedSeen = false;
    bool meleeReleased = false;
    uint32 introEndMs = 0;
    ObjectGuid firstHolder;
    uint32 firstHoldMs = 0;
    uint32 lastTankCallMs = 0;
    uint32 unreachableSinceMs = 0;
    bool bigBangHideCalled = false;
    bool humanSoakCalled = false;
    uint32 nextBigBangMs = 0;
    uint32 bigBangCount = 0;
    bool bigBangCasting = false;
    uint32 lastBigBangEndMs = 0;
    uint32 bigBangHitMs = 0;
    ObjectGuid lastSoaker;
    uint32 handoverNoted = 0;
    bool berserk = false;
    bool tauntsHeld = false;
    uint32 lastPunchMs = 0;
    std::unordered_set<ObjectGuid> berserkCalled;
    std::unordered_map<ObjectGuid, uint8> hidersOut;
    uint32 tankCutClaimMs = 0;
    uint32 layOnHandsClaimMs = 0;
    ObjectGuid coverStar;
    uint32 coverClaimMs = 0;
    std::unordered_map<ObjectGuid, ObjectGuid> personalStars;
    std::unordered_map<ObjectGuid, ObjectGuid> personalBlocks;
    std::unordered_map<ObjectGuid, ObjectGuid> personalBreaks;
    std::unordered_set<ObjectGuid> nitroRunners;
    std::unordered_set<ObjectGuid> fallen;
    std::unordered_set<ObjectGuid> revived;
    std::unordered_set<ObjectGuid> hideCastBreaks;
    std::unordered_set<ObjectGuid> underStars;
    uint32 underFromMs = 0;
    uint32 underToMs = 0;
    uint32 underPlanCycle = 0;
    std::unordered_set<ObjectGuid> underReleased;
    std::unordered_map<ObjectGuid, uint32> underLateMs;
    uint32 underNoSoakMs = 0;
    ObjectGuid bulkStar;
    ObjectGuid finishLatch;
    ObjectGuid finisherLatch;
    std::unordered_set<ObjectGuid> finishHelpLatch;
    bool finishPaired = false;
    ObjectGuid shelterStar;
    std::unordered_set<ObjectGuid> starTeamExtras;
    float bulkPctPerSec = 0.0f;
    uint32 bulkTeam = 0;
    uint32 bulkCycle = 0;
    float bulkCycleLostPct = 0.0f;
    uint32 bulkCycleMs = 0;
    uint32 bulkCycleTeamMs = 0;
    uint32 focusSinceMs = 0;
    ObjectGuid bulkFrom;
    uint32 bulkFromMs = 0;
    float bulkFromPct = 0.0f;
    uint32 bulkFromTeam = 0;
    uint32 bulkFromCycle = 0;
    uint32 lastSmashImpactMs = 0;

    std::vector<AlgalonScanUnit> stars;
    std::vector<AlgalonScanUnit> holes;
    std::vector<AlgalonScanUnit> constellations;
    std::vector<AlgalonScanUnit> markers;
    std::vector<AlgalonScanUnit> darkMatter;
    std::unordered_map<ObjectGuid, uint32> markerSeenMs;
    std::unordered_map<ObjectGuid, uint32> starSeenMs;
    std::unordered_map<ObjectGuid, std::vector<std::pair<uint32, float>>> starHealthLog;
    std::unordered_map<ObjectGuid, std::pair<uint32, float>> starLeft;
    float teamKillPctPerSec = 0.0f;
    uint32 teamKillTeam = 0;
    uint32 nextSmashImpactMs = 0;
    std::string lastStarWindow;
    bool focusByDeadline = false;
    bool focusByPair = false;
    bool focusByLeftover = false;
    std::unordered_map<ObjectGuid, AlgalonKite> kites;
    std::unordered_map<ObjectGuid, AlgalonDodgeGoal> dodgeGoals;
    std::unordered_set<ObjectGuid> kiteRefusedHoles;
    std::unordered_map<ObjectGuid, std::vector<uint32>> petSplashHeld;
    bool wormHolesSeen = false;

    uint32 lastStarDeathMs = 0;
    uint32 lastTickMs = 0;

    PredictiveHealing::Prediction prediction{"algalon.ahead", "algalon.spike"};
};

struct AlgalonTankCut;
struct AlgalonExplosionCover;
struct AlgalonPersonalPick;

AlgalonEncounterState const* FindState(Player* bot);
void AlgalonTickEncounterState(PlayerbotAI* botAI);
void AlgalonResetEncounterState(PlayerbotAI* botAI);

void ClaimAlgalonTankCut(Player* bot, AlgalonTankCut const& cut);
void ClaimAlgalonExplosionCover(Player* bot, AlgalonExplosionCover const& cover);
void ClaimAlgalonExplosionPersonal(Player* bot, AlgalonPersonalPick const& pick);
void DropAlgalonNitroRunner(Player* bot);
void LatchAlgalonShelter(Player* bot);
void StartAlgalonKite(Player* bot, ObjectGuid const& hole, AlgalonKite const& kite);
void NoteAlgalonKite(Player* bot, AlgalonKite const& kite);
void DropAlgalonKite(Player* bot);
void KeepAlgalonDodge(Player* bot, AlgalonDodgeGoal const& goal);
void DropAlgalonDodge(Player* bot);
void RefuseAlgalonKiteHole(Player* bot, ObjectGuid const& hole);
void AlgalonNoteHealAhead(Player* healer, PredictiveHealing::HealAhead const& plan);
void AlgalonNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer);
}

#endif
