/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GOTHIKBOSSHELPER_H
#define PLAYERBOTS_GOTHIKBOSSHELPER_H

#include "AiObject.h"
#include "GothikSpellIds.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

// The raid fights the whole encounter on the living side, so nothing here assigns sides - it only
// answers "may I hit the boss yet" and "which add comes next on my side". boss_gothikAI is declared
// inside boss_gothik.cpp, so GenericBossHelper cannot reach its EventMap and the phase is read off
// the unit flag the script sets instead.
class GothikBossHelper : public AiObject
{
public:
    // PosGroundLivingSide in boss_gothik.cpp.
    static constexpr float LivingHoldX = 2691.2f;
    static constexpr float LivingHoldY = -3387.0f;
    static constexpr float ArenaFloorZ = 267.68f;

    GothikBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}

    bool UpdateBossAI();

    static bool IsLiveSide(WorldObject const* who) { return who && who->GetPositionY() < NaxxSpellIds::GothikGateY; }

    Unit* GetBoss() const { return _unit; }

    // Set on pull, removed when the 24-wave table runs out (boss_gothik.cpp:232, :481).
    bool IsPhaseTwo() const { return _unit && !_unit->HasUnitFlag(UNIT_FLAG_DISABLE_MOVE); }

    bool IsOnBalcony() const { return _unit && _unit->GetPositionZ() > NaxxSpellIds::GothikBalconyZ; }

    // He takes no damage before phase 2, and while the gate is shut anything on the other side is out
    // of reach anyway - in phase 2 he teleports between the sides every 20s.
    bool IsBossAttackable() const { return IsPhaseTwo() && !IsOnBalcony() && IsLiveSide(_unit) == IsLiveSide(bot); }

    static uint32 GetAddPriority(uint32 entry);

    // Highest priority alive add on the bot's own side, nearest first on a tie. The no-los list is
    // deliberate: the gate wall hides adds the raid is about to inherit, and the side test is on
    // coordinates, so an add that walks over once the gate opens becomes a target on its own.
    Unit* GetBestAdd();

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
