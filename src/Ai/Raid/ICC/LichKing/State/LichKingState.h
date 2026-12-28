/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSTATE_H
#define PLAYERBOTS_ICCLICHKINGSTATE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "LichKingCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"

namespace IccLichKing
{
enum class WalkKind : uint8
{
    None,
    Quake,
    Trap,
    Plague,
    Boundary,
    Reach,
    Stand
};

enum class StandKind : uint8
{
    None,
    Opening,
    Holder,
    AddTank,
    Ranged,
    Winter,
    Spirit
};

enum class PlagueMode : uint8
{
    None,
    Walk,
    Delivered,
    Isolate
};

enum class CureRule : uint8
{
    None,
    Delivered,
    AddTank,
    Isolated,
    Emergency
};

struct AddInfo
{
    ObjectGuid guid;
    uint32 entry = 0;
    Position pos;
    float healthPct = 100.0f;
    bool emerged = false;
    uint32 seenMs = 0;
    bool inCombat = false;
    ObjectGuid victim;
    bool held = false;
    bool settled = false;
    bool firm = false;
    bool enraged = false;
    bool enraging = false;
    bool shocking = false;
    int32 castLeftMs = 0;
    bool frenzied = false;
    bool plagued = false;
};

struct SpiritInfo
{
    ObjectGuid guid;
    Position pos;
    float healthPct = 100.0f;
    bool rooted = false;
    bool passive = false;
    bool inCombat = false;
    ObjectGuid victim;
    bool settled = false;
    uint32 seenMs = 0;
    ObjectGuid hates;
};

struct TankHold
{
    ObjectGuid tank;
    uint32 sinceMs = 0;
};

struct SphereInfo
{
    ObjectGuid guid;
    Position pos;
    bool inCombat = false;
    ObjectGuid victim;
    float toVictim = 1000.0f;
};

struct TrapInfo
{
    ObjectGuid guid;
    Position pos;
    uint32 seenMs = 0;
};

struct RedirectDuty
{
    ObjectGuid unit;
    ObjectGuid tank;
};

struct TauntDuty
{
    char const* rule = nullptr;
    ObjectGuid unit;
    bool aoe = false;
};

struct CureDuty
{
    ObjectGuid carrier;
    CureRule rule = CureRule::None;
};

struct PickupDuty
{
    char const* rule = nullptr;
    uint32 spell = 0;
    ObjectGuid unit;
    Position spot;
    bool ground = false;
    bool walk = false;
};

enum class LkMoment : uint8
{
    None,
    Strike,
    Haste,
    Landing,
    Low,
    Weak
};

constexpr size_t LK_MOMENTS = static_cast<size_t>(LkMoment::Weak) + 1;

struct TankSave
{
    ObjectGuid by;
    uint32 spell = 0;
    uint32 sinceMs = 0;
    LkMoment moment = LkMoment::None;
};

struct MomentSave
{
    ObjectGuid tank;
    uint32 atMs = 0;
};

enum class RingLine : uint8
{
    Outer,
    Middle,
    Inner
};

constexpr uint8 RING_LINES = 3;

struct RingPlace
{
    uint8 stop = 0;
    Position at;
    Position from;
    bool slid = false;
    uint32 stepMs = 0;
    ObjectGuid stepFor;
};

struct WinterSlot
{
    uint8 group = 0;
    uint8 seat = 0;
    bool guard = false;
};

constexpr size_t WINTER_GROUPS = 3;

struct WayOut
{
    bool sided = false;
    uint32 sideFor = 0;
    uint32 leftMs = 0;
    bool groups[WINTER_GROUPS] = {};
    ObjectGuid tank;
    ObjectGuid healer;
    uint8 gap = 0;
    uint32 routeMs = 0;
    bool through = false;
    Position via;
    float yards = 0.0f;
};

struct LkBotState
{
    WalkKind walk = WalkKind::None;
    Position walkSpot;
    bool walkParked = false;
    bool owned = false;

    StandKind stand = StandKind::None;
    Position standWanted;
    Position standSpot;
    bool standHeld = false;
    uint32 standSinceMs = 0;
    bool standResting = false;
    bool standReach = false;
    uint32 standRestMs = 0;
    uint32 standBlockedMs = 0;
    bool standDetour = false;
    std::string standNote = "none";

