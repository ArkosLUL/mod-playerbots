/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ANUBREKHANBOSSHELPER_H
#define PLAYERBOTS_ANUBREKHANBOSSHELPER_H

#include <vector>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

// Impale picks a uniformly random living player - the tank included - and hurts everything around
// the victim. Nobody can dodge that, so the raid just stands apart and eats it; the only thing worth
// tracking here is Locust Swarm, and its aura gives a clean edge to read the 90s cycle from.
class AnubrekhanBossHelper : public AiObject
{
public:
    static constexpr uint32 NPC_CRYPT_GUARD = 16573;
    static constexpr uint32 NPC_CORPSE_SCARAB = 16698;

    // Room geometry. The kite circle is centred on the room, not on the boss spawn point.
    static constexpr float RoomCenterX = 3272.49f;
    static constexpr float RoomCenterY = -3476.27f;
    // The floor is flat, and bots that inherit their own Z end up pathing into the walls.
    static constexpr float RoomFloorZ = 287.08f;
    // The raid stacks inside the kite circle during the swarm, so this is what sets boss-to-raid
    // distance for the whole window - drop it if healers start falling short of the tank.
    static constexpr float KiteRadius = 45.0f;
    // The swarm pile sits on the room centre itself. Anchoring it to the boss meant the pile trailed
    // a moving point and he swept through it; the centre is a fixed KiteRadius away from him for the
    // whole window, and the raid is standing on it before the aura goes up.
    // Bodies block each other on a single point. This is a de-clump ring, not a spread.
    static constexpr float SwarmStackRingRadius = 5.0f;
    // Locust Swarm reaches ~15 yd, so the ring starts outside that and ends inside cast/heal range.
    static constexpr float RangedBandMin = 20.0f;
    static constexpr float RangedBandMax = 28.0f;
    static constexpr float SlotTolerance = 3.0f;
    static constexpr float AddHoldDistance = 15.0f;
    // Has to clear KiteRadius, or the cap would drag the hold point back inside the boss and onto the
    // ranged. A Crypt Guard spawns at r=58.7, so there is floor out here, and the encounter's leash
    // circle is 77 yd.
    static constexpr float MaxHoldRadius = 52.0f;
    static constexpr uint32 RepositionIntervalMs = 1000;
    static constexpr uint32 SwarmWarningMs = 3000;

    struct SlotState
    {
        uint32 lastMoveMs = 0;
        float destX = 0.0f;
        float destY = 0.0f;
        bool hasDest = false;
        // The spread slot as an offset from the boss, latched on first use. Keeping the angle rather
        // than a world point is what stops a bot being thrown to the far side of the ring when the
        // boss-to-room-centre bearing swings.
        bool hasSpread = false;
        float spreadAngle = 0.0f;
        float spreadRadius = 0.0f;
    };

    AnubrekhanBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}

    bool UpdateBossAI();

    Unit* GetBoss() const { return _unit; }

    // The one place the Locust auras get checked.
    bool IsLocustSwarmActive() const;

    // 0 until a swarm has actually been seen - the opening cast is not predictable.
    uint32 MsUntilNextSwarm() const;

    bool IsSwarmImminent() const;

    // The single gate the formation, the kite and the multiplier all read, so they cannot disagree
    // about which shape the raid is in.
    bool IsSwarmFormation() const { return IsLocustSwarmActive() || IsSwarmImminent(); }

    // Both lists are living units only, matched on entry id, sorted by GUID so every bot sees the
    // same order and they stop trading targets between ticks.
    std::vector<Unit*> GetCryptGuards() { return GetLivingAttackersByEntry(NPC_CRYPT_GUARD); }
    std::vector<Unit*> GetCorpseScarabs() { return GetLivingAttackersByEntry(NPC_CORPSE_SCARAB); }

    // Per-bot movement bookkeeping, shared by every action holding a helper so they cannot disagree
    // about where this bot was last sent.
    static SlotState& SlotStateFor(ObjectGuid guid);

private:
    static constexpr uint32 SwarmPeriodMs = 90000;
    static constexpr uint32 StaleStateMs = 10000;

    struct EncounterState
    {
        ObjectGuid bossGuid;
        bool clockKnown = false;
        uint32 lastSeenMs = 0;
        // Anchored on the first swarm the raid actually sees, not on the pull.
        bool swarmSeen = false;
        bool swarmActive = false;
        uint32 lastSwarmStartMs = 0;
    };

    // One clock per Anub'Rekhan, shared by every bot in the instance.
    static EncounterState& EncounterStateFor(Unit* boss);

    std::vector<Unit*> GetLivingAttackersByEntry(uint32 entry);

    void Reset();

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
    EncounterState* _state = nullptr;
};

#endif
