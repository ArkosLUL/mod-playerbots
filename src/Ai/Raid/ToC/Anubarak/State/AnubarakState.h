/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKSTATE_H
#define PLAYERBOTS_TOCANUBARAKSTATE_H

#include <deque>
#include <map>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "AnubarakKitePlanner.h"
#include "AnubarakPursuit.h"
#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

class Creature;
class Player;
class PlayerbotAI;

namespace ToCAnubarak
{
enum class AnubarakPhase : uint8
{
    None = 0,
    Surface = 1,
    Submerged = 2,
    Swarm = 3
};

enum class AnubarakKiteStage : uint8
{
    None,
    Run,
    Boost,
    Immune,
    Patch
};

struct AnubarakKiteBoost
{
    uint32 spellId = 0;
    bool nitro = false;
    bool face = false;
    float facing = 0.0f;
    bool catForm = false;
    ObjectGuid target;
};

enum class AnubarakHealDuty : uint8
{
    None,
    Cold,
    Tank
};

struct SphereDuty
{
    ObjectGuid shooter;
    ObjectGuid sphere;
    char const* label = "none";
};

struct StrikeDuty
{
    ObjectGuid caster;
    ObjectGuid interrupter;
    char const* areaStun = nullptr;
    bool walk = false;
};

struct DragLegLatch
{
    bool valid = false;
    ObjectGuid tank;
    Position point;
    Position tankSpot;
    bool preStep = false;
    Position preStepSpot;
    uint32 plannedMs = 0;
    bool bossMoved = false;
    bool arrived = false;
    uint32 arrivedMs = 0;
};

struct DodgeHold
{
    Position spot;
    Position home;
    ObjectGuid kiter;
    uint32 setMs = 0;
    bool arrived = false;
};

struct ThreatCapLatch
{
    bool capped = false;
    bool memoValid = false;
    uint32 memoMs = 0;
    bool value = false;
};

struct ProtectClaim
{
    bool memoValid = false;
    uint32 memoMs = 0;
    ObjectGuid kiter;
    ObjectGuid protector;
    uint32 claimMs = 0;
    std::vector<ObjectGuid> passed;
    bool need = false;
    bool spikeInImmunityRange = false;
    bool spikeFaster = false;
    bool standReachable = false;
    bool heroic = false;
    bool selfDue = false;
};

struct EscortRead
{
    bool memoValid = false;
    uint32 memoMs = 0;
    ObjectGuid paladin;
    bool spotValid = false;
    Position spot;
    bool post = false;
    bool patchPost = false;
    bool standby = false;
};

struct FreedomRead
{
    bool memoValid = false;
    uint32 memoMs = 0;
    ObjectGuid kiter;
    ObjectGuid paladin;
};

enum class GripMode : uint8
{
    None = 0,
    Active = 1,
    Failed = 2
};

struct GripDuty
{
    ObjectGuid dk;
    ObjectGuid sphere;
    uint8 side = 0;
    Position stand;
    bool relay = false;
};

struct GripRelay
{
    ObjectGuid dk;
    Position post;
    Position from;
    uint32 landedMs = 0;
    bool closed = false;
};

struct GripCast
{
    bool valid = false;
    ObjectGuid dk;
    ObjectGuid sphere;
    uint32 castMs = 0;
    Position from;
    bool landed = false;
    float startDist = 0.0f;
    bool relayLink = false;
    ObjectGuid prevDk;
    Position prevFrom;
};

struct BurrowerExit
{
    uint8 side = 0;
    uint32 seenMs = 0;
    bool late = false;
};

struct SideNeed
{
    bool open = false;
    uint32 sinceMs = 0;
    bool gripFailed = false;
};

struct KiteStageRead
{
    bool valid = false;
    uint32 ms = 0;
    ObjectGuid kiter;
    AnubarakKiteStage stage = AnubarakKiteStage::None;
    AnubarakKiteBoost boost;
};

struct KitePlan
{
    bool valid = false;
    ObjectGuid kiter;
    uint32 judgedMs = 0;
    uint32 pickedMs = 0;
    AnubarakKitePlanner::Candidate candidate;
    AnubarakKitePlanner::Outcome outcome;
    ObjectGuid hand;
    bool handLanded = false;
    ObjectGuid patchGuid;
    Position patchPos;
    Position lastPos;
    uint32 lastPosMs = 0;
};

struct EscortPostLatch
{
    bool valid = false;
    ObjectGuid kiter;
    Position catchPoint;
    Position post;
};

struct EscortPatchLatch
{
    bool valid = false;
    ObjectGuid kiter;
    ObjectGuid patch;
    Position post;
};

enum class AnubarakNearHold : uint8
{
    None = 0,
    Meet = 1,
    Back = 2
};

struct SettleWatch
{
    uint32 sinceMs = 0;
};

struct SendStandWatch
{
    uint32 sinceMs = 0;
    Position tankAt;
};

struct SendCall
{
    bool on = false;
    bool told = false;
    uint32 toldMs = 0;
};

struct SendSide
{
    uint8 up = 0;
    uint8 need = 0;
    bool allDue = false;
};

struct MeleeStandLatch
{
    ObjectGuid burrower;
    Position at;
    Position stand;
};

struct RefillKey
{
    ObjectGuid held[2];
    uint8 homes = 0;
    bool firstPairDone = false;