    bool trap = false;
    bool trapStep = false;
    ObjectGuid trapGuid;
    Position trapSpot;
    uint32 trapBlockedMs = 0;

    bool reach = false;
    bool reachValid = false;
    bool reachDetour = false;
    ObjectGuid reachTrap;
    ObjectGuid reachPick;
    Position reachBasis;
    Position reachSpot;
    uint32 reachBlockedMs = 0;

    bool boundary = false;
    bool boundaryCone = false;
    bool boundaryFront = false;
    bool boundaryBlind = false;
    ObjectGuid boundaryAdd;
    Position boundarySpot;

    bool coverValid = false;
    ObjectGuid coverAdd;
    Position coverSpot;
    uint32 coverBlockedMs = 0;

    ObjectGuid fetchAdd;
    ObjectGuid addReachFor;
    Position addReachSpot;

    uint32 waitLeftMs = 0;
    uint32 healWaitFor = 0;
    Position healWaitSpot;

    PlagueMode plague = PlagueMode::None;
    ObjectGuid plagueAdd;
    ObjectGuid plagueJump;
    Position plagueBasis;
    Position plagueSpot;
    bool plagueValid = false;
    bool plagueDetour = false;
    bool plagueNoPile = false;
    bool plagueFar = false;
    uint32 plagueBlockedMs = 0;
    uint32 plagueRepickMs = 0;

    bool quake = false;
    bool quakeLeft = false;
    bool quakeStop = false;
    Position quakeSpot;
    char const* quakeNote = "quake";
    bool shockStop = false;

    ObjectGuid sphereFor;
    Position sphereSpot;
    bool pileHome = false;

    std::unordered_set<ObjectGuid> brakedAdds;
};

struct LkState
{
    uint32 pullMs = 0;
    uint32 paceMs = 0;
    float pacePct = 100.0f;

    bool lustJudged = false;
    bool lustForWave = false;
    bool lustSpent = false;
    uint32 lustAtMs = 0;
    RaidObs::ObsValue<uint8> lust{"lk.lustplace"};
    RaidObs::ObsValue<ObjectGuid> lustBy{"lk.lustby"};

    uint32 scanMs = 0;
    bool scanned = false;
    std::vector<AddInfo> adds;
    std::unordered_map<ObjectGuid, uint32> addSeen;
    std::unordered_set<ObjectGuid> heldAdds;
    std::unordered_map<ObjectGuid, uint32> addTanked;
    std::unordered_map<ObjectGuid, TankHold> addHolds;
    std::unordered_map<ObjectGuid, ObjectGuid> tankHealerOf;
    uint32 shamblingMs = 0;
    uint8 shamblings = 0;
    RaidObs::ObsValue<ObjectGuid> help{"lk.help"};
    std::vector<SpiritInfo> spirits;
    std::unordered_map<ObjectGuid, TankHold> spiritHolds;
    std::unordered_map<ObjectGuid, uint32> spiritSeen;
    uint32 spiritMs = 0;
    std::unordered_map<ObjectGuid, uint32> shriekMs;
    std::vector<SphereInfo> spheres;
    std::vector<TrapInfo> traps;

    uint32 dutyMs = 0;
    bool dutiesRan = false;
    IccLichKingPhaseId phase = IccLichKingPhaseId::One;
    bool reachedThree = false;
    uint8 winters = 0;
    uint32 winterMs = 0;
    bool heroic = false;
    bool ringStandable = true;
    bool quake = false;
    uint32 quakeMs = 0;
    bool quakeSecond = false;
    RaidObs::ObsValue<uint16> winterDeg{"lk.winterdeg"};
    uint32 reaperMs = 0;
    bool reaperOn = false;

