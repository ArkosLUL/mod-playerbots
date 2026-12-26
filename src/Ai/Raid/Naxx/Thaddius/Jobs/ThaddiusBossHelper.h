/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_THADDIUSBOSSHELPER_H
#define PLAYERBOTS_THADDIUSBOSSHELPER_H

#include <utility>

#include "AiObject.h"
#include "EncounterHelpers.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Playerbots.h"

class ThaddiusBossHelper : public AiObject
{
public:
    const std::pair<float, float> tankPosFeugen = {3522.94f, -3002.60f};
    const std::pair<float, float> tankPosStalagg = {3436.14f, -2919.98f};
    const std::pair<float, float> rangedPosFeugen = {3500.45f, -2997.92f};
    const std::pair<float, float> rangedPosStalagg = {3441.01f, -2942.04f};
    const float tankPosZ = 312.61f;

    // Where the adds actually stand, straight from boss_thaddius.cpp:165-166. tankPos*/rangedPos*
    // are the outer end of each platform, 12-20 yd away from these - measure aggro against the
    // spawns, not against those.
    const std::pair<float, float> stalaggSpawn = {3450.45f, -2931.42f};
    const std::pair<float, float> feugenSpawn = {3508.14f, -2988.65f};

    // Level 83 elite vs a level 80 player aggroes at ~23 yd. Leave margin on top for pathing slop.
    static constexpr float PREPULL_AGGRO_SAFE_DIST = 28.0f;

    // Pre-pull staging. The anchor is the midpoint of the two coil spots - it hangs over the gap
    // between the platforms and is only ever used as a distance reference.
    static constexpr float ROOM_ANCHOR_X = 3479.54f;
    static constexpr float ROOM_ANCHOR_Y = -2961.29f;
    // Has to reach the entrance door (3421.86, -3017.51), which is 80.5 yd out - a leader standing
    // in the doorway would otherwise fail the room check and nobody would stage. The Construct
    // Quarter trash before the room sits ~142 yd out, so this does not reach back into it.
    static constexpr float ROOM_RADIUS = 100.0f;
    // Thaddius' platform sits at 304 and the coils at 312.6, so below this we are in the slime.
    static constexpr float ROOM_FLOOR_Z = 295.0f;
    static constexpr float PREPULL_ARRIVED = 3.0f;

    // Catwalk staging, measured in game. Deliberately not on the add platforms: those are only
    // ~20 yd across, so every point on one is inside its add's aggro radius. The catwalk runs ~5 yd
    // below platform level, so each spot carries its own Z rather than borrowing tankPosZ.
    struct PrepullStaging
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