    bool operator==(RefillKey const& other) const
    {
        return held[0] == other.held[0] && held[1] == other.held[1] && homes == other.homes &&
               firstPairDone == other.firstPairDone;
    }
};

struct PushSample
{
    uint32 ms = 0;
    float healthPct = 100.0f;
    float share = 0.0f;
};

struct HealOnTheWay
{
    ObjectGuid caster;
    ObjectGuid target;
};

struct RedirectRoster
{
    std::vector<ObjectGuid> hunters;
    ObjectGuid firstRogue;
};

struct AnubarakMine
{
    ThreatCapLatch threatCap;
    ThreatCapLatch sideBossCap;
    std::map<ObjectGuid, bool> burrowerCaps;
    std::map<ObjectGuid, bool> burrowerAreaCaps;
    std::optional<MeleeStandLatch> meleeStand;
    std::optional<DodgeHold> dodgeHold;
    DragLegLatch drag;
    bool dragFreeValid = false;
    uint32 dragFreeMs = 0;
    bool behindGone = false;
    bool stopFailed = false;
    uint32 stopFailedMs = 0;
};

struct AnubarakState
{
    RaidObs::ObsValue<uint32> phase{"anub.phase"};
    RaidObs::ObsValue<uint32> patches{"anub.patches"};
    RaidObs::ObsValue<uint32> flying{"anub.flying"};
    RaidObs::ObsValue<ObjectGuid> patch0{"anub.patch0"};
    RaidObs::ObsValue<ObjectGuid> patch1{"anub.patch1"};
    RaidObs::ObsValue<ObjectGuid> focus0{"anub.focus0"};
    RaidObs::ObsValue<ObjectGuid> focus1{"anub.focus1"};
    RaidObs::ObsValue<ObjectGuid> side0{"anub.side0"};
    RaidObs::ObsValue<ObjectGuid> side1{"anub.side1"};
    RaidObs::ObsValue<int> standIn{"anub.standin", -1};
    RaidObs::ObsValue<uint32> wave{"anub.wave"};
    RaidObs::ObsValue<uint32> grip{"anub.grip"};
    RaidObs::ObsGuidMap<uint32> burrowerSide{"anub.bside"};
    RaidObs::ObsGuidMap<uint32> dpsSide{"anub.dside"};
    bool dpsSideValid = false;
    uint32 dpsSideWave = 0;
    RaidObs::ObsGuidSet sideMelee{"anub.sidemelee"};
    bool sideMeleeOn[2] = {false, false};
    bool sideMeleeMemoValid = false;
    uint32 sideMeleeMemoMs = 0;