    ObjectGuid holder;
    ObjectGuid freeTank;
    ObjectGuid lostTank;
    ObjectGuid ghoulTank;
    RaidObs::ObsGuidMap<uint8> tank{"lk.tank"};
    RaidObs::ObsGuidSet brake{"lk.brake"};
    RaidObs::ObsGuidSet addBrake{"lk.addbrake"};
    RaidObs::ObsGuidSet spiritBrake{"lk.spiritbrake"};
    RaidObs::ObsGuidSet spiritWait{"lk.spiritwait"};
    std::unordered_map<ObjectGuid, TauntDuty> taunts;
    std::unordered_map<ObjectGuid, PickupDuty> pickups;
    std::vector<ObjectGuid> spiritTanks;
    std::unordered_map<ObjectGuid, ObjectGuid> spiritTank;
    std::unordered_map<ObjectGuid, uint8> winterGap;
    std::unordered_map<ObjectGuid, RedirectDuty> redirects;
    std::unordered_map<ObjectGuid, uint32> redirected;

    std::unordered_set<ObjectGuid> carriers;
    std::unordered_map<ObjectGuid, CureDuty> cures;
    std::unordered_map<ObjectGuid, ObjectGuid> tranq;
    std::unordered_map<ObjectGuid, ObjectGuid> addHunter;
    RaidObs::ObsGuidMap<ObjectGuid> stun{"lk.stun"};
    std::unordered_map<ObjectGuid, uint32> stunSince;
    std::unordered_map<ObjectGuid, uint32> stunTried;
    RaidObs::ObsValue<ObjectGuid> stunKeeper{"lk.stunkeep"};
    std::unordered_map<ObjectGuid, ObjectGuid> silence;
    RaidObs::ObsGuidMap<ObjectGuid> external{"lk.external"};

    RaidObs::ObsValue<ObjectGuid> stepFor{"lk.stepfor"};
    RaidObs::ObsValue<uint8> steps[RING_LINES]{RaidObs::ObsValue<uint8>("lk.outerstep"),
                                            RaidObs::ObsValue<uint8>("lk.middlestep"),
                                            RaidObs::ObsValue<uint8>("lk.innerstep")};
    RingPlace ring[RING_LINES];
    RaidObs::ObsValue<Position> outerAt{"lk.outer"};
    RaidObs::ObsValue<Position> middleAt{"lk.middle"};
    RaidObs::ObsValue<Position> innerAt{"lk.inner"};
    float away = 0.0f;
    bool himSettled = false;
    bool holderWalks = false;
    std::unordered_set<ObjectGuid> trapSeen;
    std::unordered_map<ObjectGuid, uint8> campSeat;
    IccLichKingPhaseId winterOf = IccLichKingPhaseId::One;
    std::unordered_map<ObjectGuid, WinterSlot> winterSlots;
    WayOut out;

    PredictiveHealing::Prediction prediction{"lk.ahead", "lk.spike"};
    std::unordered_map<ObjectGuid, TankSave> saves;
    std::unordered_map<ObjectGuid, uint32> savedMs;
    std::unordered_map<ObjectGuid, uint32> saveMissedMs;
    MomentSave momentSaves[LK_MOMENTS];

    uint32 humanCallMs = 0;
    bool humanCallRan = false;

    uint32 infestMs = 0;
    bool infestCasting = false;
    RaidObs::ObsValue<uint8> infest{"lk.infest"};
    uint32 infestLandMs = 0;
    RaidObs::ObsGuidMap<ObjectGuid> infestHot{"lk.hot"};
    RaidObs::ObsGuidMap<ObjectGuid> infestLift{"lk.lift"};
    bool infested = false;
    RaidObs::ObsValue<uint8> infestStop{"lk.infeststop"};
    uint32 infestStopMs = 0;
    bool infestStopDone = false;
    uint32 returnMs = 0;
    uint32 harvestMs = 0;
    bool harvestCasting = false;
    ObjectGuid drained;
    ObjectGuid harvestVictim;
    RaidObs::ObsGuidSet drainHealers{"lk.drainheal"};
    RaidObs::ObsValue<ObjectGuid> drainSaver{"lk.drainsave"};
    uint32 drainSpell = 0;
    uint32 fmLandMs = 0;
    bool fmInside = false;
    uint32 coverFor = 0;
    uint32 coverLandMs = 0;
    bool coverInFm = false;
    bool coverHeals = false;
    uint8 coverNext = 0;
    RaidObs::ObsGuidMap<uint8> cover{"lk.cover"};
    RaidObs::ObsGuidMap<uint8> healer{"lk.healer"};
    RaidObs::ObsGuidSet healsAhead{"lk.healsahead"};

