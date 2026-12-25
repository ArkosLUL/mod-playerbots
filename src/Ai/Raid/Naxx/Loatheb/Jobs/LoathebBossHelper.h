/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_LOATHEBBOSSHELPER_H
#define PLAYERBOTS_LOATHEBBOSSHELPER_H

#include <utility>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

class LoathebBossHelper : public AiObject
{
public:
    const std::pair<float, float> mainTankPos = {2910.1597f, -4010.0f};
    const std::pair<float, float> rangePos = {2896.96f, -3980.61f};
    LoathebBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}
    Unit* GetBoss() const { return _unit; }
    bool UpdateBossAI();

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
