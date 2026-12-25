/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GLUTHBOSSHELPER_H
#define PLAYERBOTS_GLUTHBOSSHELPER_H

#include <utility>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Playerbots.h"
#include "Timer.h"

class GluthBossHelper : public AiObject
{
public:
    const std::pair<float, float> mainTankPos25 = {3331.48f, -3109.06f};
    const std::pair<float, float> mainTankPos10 = {3278.29f, -3162.06f};
    const std::pair<float, float> beforeDecimatePos = {3267.34f, -3175.68f};
    const std::pair<float, float> leftSlowDownPos = {3290.68f, -3141.65f};
    const std::pair<float, float> rightSlowDownPos = {3300.78f, -3151.98f};
    const std::pair<float, float> rangedPos = {3301.45f, -3139.29f};
    const std::pair<float, float> healPos = {3303.09f, -3135.24f};

    const float decimatedZombiePct = 10.0f;
    GluthBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}
    bool UpdateBossAI();
    Unit* GetBoss() const { return _unit; }
    bool BeforeDecimate();
    // The Decimate cast itself is over in a second, but the zombie wave it releases only reaches the
    // off tank a good while later, so anything that has to react to the wave needs the wider window.
    bool InDecimateWindow() const;
    bool JustStartCombat() const { return _combat_start_ms != 0 && getMSTime() - _combat_start_ms < 10000; }
    bool IsZombieChow(Unit* unit) const { return unit && botAI->EqualLowercaseName(unit->GetName(), "zombie chow"); }

private:
    static constexpr uint32 DecimateWindowMs = 15000;

    void Reset();

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
    uint32 _combat_start_ms = 0;
    uint32 _decimate_cast_ms = 0;
};

#endif
