/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAZUVIOUSBOSSHELPER_H
#define PLAYERBOTS_RAZUVIOUSBOSSHELPER_H

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Playerbots.h"

class RazuviousBossHelper : public AiObject
{
public:
    RazuviousBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}
    bool UpdateBossAI();
    Unit* GetBoss() const { return _unit; }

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