    bool engagedSeen = false;
    uint32 lastEngagedMs = 0;
    uint32 pullMs = 0;
    bool chamberTriggerSent = false;
    uint32 chamberTriggerMs = 0;
    bool swarm = false;
    uint32 swarmMs = 0;
    float swarmHpPct = 30.0f;
    std::unordered_set<ObjectGuid> swarmBurrowers;
    std::deque<std::pair<uint32, uint32>> swarmHealth;
    bool waveLeave = false;
    uint32 waveReadMs = 0;
    size_t waveAlive = 0;
    uint32 surfacedMs = 0;
    float surfacedHpPct = 100.0f;
    std::deque<PushSample> pushSamples;
    bool push = false;
    uint32 pushMs = 0;
    float pushHpPct = 100.0f;
    float pushPerS = 0.0f;
    uint32 submergedMs = 0;
    uint32 submerges = 0;
    bool submergeSpotValid = false;
    Position submergeSpot;
    bool submergeDragStarted = false;
    ObjectGuid mainTank;
    ObjectGuid sideTanks[2];
    bool humanSwapValid = false;
    uint32 humanSwapMs = 0;
    std::vector<ObjectGuid> deadSideTanks;
    ObjectGuid kiter;
    ObjectGuid kitePatchKiter;

    std::unordered_map<ObjectGuid, BurrowerExit> exits;
    bool waveSeen = false;
    uint32 lastWaveMs = 0;
    RaidObs::ObsGuidSet lateLeft{"anub.lateleft"};

    std::unordered_map<ObjectGuid, SettleWatch> settles;

    bool nearValid = false;
    ObjectGuid nearPatches[2];
    Position nearMeet[2];
    Position nearBack[2];
    uint32 nearTouchMs[2] = {0, 0};
    RaidObs::ObsValue<uint32> near0{"anub.near0"};
    RaidObs::ObsValue<uint32> near1{"anub.near1"};
    RaidObs::ObsValue<uint32> together{"anub.together"};
    std::vector<AnubarakPursuit::AreaAim> waveAims;

    RaidObs::ObsValue<uint32> sending{"anub.sending"};
    uint32 sendFromMs = 0;
    uint32 sendTrackMs = 0;
    RaidObs::ObsGuidSet sent{"anub.sent"};
    std::unordered_set<ObjectGuid> sendMet;
    std::unordered_map<ObjectGuid, uint32> sendUnder;
    std::unordered_map<ObjectGuid, uint32> sendBelow;
    std::unordered_map<ObjectGuid, SendStandWatch> sendStands;
    RaidObs::ObsGuidSet sendFrost{"anub.sendfrost"};
    SendCall sendCalls[2];
    uint32 waveCount[2] = {0, 0};
    SendSide sendSides[2];
    RaidObs::ObsValue<ObjectGuid> send0{"anub.send0"};
    RaidObs::ObsValue<ObjectGuid> send1{"anub.send1"};
    std::vector<ObjectGuid> sendOrder;
    std::vector<ObjectGuid> sendShooters;
    bool sendHoldValid[2] = {false, false};
    bool sendHoldTried = false;
    uint32 sendHoldMs = 0;
    Position sendHoldPatch[2];
    RaidObs::ObsValue<Position> sendHold0{"anub.sendhold0"};
    RaidObs::ObsValue<Position> sendHold1{"anub.sendhold1"};
    bool sendMeetValid[2] = {false, false};
    RaidObs::ObsValue<Position> sendMeet0{"anub.sendmeet0"};
    RaidObs::ObsValue<Position> sendMeet1{"anub.sendmeet1"};

    bool kiteBudgetSet = false;
    uint32 kiteBudgetFlying = 0;
    uint32 kiteLeftover = 0;
    std::unordered_set<ObjectGuid> kitePatchesSeen;
    std::unordered_set<ObjectGuid> kitePatchesLanded;
    uint32 kitePatchesSpent = 0;
    bool tankPatchSeen[2] = {false, false};
    Position tankPatchPos[2];
    KiteStageRead kiteStage;
    KitePlan kitePlan;
    EscortPostLatch escortPost;
    EscortPatchLatch escortPatch;
    ObjectGuid standby;
    ObjectGuid standbyKiter;
    bool submergePosValid = false;
    Position submergePos;

