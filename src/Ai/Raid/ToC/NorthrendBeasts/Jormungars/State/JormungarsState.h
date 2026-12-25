/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJORMUNGARSSTATE_H
#define PLAYERBOTS_TOCJORMUNGARSSTATE_H

#include <algorithm>
#include <unordered_map>

#include "JormungarsCommon.h"

namespace ToCNorthrendBeasts
{
enum WormForm : uint8
{
    WORMS_NONE,
    WORMS_DREADSCALE_MOBILE,
    WORMS_ACIDMAW_MOBILE,
    WORMS_SUBMERGED,
    WORMS_LONE_DREADSCALE,
    WORMS_LONE_ACIDMAW
};

enum class WormRole : uint8
{
    Tank,
    Heal,
    Ranged,
    Melee
};

// order is the rule priority: FirstFailedRule compares these, the first rule a spot fails wins
enum class WormReason : uint8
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

// keep Detour and the tiers after it last, a bot parks only on a tier before Detour
enum class WormTier : uint8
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

struct WormSpot
{
    Position at;
    WormReason reason = WormReason::None;
    WormTier tier = WormTier::Full;

    bool Cures() const { return reason == WormReason::Cure || reason == WormReason::Run; }
    bool Parks() const { return tier < WormTier::Detour && reason != WormReason::Spray; }
};

struct WormHold : WormSpot
{
    uint32 issuedMs = 0;
    uint32 checkedMs = 0;
    bool parked = false;
    bool melee = false;
    uint8 form = WORMS_NONE;
    ObjectGuid target;
    ObjectGuid partner;
    ObjectGuid anchor;
    Position anchorPos;
};

struct WormScatter
{
    Position spot;
    uint32 dealtMs = 0;
};

struct WormCircle
{
    WormReason reason = WormReason::None;
    Position centre;
    float trigger = 0.0f;
    float clearance = 0.0f;
    uint8 uses = 0;
};

struct WormPeer
{
    Position spot;
    bool walks = false;
};

struct WormPlan
{
    WormReason reason = WormReason::None;
    WormReason standReason = WormReason::Melee;
    bool urgent = false;
    bool cureWalk = false;
    bool escapeFirst = false;
    bool spreadStrict = false;
    bool reachCrossesPool = false;
    float halfArc = 0.0f;
    std::optional<HazardCircle> partner;
    std::optional<Position> stand;
    Position preferNear;
    std::vector<WormCircle> circles;
    std::vector<WormPeer> peers;
    WormGround ground;
    WormReach reach;
};

struct JormungarsMine
{
    std::optional<uint32> backoffMs;
    std::optional<uint32> reachHoldMs;
    std::optional<uint32> dragNeededMs;
    std::optional<uint32> scatterTriedMs;
    std::optional<WormScatter> scatter;
    std::optional<WormHold> hold;
    std::optional<WormPlan> plan;
};

enum WormLeg : uint8
{
    WORM_LEG_NONE,
    WORM_LEG_APPROACH,
    WORM_LEG_DRAG
};

struct WormTankLeg
{
    WormLeg kind = WORM_LEG_NONE;
    Position spot;
    Position approachFrom;
    uint32 issuedMs = 0;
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

    bool Up() const { return guid && !submerged; }
    bool UpMobile() const { return Up() && mobile; }
    bool UpStationary() const { return Up() && !mobile; }
};

struct WormClock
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

    bool Clean() const { return !toxin && !bile; }
    bool Casts() const { return role == WormRole::Ranged || role == WormRole::Heal; }
};

inline constexpr std::size_t SLOT_ACIDMAW = 0;
inline constexpr std::size_t SLOT_DREADSCALE = 1;
inline constexpr std::size_t SLOT_COUNT = 2;

struct WormFight
{
    std::array<WormRead, SLOT_COUNT> worms;
    std::array<WormClock, SLOT_COUNT> clocks;
    std::optional<WormSpray> spray;
    std::vector<WormMember> roster;
    std::unordered_map<ObjectGuid, ObjectGuid> runnerOf;
    std::unordered_map<ObjectGuid, ObjectGuid> carrierOf;
    std::unordered_map<ObjectGuid, WormRole> roles;
    std::optional<uint32> rolesMs;
    std::unordered_map<ObjectGuid, JormungarsMine> mine;

    WormMember const* Member(ObjectGuid const& guid) const
    {
        auto const member = std::ranges::find(roster, guid, &WormMember::guid);
        return member != roster.end() ? &*member : nullptr;
    }

    template <class Keep>
    std::vector<WormMember const*> Members(Keep const& keep) const
    {
        std::vector<WormMember const*> kept;
        for (WormMember const& member : roster)
            if (keep(member))
                kept.push_back(&member);

        return kept;
    }

    WormRead const* Worm(ObjectGuid const& guid) const
    {
        auto const worm = std::ranges::find(worms, guid, &WormRead::guid);
        return worm != worms.end() ? &*worm : nullptr;
    }

    WormRead const* UpWorm(bool mobile) const
    {
        auto const worm =
            std::ranges::find_if(worms, [mobile](WormRead const& read) { return read.Up() && read.mobile == mobile; });
        return worm != worms.end() ? &*worm : nullptr;
    }

    JormungarsMine const* MineOf(ObjectGuid const& guid) const
    {
        auto const kept = mine.find(guid);
        return kept != mine.end() ? &kept->second : nullptr;
    }
};

struct JormungarsState : RefreshStamp, WormFight
{
    RaidObs::ObsValue<uint8> form{"nb.worm"};
    RaidObs::ObsGuidMap<uint8> brake{"nb.brake"};
    bool live = false;
    bool engaged = false;
    std::optional<uint32> poolSearchMs;
    GuidVector poolGuids;
    std::vector<WormPool> pools;

    bool IsFresh(WormHold const& hold) const { return getMSTimeDiff(hold.checkedMs, readMs) < WORM_HOLD_FRESH_MS; }

    Position const& SpotOf(WormMember const& member) const
    {
        JormungarsMine const* kept = MineOf(member.guid);
        if (kept && kept->scatter)
            return kept->scatter->spot;

        return kept && kept->hold && IsFresh(*kept->hold) ? kept->hold->at : member.pos;
    }

private:
    static constexpr uint32 WORM_HOLD_FRESH_MS = 1000;
};

struct ToxinHealState : RefreshStamp
{
    bool cureRuns = false;
    RaidObs::ObsGuidMap<ObjectGuid> carrierOf{"nb.toxinheal"};
};

void RefreshWorms(Player* bot, JormungarsState& state);
}

#endif
