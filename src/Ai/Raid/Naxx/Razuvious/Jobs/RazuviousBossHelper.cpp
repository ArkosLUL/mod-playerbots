/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousBossHelper.h"

#include "ObjectAccessor.h"

bool RazuviousBossHelper::UpdateBossAI()
{
    _unit = ObjectAccessor::GetUnit(*bot, _unitGuid);
    if (!bot->IsInCombat())
    {
        Reset();
    }
    if (_unitGuid && (!_unit || !_unit->IsAlive()))
    {
        Reset();
    }
    if (!_unit)
    {
        _unit = AI_VALUE2(Unit*, "find target", "instructor razuvious");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
    }
    return _unit != nullptr;
}
