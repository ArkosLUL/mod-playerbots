/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_SAPPHIRONBOSSHELPER_H
#define PLAYERBOTS_SAPPHIRONBOSSHELPER_H

#include <utility>
#include <vector>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

class SapphironBossHelper : public AiObject
{
public:
    const std::pair<float, float> mainTankPos = {3512.07f, -5274.06f};
    const std::pair<float, float> center = {3517.31f, -5253.74f};
    const float GENERIC_HEIGHT = 137.29f;
    SapphironBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}
    bool UpdateBossAI();
    Unit* GetBoss() const { return _unit; }
    bool IsPhaseGround() { return _unit && !_unit->IsFlying(); }
    bool IsPhaseFlight() { return _unit && _unit->IsFlying(); }
    bool JustLanded();
    bool WaitForExplosion();
    bool IsBreathWindow();
    bool HasLifeDrainInGroup();
    bool FindPosToAvoidChill(std::vector<float>& dest);

private:
    void Reset();

    const uint32 POSITION_TIME_AFTER_LANDED = 5000;
    const uint32 BREATH_MIN_MS = 1000;
    const uint32 BREATH_MAX_MS = 12000;
    bool HasIceboltInGroup();
    void UpdateIceboltState();
    bool IsBreathCasting();

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
    bool _was_flying = false;
    uint32 _last_land_ms = 0;
    uint32 _last_icebolt_ms = 0;
};

#endif