        bool IsSet() const { return z != 0.0f; }
    };

    const PrepullStaging stagingFeugen{3480.12f, -3017.49f, 306.88f};
    const PrepullStaging stagingStalagg{3422.97f, -2959.07f, 307.40f};

    // RTI indices in WotLK: 0 star, 1 circle, 2 diamond, 3 triangle, 4 moon, 5 square, 6 cross, 7 skull
    static constexpr uint8 RAID_ICON_SQUARE = 5;
    static constexpr uint8 RAID_ICON_CROSS = 6;
    static constexpr uint8 RAID_ICON_SKULL = 7;

    static constexpr uint32 NPC_STALAGG = 15929;
    static constexpr uint32 NPC_FEUGEN  = 15930;

    ThaddiusBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}
    bool UpdateBossAI();
    // Resolve both pets before the pull. "find target" walks the bot's threat list, which is empty
    // out of combat, so go through the grid search instead. Kept out of UpdateBossAI() on purpose:
    // that would make IsPhasePet() true for ThaddiusGenericMultiplier as soon as a bot is within
    // sight range of the adds, and it zeroes FollowAction during the pet phase.
    bool ResolvePetsPrepull();

    // Doubles as the slime bailout: a bot that falls off the platforms drops below ROOM_FLOOR_Z,
    // stops matching, and follow-master takes over and walks it back out.
    static bool IsInThaddiusRoom(WorldObject const* who);

    // Whether the split should be held at all - the raid-wide half of the gate. Callers want
    // IsPrepullStagingUsable(), which adds the per-bot half.
    bool IsPrepullStagingActive();

    PrepullStaging PrepullGetStagingPos(Unit* pet) const { return (pet == feugen) ? stagingFeugen : stagingStalagg; }

    // A staging spot is only usable if it is measured, clears both adds' aggro radius, and has
    // solid ground at the height it was measured at. The gap between the platforms is a slime pit
    // and vmap still reports ground down there, so "some ground exists" is not enough.
    bool IsPrepullStagingSafe(PrepullStaging const& pos) const;

    // The gate everything actually goes through: staged, and this bot has a spot to stage on.
    // IsPrepullStagingActive() alone is not enough - the staging spot can still fail its safety
    // check, and then the action does nothing while the multiplier has already killed follow.
    bool IsPrepullStagingUsable();

    // Both pets feign death on their "kill" and only really die 12s later, when Thaddius'
    // overload finishes them off - so the pet phase has to end on the feign, not on IsAlive().
    bool IsPhasePet() { return !EncounterHelpers::IsDownOrFeigning(feugen) || !EncounterHelpers::IsDownOrFeigning(stalagg); }
    bool IsPhaseTransition();
    bool IsPhaseThaddius() { return !IsPhasePet() && !IsPhaseTransition(); }

    Unit* GetBoss() const { return _unit; }
    Unit* GetFeugen() const { return feugen; }
    Unit* GetStalagg() const { return stalagg; }

    // Determine which platform the bot is currently on during phase 1.
    // Tanks are teleported by Magnetic Pull; non-tanks must NOT "follow" them across.
    bool IsOnFeugenSide(Unit const* unit) const;

    Unit* GetNearestPet();

    Unit* GetMarkedUnitRaw(uint8 iconIndex);

    bool IsPet(Unit const* unit) const;

    // Return the pet marked with the given RTI icon, if it is Stalagg/Feugen and still up.
    Unit* GetMarkedPet(uint8 iconIndex);

    // Decide which RTI pair is used for phase 1.
    // Supported setups:
    //  - skull + cross
    //  - cross + square (recommended to avoid skull bias)
    //  - skull + square
    bool GetPetIconPair(uint8& primaryIcon, uint8& secondaryIcon);

    bool HasPetIconPair();

    bool IsMainTankEngagedOnPets() const;

    bool IsOffTankEngagedOnPets() const;

    // Called several times per AI tick on a hot combat path, and each call rescans the
    // whole group. Memoize the self result per tick; getMSTime granularity is fine here
    // (a rare ms-boundary miss just recomputes).
    bool IsAssignedToPrimarySide(Player* player);

    // Tanks keep the live answer: Magnetic Pull teleports them across and they have to stay with
    // whichever add they end up on. Everyone else gets the latched one.
    bool ResolveSideFor(Player* player);

    // How long a side assignment survives without being asked for. Long enough to span a whole
    // phase 1, short enough that the next attempt after a wipe re-splits from scratch.
    static constexpr uint32 SideLatchStaleMs = 30000;

    // ComputeAssignedToPrimarySide indexes the group skipping dead members, so one death
    // re-parities everyone behind it and non-tanks walk to the other add mid-phase. Freeze the
    // first answer and keep handing it back while the phase keeps asking for it.
    static bool LatchedPrimarySide(Player* player, bool computed);

    bool ComputeAssignedToPrimarySide(Player* player);

    // Single source of truth for side->pet. When a valid RTI pair is set the marks win
    // (primary = primary-icon pet), so marked and mark-free code paths never disagree
    // within a tick. Mark-free fallback convention: primary = Stalagg, secondary = Feugen.
    // Falls back to the live sibling if the chosen pet is dead.
    Unit* GetPetForSide(bool primary, bool allowSiblingFallback = true);

    // Sync window tuning (percent). Balancing only kicks in once a pet enters the low
    // window; above that both burn freely. Inside it, keep both pets dropping through
    // the last few % together so both die inside the ~5s revive window.
    static constexpr float SYNC_WINDOW_PCT = 30.0f;
    static constexpr float SYNC_BALANCE_MARGIN = 5.0f;
    static constexpr float SYNC_HARD_FLOOR_PCT = 5.0f;
    static constexpr float SYNC_FLOOR_RELEASE_PCT = 8.0f;

    // Whether damage on `target` (one of the two pets) should be suppressed to keep
    // both pets converging to death together. Symmetric, margin-based, hard-floored.
    bool PetSyncSuppress(Unit* target);

    Unit* GetAssignedPetForBot();

    std::pair<float, float> PetPhaseGetPosForTank(Unit* pet);
    std::pair<float, float> PetPhaseGetPosForRanged(Unit* pet);

protected:
    void Reset();

    // The grid search only reaches sightDistance (100 yd by default) but the two coils are ~120 yd
    // apart, so a bot standing at its own staging spot can no longer see the far add. Remember the
    // guid once found, so the split does not drop out from under a bot that is already in position.
    Unit* ResolvePrepullPet(ObjectGuid& cached, uint32 entry);

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
    Unit* feugen = nullptr;
    Unit* stalagg = nullptr;

    ObjectGuid _prepullStalaggGuid;
    ObjectGuid _prepullFeugenGuid;

    // Per-tick memo of IsAssignedToPrimarySide(bot); see that method.
    uint32 _sideCacheTime = 0;
    bool _sideCacheValue = false;
    bool _sideCacheValid = false;
};

#endif