    std::unordered_set<ObjectGuid> wentIn;
    std::unordered_set<ObjectGuid> swordDead;
    std::unordered_map<ObjectGuid, uint32> risen;
    RaidObs::ObsGuidMap<ObjectGuid> raise{"lk.raise"};
    RaidObs::ObsValue<uint8> rebirths{"lk.rebirths"};

    std::unordered_map<ObjectGuid, LkBotState> bots;
};

enum class LateWalkKind : uint8
{
    None,
    DefileRun,
    DefileClear,
    DefileSpread,
    Edge,
    Puddle,
    Soak,
    Trap,
    FrostmourneLead,
    FrostmourneFollow,
    Stack,
    Round,
    Ledge,
};

struct ValkyrInfo
{
    ObjectGuid guid;
    Position pos;
    bool free = false;
    bool coming = false;
    bool carrier = false;
    bool siphoner = false;
    float healthPct = 100.0f;
};

struct PuddleInfo
{
    ObjectGuid guid;
    Position pos;
    float radius = 0.0f;
};

struct LateSpiritInfo
{
    ObjectGuid guid;
    Position pos;
    bool woken = false;
    ObjectGuid victim = ObjectGuid::Empty;
};

struct LateBombInfo
{
    ObjectGuid guid;
    Position pos;
    uint32 burstMs = 0;
};

struct ControlCast
{
    ObjectGuid by;
    uint32 castMs = 0;
    uint32 castTimeMs = 0;
};

struct LateBot
{
    IccLichKingPhaseId phase = IccLichKingPhaseId::One;

    LateWalkKind walk = LateWalkKind::None;
    Position walkSpot;
    bool walkParked = false;
    bool owned = false;
    bool reachHeld = false;
    bool healHeld = false;
    bool sphereHeld = false;

    uint32 defileFor = 0;
    bool defileValid = false;
    bool defileSpread = false;
    Position defileSpot;
    uint32 defileBlockedMs = 0;

    ObjectGuid puddle;
    bool puddleValid = false;
    Position puddleSpot;
    uint32 puddleBlockedMs = 0;

    ObjectGuid chase;
    bool roundValid = false;
    Position roundStep;
    bool ledge = false;
    Position ledgeSpot;
    Position ledgeStep;

    bool trapDue = false;
    bool meets = false;
    uint32 meetMs = 0;
    Position meetSpot;
    uint32 viaDone = 0;

    bool follow = false;
    ObjectGuid edgeFor;
    bool edge = false;
    bool edgeValid = false;
    Position edgeSpot;
    Position edgeHome;
    uint32 edgeBackMs = 0;
    uint32 edgeCast = 0;
    bool circle = false;

    ObjectGuid controlTarget;
    uint32 controlSpell = 0;
    bool controlStun = false;

    LkHarvestDuty harvest = LkHarvestDuty::None;
    ObjectGuid harvestTarget;
    std::string harvestSpell;
    uint32 harvestStun = 0;
    bool terenasLow = true;
};

struct LateState
{
    uint32 platformScanMs = 0;
    bool platformScanned = false;
    std::vector<ValkyrInfo> valkyrs;
    std::vector<PuddleInfo> puddles;
    std::vector<LateSpiritInfo> viles;

    uint32 fmScanMs = 0;
    bool fmScanned = false;
    std::vector<LateBombInfo> bombs;
    std::vector<LateSpiritInfo> wicked;
    ObjectGuid warden;
    ObjectGuid terenas;
    uint8 ripScans = 0;

    uint32 platformDutyMs = 0;
    bool platformDutiesRan = false;
    uint32 fmDutyMs = 0;
    bool fmDutiesRan = false;

    ObjectGuid holder;
    ObjectGuid freeTank;

    uint8 homeFor = 0;
    Position home;
    Position camp;
    Position campOut;
    bool middle = false;
    uint8 frameFor = 0;
    float frame = 0.0f;
    Position anchor;
    Position holderSpot;
    Position freeSpot;
    Position leftoverSpot;
    bool leftover = false;
    Position campLeftoverSpot;
    bool campLeftover = false;
    bool loose = false;
    Position stackCentre;
    bool stackValid = false;
    std::vector<Position> nodes;
    std::vector<Position> campNodes;
    std::vector<Position> farNodes;
    std::unordered_map<ObjectGuid, size_t> node;

