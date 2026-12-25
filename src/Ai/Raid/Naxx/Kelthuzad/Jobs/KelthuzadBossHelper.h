/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_KELTHUZADBOSSHELPER_H
#define PLAYERBOTS_KELTHUZADBOSSHELPER_H

#include <initializer_list>
#include <utility>
#include <vector>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Playerbots.h"

class KelthuzadBossHelper : public AiObject
{
public:
    KelthuzadBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}

    static constexpr uint32 NPC_GUARDIAN_OF_ICECROWN = 16441;
    static constexpr uint32 NPC_SHADOW_FISSURE = 16129;

    // Who may enter the "one druid cyclones the charmed raider" election. Cyclone is a tier-3
    // Balance talent, so plenty of Resto builds never learn it, and a human druid doesn't run the
    // trigger at all - either one would otherwise win the election and nobody would cast.
    // Every bot has to apply this to itself and to its rivals or the election deadlocks.
    static bool CanCycloneChained(Player* druid);

    bool IsGuardian(Unit* unit) const;

    bool IsShadowFissure(Unit* unit) const;

    // Activated adds are AttackStart()ed by the boss script; parked perimeter adds are
    // stationary decoration until their proximity aggro fires.
    bool IsAddActive(Unit* unit) const;

    const std::pair<float, float> center = {3716.19f, -5106.58f};
    const std::pair<float, float> tank_pos = {3709.19f, -5104.86f};
    const std::pair<float, float> assist_tank_pos = {3746.05f, -5112.74f};

    static constexpr float ROOM_MIN_RADIUS = 6.0f;
    static constexpr float ROOM_MAX_RADIUS = 24.0f;
    static constexpr float DETONATE_MIN_RADIUS = 20.0f;
    static constexpr float DETONATE_MAX_RADIUS = 24.0f;
    static constexpr float TANK_HOLD_MAX_RADIUS = 20.0f;
    static constexpr float PHASE1_TANK_MAX_RADIUS = 16.0f;
    static constexpr float PHASE1_TANK_HOLD_RADIUS = 12.0f;
    // Void Blast (27812) is 10y, but radius checks add target combat reach - pad the escape.
    static constexpr float FISSURE_DANGER_RADIUS = 13.0f;
    // Frost Blast chains at 10y around its target.
    static constexpr float FROST_BLAST_SAFE_DIST = 12.0f;
    static constexpr float P1_ACTIVE_ADD_MAX_CENTER_DIST = 45.0f;

    bool UpdateBossAI();
    bool IsPhaseOne() { return _unit && _unit->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE); }
    bool IsPhaseTwo() { return _unit && !_unit->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE); }

    Unit* GetBoss() const { return _unit; }

    bool IsBossCastingAny(std::initializer_list<uint32> spellIds) const;

    bool IsBossCasting(uint32 spellId) const { return IsBossCastingAny({spellId}); }

    uint32 GetRangedCount() const;

    // GetMeleeIndex counts tanks too - melee spread needs a DPS-only index.
    uint32 GetMeleeDpsIndex(Player* player) const;

    uint32 GetMeleeDpsCount() const;

    void ClampToRoom(float& x, float& y, float minRadius = ROOM_MIN_RADIUS, float maxRadius = ROOM_MAX_RADIUS) const;

    bool IsWithinRoom(WorldObject const* obj, float maxRadius = ROOM_MAX_RADIUS) const;

    bool RecallControlledPetsToBot(float leashRadius = (ROOM_MAX_RADIUS + 2.0f), float followDist = 1.5f);

    std::pair<float, float> GetAssistTankHoldPosition() const;

    std::pair<float, float> GetMainTankHoldPosition() const;

    // Two-ring layout keeping every pair >= ~11y apart (Frost Blast chains at 10y).
    // Outer ring r=24 holds up to 12; overflow goes to an inner ring at r=14 whose slots
    // are staggered 15 degrees off the outer grid and ordered to stay away from the MT.
    void ComputeRangedSpreadPosition(uint32 index, uint32 total, float& outX, float& outY) const;

    // Melee DPS rear arc around the boss, excluding a half-arc around the MT so a Frost
    // Blast on melee never chains to the tank. If the boss reach is too small for real
    // isolation, everyone stacks the single rear point and we accept the residual risk.
    bool ComputeMeleeSpreadPosition(uint32 index, uint32 total, float& outX, float& outY);

    // Clamp-aware escape from a hazard point: straight away first; if ClampToRoom would
    // project the destination back into danger (outer-ring bots), walk the ring instead.
    bool ComputeEscapeFromPoint(float hx, float hy, float safeDist, float& outX, float& outY);

    Player* GetPlayerWithAura(uint32 spellId);
    bool HasAuraInGroup(uint32 spellId) { return GetPlayerWithAura(spellId) != nullptr; }
    bool HasDetonateMana(Player* player);
    bool HasChains(Player* player);

    std::vector<Unit*> GetGuardians() const;

    bool AllGuardiansOnAssistTank(Player* assistTank) const;

    Unit* GetGuardianToPickup(Player* assistTank) const;

    Unit* GetGuardian();

    Unit* GetGuardianForAssistTank(Player* assistTank);

    Unit* GetNearestShadowFissure();

    bool IsNearShadowFissure(float x, float y, float radius = FISSURE_DANGER_RADIUS);

private:
    void Reset()
    {
        _unit = nullptr;
        _unitGuid.Clear();
    }

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
};

#endif
