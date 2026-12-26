/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSASTATE_H
#define PLAYERBOTS_ICCSINDRAGOSASTATE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "SindragosaCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

namespace IccSindragosa
{
enum class TankRole : uint8
{
    None = 0,
    Holder = 1,
    Free = 2
};

enum class WalkKind : uint8
{
    None,
    Cold,
    Splash,
    BombHide,
    Beacon,
    BuffetHide,
    Unchained,
    Stand
};

struct TombInfo
{
    ObjectGuid guid;
    ObjectGuid prisoner;
    Position pos;
    float healthPct = 100.0f;
    uint8 tier = 2;
    bool danger = false;
    bool asphyxiating = false;
    bool skulled = false;
    bool air = false;
    uint32 seenMs = 0;
};

struct TombLedger
{
    ObjectGuid guid;
    Position pos;
    float maxHp = 0.0f;
    float hp = 0.0f;
    float floorHp = 0.0f;
    float marginHp = 0.0f;
    float due = 0.0f;
    float booked = 0.0f;
    float drain = 0.0f;
    bool aimed = false;
    std::unordered_map<ObjectGuid, float> swings;
};

struct TombTrack
{
    uint32 ms = 0;
    float hp = 0.0f;
    float rate = 0.0f;
    bool aimed = true;
    std::vector<std::pair<uint32, float>> soon;
    uint32 notedMs = 0;
    std::string noted;
};

struct MarkerInfo
{
    ObjectGuid guid;
    Position pos;
    uint32 seenMs = 0;
};

struct TombSeen
{
    uint32 ms = 0;
    bool air = false;
};

struct SgBotState
{
    WalkKind walk = WalkKind::None;
    Position walkSpot;
    bool walkParked = false;
    bool owned = false;
    bool halt = false;
    ObjectGuid tankHeal;
    Position booked;

    bool cold = false;
    bool coldHold = false;
    Position coldSpot;
    std::string coldNote = "none";
    ObjectGuid coldTomb;
    uint32 coldLeap = 0;
    float coldLeapFacing = 0.0f;
    bool coldLeapFailed = false;

    bool circleDue = false;
    bool circleTeleport = false;

    bool splash = false;
    Position splashSpot;
    uint32 splashBlockedMs = 0;

    ObjectGuid hideMarker;
    ObjectGuid hideTomb;
    Position hideSpot;
    bool hideWait = false;
    bool hidThisAir = false;
    ObjectGuid coverTomb;
    uint8 pair = 0;
    bool pairMoved = false;

    ObjectGuid buffetTomb;
    Position buffetSpot;
    Position buffetHer;
    uint32 hideTickMs = 0;
    uint32 stepMs = 0;
    ObjectGuid tickTomb;
    Position tickSpot;
    Position tickHer;
    uint32 tickSpotFor = 0;
    bool tickSpotValid = false;
    bool holderSide = false;

    bool freeWait = false;
    Position freeWaitSpot;
    Position freeWaitBeacon;
    uint32 freeWaitMs = 0;

    uint16 unchainedFor = 0;
    Position unchainedSpot;
    bool unchainedValid = false;
    bool unchainedLatch = false;
    bool unchainedHeld = false;
    bool unchainedWait = false;
    bool tailWait = false;
    bool tailDodge = false;

    bool chilled = false;
    uint32 purge = 0;
    bool purgedLast = false;
    bool dropBlock = false;
    WalkKind nitro = WalkKind::None;
};

struct CarrierSpots
{
    bool valid = false;
    IccSindragosaPhaseId phase = IccSindragosaPhaseId::Ground;
    Position anchor;
    Position ground;
    std::vector<Position> spots;
    std::vector<bool> fouled;
};

struct SgStands
{
    bool valid = false;
    Position anchor;
    Position tank;
    Position melee;
    Position flank;
    Position tomb;
    Position ground = ICC_SG_LAND;
    Position ranged;
    Position healer;
    Position holderHealer;
    Position lastRaid;
    Position lastMelee;
    Position lastCleave;
    bool cleaveValid = false;
    bool cleaveOpen = false;
    Position lastHolderHealer;
    Position farShadow;
    bool farValid = false;
    bool farSeen = false;
};

enum class HealDuty : uint8
{
    None = 0,
    Tanks = 1,
    Raid = 2
};

struct SgState
{
    uint32 pullMs = 0;

    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<TombInfo> tombs;
    std::vector<MarkerInfo> markers;
    std::unordered_map<ObjectGuid, TombSeen> tombSeen;
    std::unordered_map<ObjectGuid, uint32> markerSeen;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    uint32 lastCutMs = 0;
    IccSindragosaPhaseId phase = IccSindragosaPhaseId::Ground;
    Position anchor = ICC_SG_LAND;
    SgStands stands;

