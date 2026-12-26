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
struct MsMemo
{
    bool valid = false;
    uint32 ms = 0;

    bool Holds(uint32 now) const { return valid && ms == now; }
    bool Begin(uint32 now)
    {
        if (Holds(now))
            return false;

        valid = true;
        ms = now;
        return true;
    }
};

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
    MsMemo memo;
    bool value = false;
};

struct ProtectClaim
{
    MsMemo memo;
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
    MsMemo memo;
    ObjectGuid paladin;
    bool spotValid = false;
    Position spot;
    bool post = false;
    bool patchPost = false;
    bool standby = false;
};

struct FreedomRead
{
    MsMemo memo;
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
    uint32 bubbleSpell = 0;
    uint32 bubbleMs = 0;
};

struct AnubarakPull
{
    bool dpsSideValid = false;
    bool sideMeleeOn[2] = {false, false};
    MsMemo sideMeleeMemo;

    bool swarm = false;
    std::unordered_set<ObjectGuid> swarmBurrowers;
    std::deque<std::pair<uint32, uint32>> swarmHealth;
    bool waveLeave = false;
    uint32 waveReadMs = 0;
    size_t waveAlive = 0;
    std::deque<PushSample> pushSamples;
    bool push = false;
    uint32 submerges = 0;
    bool submergeSpotValid = false;
    bool submergeDragStarted = false;
    bool submergePosValid = false;
    ObjectGuid mainTank;
    ObjectGuid sideTanks[2];
    bool humanSwapValid = false;
    std::vector<ObjectGuid> deadSideTanks;

    std::unordered_map<ObjectGuid, BurrowerExit> exits;
    bool waveSeen = false;
    uint32 waveCount[2] = {0, 0};
    std::unordered_map<ObjectGuid, SettleWatch> settles;

    bool nearValid = false;
    ObjectGuid nearPatches[2];
    uint32 nearTouchMs[2] = {0, 0};
    std::vector<AnubarakPursuit::AreaAim> waveAims;

    uint32 sendTrackMs = 0;
    std::unordered_set<ObjectGuid> sendMet;
    std::unordered_map<ObjectGuid, uint32> sendUnder;
    std::unordered_map<ObjectGuid, uint32> sendBelow;
    std::unordered_map<ObjectGuid, SendStandWatch> sendStands;
    SendCall sendCalls[2];
    SendSide sendSides[2];
    std::vector<ObjectGuid> sendOrder;
    std::vector<ObjectGuid> sendShooters;
    bool sendHoldValid[2] = {false, false};
    bool sendHoldTried = false;
    bool sendMeetValid[2] = {false, false};

    bool kiteBudgetSet = false;
    uint32 kiteBudgetFlying = 0;
    uint32 kiteLeftover = 0;
    std::unordered_set<ObjectGuid> kitePatchesSeen;
    uint32 kitePatchesSpent = 0;
    bool tankPatchSeen[2] = {false, false};
    ObjectGuid kitePatchKiter;
    KiteStageRead kiteStage;
    KitePlan kitePlan;
    EscortPostLatch escortPost;
    EscortPatchLatch escortPatch;
    ObjectGuid standby;
    ObjectGuid standbyKiter;
    ProtectClaim protect;
    EscortRead escort;
    FreedomRead freedom;

    SideNeed needs[2];
    bool gripUsed = false;
    GripCast grips[2];
    std::vector<GripDuty> gripDuties;
    std::unordered_map<ObjectGuid, uint8> grippedFor;
    std::unordered_set<ObjectGuid> farGripped;
    std::unordered_map<ObjectGuid, uint8> sphereHomes;
    bool firstPairDone = false;
    bool refillKeyValid = false;
    bool refillValid[2] = {false, false};
    MsMemo dutyMemo;
    std::vector<SphereDuty> duties;
    MsMemo strikeMemo;

    bool raidPointValid = false;
    bool raidPointHeld = false;
    MsMemo phaseMemo;
    AnubarakPhase phaseValue = AnubarakPhase::None;
    bool bossStillValid = false;

    std::unordered_map<ObjectGuid, AnubarakMine> mine;
    bool behindSet = false;
    std::map<ObjectGuid, Position> behindStands;
    std::vector<ObjectGuid> coldAtRisk;
    bool healDutySet = false;
    MsMemo coldMemo;
    ObjectGuid lightJudge;
    bool lightDue = false;
    MsMemo lightMemo;
};

