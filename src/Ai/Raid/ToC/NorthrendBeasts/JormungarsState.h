/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSSTATE_H
#define PLAYERBOTS_TOCJORMUNGARSSTATE_H

#include <array>
#include <unordered_map>
#include <vector>

#include "JormungarsCommon.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "ToCSharedHelpers.h"

namespace ToCNorthrendBeasts
{
enum class WormForm : uint8
{
    None = 0,
    DreadscaleMobile = 1,
    AcidmawMobile = 2,
    Submerged = 3,
    LoneDreadscale = 4,
    LoneAcidmaw = 5,
};

enum class WormRole : uint8
{
    Tank,
    Heal,
    Ranged,
    Melee
};

// order is the rule priority: FirstFailedRule compares these, the first rule a spot fails wins
enum class WormMoveReason : uint8
{
    None,
    Cure,
    Run,
    Pool,
    Spray,
    Bile,
    Sweep,
    Clump,
    Spew,
    Spread,
    Melee,
    Reach
};

enum class WormSpotTier : uint8
{
    Stand,
    Full,
    Pair,
    NoSpread,
    Partner,
    Direct,
    Detour,
    Partial,
    Escape,
    Loose,
    Cross
};

struct WormHoldView
{
    Position spot;
    WormMoveReason reason = WormMoveReason::None;
    WormSpotTier tier = WormSpotTier::Full;
    uint32 issuedMs = 0;
    bool parked = false;
};

struct WormRead
{
    ObjectGuid guid;
    Position pos;
    bool submerged = false;
    bool mobile = false;
    bool spewing = false;
    bool sweeping = false;
    bool settled = false;
    bool spewArmed = false;
};

struct WormSlotClock
{
    ObjectGuid guid;
    uint32 motionMs = 0;
    Position motionPos;
    uint32 spewMarkMs = 0;
    uint32 spewDelayMs = 0;
    bool submerged = false;
    bool spewing = false;
};

struct WormSpray
{
    ObjectGuid target;
    Position targetPos;
    ObjectGuid worm;
    bool burning = false;
};

struct WormMember
{
    ObjectGuid guid;
    Position pos;
    WormRole role = WormRole::Melee;
    bool bot = false;
    bool toxin = false;
    int32 snare = 0;
    bool bile = false;
    uint32 bileAgeMs = 0;
    bool holder = false;
    bool stationaryHolder = false;
    bool stuck = false;
    bool runner = false;
};

struct WormHold
{
    WormHoldView view;
    uint32 checkedMs = 0;
    ObjectGuid target;
    uint8 worm = 0;
    ObjectGuid anchor;
    Position anchorPos;
    ObjectGuid partner;
    bool melee = false;
};

struct BileScatter
{
    Position spot;
    uint32 dealtMs = 0;
};

struct JormungarsState
{
    RaidObs::ObsValue<uint8> worm{"nb.worm"};

    uint32 memoMs = 0;
    bool memoValid = false;
    bool live = false;
    bool engaged = false;

    std::array<WormRead, SLOT_COUNT> worms;
    std::array<bool, SLOT_COUNT> spewNoted{};
    std::array<WormSlotClock, SLOT_COUNT> clocks;
    WormSpray spray;

    uint32 poolSearchMs = 0;
    bool poolSearched = false;
    std::vector<ObjectGuid> poolGuids;
    std::vector<WormPool> pools;
    uint32 poolsReadMs = 0;

    std::vector<WormMember> roster;
    std::unordered_map<ObjectGuid, ObjectGuid> runnerOf;
    std::unordered_map<ObjectGuid, ObjectGuid> carrierOf;

    std::unordered_map<ObjectGuid, WormRole> roles;
    uint32 rolesMs = 0;
    bool rolesRead = false;

    std::unordered_map<ObjectGuid, WormHold> holds;
    std::unordered_map<ObjectGuid, uint32> backoffs;
    std::unordered_map<ObjectGuid, BileScatter> bileScatter;
    std::unordered_map<ObjectGuid, uint32> bileScatterTried;
    std::unordered_map<ObjectGuid, uint32> reachHolds;
    std::unordered_map<ObjectGuid, uint32> dragNeededSince;
    RaidObs::ObsGuidMap<uint8> brake{"nb.brake"};
    std::unordered_map<ObjectGuid, uint32> brakeReadMs;
    ToCGroupMemo<std::vector<ObjectGuid>> hunters;
};

struct ToxinHealState
{
    uint32 memoMs = 0;
    bool memoValid = false;
    bool open = false;
    bool cureRuns = false;
    RaidObs::ObsGuidMap<ObjectGuid> carrierOf{"nb.toxinheal"};
};

extern RaidInstanceState<JormungarsState> jormungarsStates;
extern RaidInstanceState<ToxinHealState> toxinHealStates;

JormungarsState* Refresh(PlayerbotAI* botAI);
JormungarsState* FindState(Player* bot);
bool IsUp(WormRead const& worm);
WormRole RoleOf(Player* bot);
bool IsCaster(WormRole role);
WormMember const* FindMember(JormungarsState const& state, ObjectGuid const& guid);
WormRead const* FindWorm(JormungarsState const& state, ObjectGuid const& guid);
WormRead const* UpWorm(JormungarsState const& state, bool mobile);
WormRead const* AnchorWorm(JormungarsState const& state);
bool IsFresh(WormHold const& hold, uint32 now);
Position HeldSpotOf(JormungarsState const& state, WormMember const& member, uint32 now);
}

#endif