    RaidObs::ObsValue<uint8> side{"lk.side"};
    uint8 oldSide = 0;
    bool vileCasting = false;
    bool crossDue = false;
    bool crossBack = false;
    bool crossed = false;
    uint32 vileCastMs = 0;
    uint32 crossViaFor = 0;
    Position crossVia;

    uint32 defileCastMs = 0;
    ObjectGuid defileTarget;
    uint32 defileDueMs = 0;
    bool defileActive = false;
    bool defileRunValid = false;
    Position defileRunSpot;
    Position defileCamp;
    uint32 quakeMs = 0;
    uint32 valkyrDueMs = 0;
    bool spreading = false;
    std::unordered_map<ObjectGuid, Position> spreadSpots;

    RaidObs::ObsValue<ObjectGuid> focus{"lk.focus"};
    ObjectGuid early;
    std::unordered_set<ObjectGuid> alone;
    bool push = false;
    uint32 paceMs = 0;
    float paceHealthPct = 0.0f;
    float paceLostPct = 0.0f;
    uint32 paceDealerMs = 0;
    std::unordered_map<ObjectGuid, uint32> carriedMs;
    std::unordered_map<ObjectGuid, ControlCast> stunCast;
    std::unordered_map<ObjectGuid, ControlCast> slowCast;
    std::unordered_map<ObjectGuid, ObjectGuid> hammerer;
    std::unordered_map<ObjectGuid, ObjectGuid> stunner;
    std::unordered_map<ObjectGuid, ObjectGuid> slower;
    std::unordered_map<ObjectGuid, ObjectGuid> inferno;
    std::unordered_map<ObjectGuid, std::vector<ObjectGuid>> areaStun;
    std::unordered_set<ObjectGuid> valkyrSeen;
    uint8 valkyrWave = 0;
    uint32 valkyrWaveMs = 0;
    uint8 infernoWave = 0;
    std::unordered_set<ObjectGuid> hammered;
    std::unordered_map<ObjectGuid, uint32> siphonTaunted;

    bool wave = false;
    uint32 waveMs = 0;
    ObjectGuid soaker;
    ObjectGuid trapper;
    bool trapDropped = false;
    ObjectGuid sacrificer;
    bool sacrificed = false;
    bool soakValid = false;
    Position soakSpot;
    Position trapSpot;

    ObjectGuid leader;
    bool leaderLatched = false;
    Position leaderPos;
    bool dodging = false;
    Position dodgeSpot;

    std::unordered_map<ObjectGuid, LateBot> bots;
};

LkState const* LkStateOf(Player* bot);
LkState const* StateOf(PlayerbotAI* botAI, Creature** boss = nullptr);
LkState const* LiveStateOf(PlayerbotAI* botAI, Creature** boss = nullptr);
LkBotState const* BotOf(LkState const& st, Player* bot);
LateState const* LateStateIn(uint32 instanceId);
LateState const* LateStateOf(PlayerbotAI* botAI);
LateState const* LiveLateStateOf(PlayerbotAI* botAI, Creature** boss = nullptr);
LateBot const* BotOf(LateState const& st, Player* bot);

void NoteLkAheadCast(PlayerbotAI* botAI, PredictiveHealing::HealAhead const& plan);
void NoteLkSpikeCast(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer);
void NoteLkTrapDropped(PlayerbotAI* botAI);
void NoteLkSacrificed(PlayerbotAI* botAI);
void NoteLkEdgeCast(PlayerbotAI* botAI);
void NoteLkSiphonTaunt(PlayerbotAI* botAI, Unit* valkyr);
void NoteLkValkyrControl(PlayerbotAI* botAI, Unit* valkyr, bool stun, uint32 spellId);

void TickLkEncounter(PlayerbotAI* botAI);
void TickLkLate(PlayerbotAI* botAI);
void ResetLkEncounter(PlayerbotAI* botAI);
}

#endif