    ObjectGuid holder;
    RaidObs::ObsGuidMap<uint8> tank{"sg.tank"};
    RaidObs::ObsGuidSet brake{"sg.brake"};
    RaidObs::ObsValue<uint32> breath{"sg.breath"};
    bool breathCasting = false;
    uint32 lastBreathMs = 0;
    uint32 breathEndMs = 0;

    uint32 gripDueMs = 0;
    bool coldCasting = false;
    bool coldDone = false;
    uint32 coldEndMs = 0;
    RaidObs::ObsValue<bool> gripStop{"sg.gripstop"};
    uint32 landMs = 0;
    uint8 landings = 0;
    uint32 lastMs = 0;

    uint32 tailHitMs = 0;
    uint32 tailCastMs = 0;
    bool tailCasting = false;

    ObjectGuid swapper;
    uint32 swapBreath = 0;
    bool swapTaunted = false;
    uint32 swapTauntMs = 0;
    bool swapMissed = false;
    uint32 swappedBreath = 0;
    ObjectGuid swapHurt;

    uint32 airStartMs = 0;
    bool stationReached = false;
    bool released = false;
    std::unordered_set<ObjectGuid> airMarkers;
    uint32 lastMarkerMs = 0;
    RaidObs::ObsValue<uint32> bombs{"sg.bombs"};
    RaidObs::ObsValue<bool> tombhold{"sg.tombhold"};
    uint32 lastBlastMs = 0;
    uint32 horizonMs = 0;
    std::vector<TombLedger> ledgers;
    std::unordered_map<ObjectGuid, TombTrack> tracks;
    std::unordered_set<ObjectGuid> meleeTombs;
    std::unordered_map<ObjectGuid, uint8> tombPairs;

    RaidObs::ObsGuidMap<uint8> beacon{"sg.beacon"};
    std::unordered_map<ObjectGuid, Position> beaconSpots;
    std::vector<ObjectGuid> beaconed;
    std::vector<Position> nonCarriers;
    std::vector<std::pair<ObjectGuid, Position>> carriers;
    std::vector<ObjectGuid> unstable;

    std::unordered_map<ObjectGuid, uint16> unchained;
    std::unordered_set<ObjectGuid> unchainedNear;
    std::unordered_map<ObjectGuid, Position> unchainedParks;
    std::unordered_set<ObjectGuid> shedding;
    CarrierSpots carrierSpots;
    uint32 unchainedCastMs = 0;
    std::unordered_map<ObjectGuid, ObjectGuid> freedom;
    ObjectGuid coverBy;
    bool coverLow = false;
    ObjectGuid newestTomb;
    RaidObs::ObsGuidSet tombBreak{"sg.tombbreak"};
    RaidObs::ObsGuidSet tombHands{"sg.tombhands"};
    uint32 tombUntilMs = 0;
    uint32 tickMs = 0;
    RaidObs::ObsValue<uint32> tick{"sg.tick"};

    RaidObs::ObsGuidMap<uint8> raidCover{"sg.raidcover"};
    bool raidCoverOpen = false;
    bool raidCoverPaladin = false;
    bool raidCoverHymn = false;
    uint32 raidCoverLandMs = 0;
    uint8 lastTombs = 0;
    uint8 lastColds = 0;
    ObjectGuid spareBy;
    uint32 spareMs = 0;
    RaidObs::ObsValue<uint32> spare{"sg.spare"};

    RaidObs::ObsGuidMap<uint8> healer{"sg.healer"};
    PredictiveHealing::Prediction prediction{"sg.ahead", "sg.spike"};

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    std::unordered_map<ObjectGuid, SgBotState> bots;
};

SgState const* StateOf(PlayerbotAI* botAI, Creature** boss = nullptr);
SgState const* LiveStateOf(PlayerbotAI* botAI, Creature** boss = nullptr);
SgBotState const* BotOf(SgState const& st, Player* bot);
TombInfo const* FindTomb(SgState const& st, ObjectGuid const& guid);
TankRole RoleOf(SgState const& st, Player* bot);
bool OnFlank(SgState const& st, Player* bot);
Position const& RangedStand(SgState const& st);
Position const& HealerStand(SgState const& st);
Position const& MeleeStand(SgState const& st);
Position const& HolderHealerStand(SgState const& st);
bool ColdCoverDue(SgState const& st, Player* holder, Creature* boss, uint32 now);
bool FirstLanding(SgState const& st, uint32 now);
void NoteSgSwapTaunt(PlayerbotAI* botAI);
void NoteSgLeapFailed(PlayerbotAI* botAI);
void NoteSgHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead const& plan);
void NoteSgSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer);
void SetSgWalkBooked(PlayerbotAI* botAI, Position const& spot);
bool GetSgWalkBooked(PlayerbotAI* botAI, Position& spot);

void TickSgEncounter(PlayerbotAI* botAI);
}

#endif