    SideNeed needs[2];
    bool gripUsed = false;
    GripCast grips[2];
    GripRelay relays[2];
    std::vector<GripDuty> gripDuties;
    std::unordered_map<ObjectGuid, uint8> grippedFor;
    std::unordered_set<ObjectGuid> farGripped;

    std::unordered_map<ObjectGuid, uint8> sphereHomes;
    bool firstPairDone = false;
    bool refillKeyValid = false;
    RefillKey refillKey;
    bool refillValid[2] = {false, false};
    Position refill[2];
    RaidObs::ObsValue<Position> spot0{"anub.spot0"};
    RaidObs::ObsValue<Position> spot1{"anub.spot1"};

    bool raidPointValid = false;
    Position raidPointAnchor;
    Position raidPoint;
    bool raidPointHeld = false;
    uint32 raidPointHeldMs = 0;

    bool phaseMemoValid = false;
    uint32 phaseMemoMs = 0;
    AnubarakPhase phaseValue = AnubarakPhase::None;

    bool sweepMemoValid = false;
    uint32 sweepMemoMs = 0;
    std::vector<ObjectGuid> spheres;
    std::vector<ObjectGuid> burrowers;
    std::vector<ObjectGuid> scarabs;
    ObjectGuid spikeGuid;

    bool dutyMemoValid = false;
    uint32 dutyMemoMs = 0;
    ObjectGuid dutyGroup;
    std::vector<SphereDuty> duties;

    bool strikeMemoValid = false;
    uint32 strikeMemoMs = 0;
    ObjectGuid strikeGroup;
    std::vector<StrikeDuty> strikes;

    bool bossStillValid = false;
    uint32 bossStillMs = 0;
    Position bossStillPos;
    float submergeSpotClearance = 0.0f;

    std::unordered_map<ObjectGuid, AnubarakMine> mine;
    bool behindSet = false;
    uint32 behindTriedMs = 0;
    std::map<ObjectGuid, Position> behindStands;
    RaidObs::ObsGuidMap<AnubarakHealDuty> healDuty{"anub.healduty"};
    RaidObs::ObsGuidMap<ObjectGuid> coldOf{"anub.coldheal"};
    std::vector<ObjectGuid> coldAtRisk;
    bool healDutySet = false;
    bool coldMemoValid = false;
    uint32 coldMemoMs = 0;
    uint32 coldHealersAlive = 0;
    uint32 tankHealersAlive = 0;
    ProtectClaim protect;
    EscortRead escort;
    FreedomRead freedom;
    ObjectGuid lightJudge;
    bool lightDue = false;
    bool lightMemoValid = false;
    uint32 lightMemoMs = 0;
    PredictiveHealing::Prediction prediction{"anub.ahead", "anub.spike"};
};

AnubarakState const* StateOf(PlayerbotAI* botAI);
AnubarakState const* LatchesOf(Player* player);
AnubarakState const* SweepOf(Player* bot);
AnubarakMine* Mine(Player* self);
AnubarakMine const* MineOf(Player* self);
void SetAnubarakDodgeHold(Player* bot, Position const& spot);
bool ClaimAnubarakChamberTrigger(Player* bot);
void ClearAnubarakDrag(Player* bot);
void NoteAnubarakStopFailed(Player* bot, char const* spell);
void TrackAnubarakGripCast(Player* bot, Creature* sphere, uint8 side);
void NoteAnubarakHealAhead(Player* bot, PredictiveHealing::HealAhead const& plan);
void NoteAnubarakSpikeHeal(Player* bot, PredictiveHealing::SpikeAnswer const& answer);
void TickAnubarak(PlayerbotAI* botAI);
}

#endif