struct AnubarakState : AnubarakPull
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
    uint32 dpsSideWave = 0;
    RaidObs::ObsGuidSet sideMelee{"anub.sidemelee"};

    bool engagedSeen = false;
    uint32 lastEngagedMs = 0;
    uint32 pullMs = 0;
    bool chamberTriggerSent = false;
    uint32 chamberTriggerMs = 0;
    uint32 swarmMs = 0;
    float swarmHpPct = 30.0f;
    uint32 surfacedMs = 0;
    float surfacedHpPct = 100.0f;
    uint32 pushMs = 0;
    float pushHpPct = 100.0f;
    float pushPerS = 0.0f;
    uint32 submergedMs = 0;
    Position submergeSpot;
    uint32 humanSwapMs = 0;
    ObjectGuid kiter;

    uint32 lastWaveMs = 0;
    RaidObs::ObsGuidSet lateLeft{"anub.lateleft"};

    Position nearMeet[2];
    Position nearBack[2];
    RaidObs::ObsValue<uint32> near0{"anub.near0"};
    RaidObs::ObsValue<uint32> near1{"anub.near1"};
    RaidObs::ObsValue<uint32> together{"anub.together"};

    RaidObs::ObsValue<uint32> sending{"anub.sending"};
    uint32 sendFromMs = 0;
    RaidObs::ObsGuidSet sent{"anub.sent"};
    RaidObs::ObsGuidSet sendFrost{"anub.sendfrost"};
    RaidObs::ObsValue<ObjectGuid> send0{"anub.send0"};
    RaidObs::ObsValue<ObjectGuid> send1{"anub.send1"};
    uint32 sendHoldMs = 0;
    Position sendHoldPatch[2];
    RaidObs::ObsValue<Position> sendHold0{"anub.sendhold0"};
    RaidObs::ObsValue<Position> sendHold1{"anub.sendhold1"};
    RaidObs::ObsValue<Position> sendMeet0{"anub.sendmeet0"};
    RaidObs::ObsValue<Position> sendMeet1{"anub.sendmeet1"};

    std::unordered_set<ObjectGuid> kitePatchesLanded;
    Position tankPatchPos[2];
    Position submergePos;

    GripRelay relays[2];

    RefillKey refillKey;
    Position refill[2];
    RaidObs::ObsValue<Position> spot0{"anub.spot0"};
    RaidObs::ObsValue<Position> spot1{"anub.spot1"};

    Position raidPointAnchor;
    Position raidPoint;
    uint32 raidPointHeldMs = 0;

    MsMemo sweepMemo;
    std::vector<ObjectGuid> spheres;
    std::vector<ObjectGuid> burrowers;
    std::vector<ObjectGuid> scarabs;
    ObjectGuid spikeGuid;

    ObjectGuid dutyGroup;
    ObjectGuid strikeGroup;
    std::vector<StrikeDuty> strikes;

    uint32 bossStillMs = 0;
    Position bossStillPos;
    float submergeSpotClearance = 0.0f;

    uint32 behindTriedMs = 0;
    RaidObs::ObsGuidMap<AnubarakHealDuty> healDuty{"anub.healduty"};
    RaidObs::ObsGuidMap<ObjectGuid> coldOf{"anub.coldheal"};
    uint32 coldHealersAlive = 0;
    uint32 tankHealersAlive = 0;
    PredictiveHealing::Prediction prediction{"anub.ahead", "anub.spike"};

    ObjectGuid const& Patch(uint8 side) const { return (side == 0 ? patch0 : patch1).Get(); }
    ObjectGuid const& Focus(uint8 side) const { return (side == 0 ? focus0 : focus1).Get(); }
    Position const& Spot(uint8 side) const { return (side == 0 ? spot0 : spot1).Get(); }
    Position const& SendHold(uint8 side) const { return (side == 0 ? sendHold0 : sendHold1).Get(); }
    Position const& SendMeet(uint8 side) const { return (side == 0 ? sendMeet0 : sendMeet1).Get(); }
};

AnubarakState const* StateOf(Player* bot);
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
