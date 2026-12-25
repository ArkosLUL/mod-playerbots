/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthBossHelper.h"

#include "GluthSpellIds.h"
#include "NaxxSpellIds.h"
#include "ObjectAccessor.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

bool GluthBossHelper::UpdateBossAI()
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
        _unit = AI_VALUE2(Unit*, "find target", "gluth");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
        if (!_unit)
        {
            return false;
        }
    }
    if (_unit->IsInCombat())
    {
        if (_combat_start_ms == 0)
        {
            _combat_start_ms = getMSTime();
        }
    }
    else
    {
        _combat_start_ms = 0;
    }
    if (BeforeDecimate())
    {
        _decimate_cast_ms = getMSTime();
    }
    return true;
}

bool GluthBossHelper::BeforeDecimate()
{
    if (!_unit || !_unit->HasUnitState(UNIT_STATE_CASTING))
    {
        return false;
    }
    Spell* spell = _unit->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell)
    {
        spell = _unit->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    }
    if (!spell)
    {
        return false;
    }
    SpellInfo const* info = spell->GetSpellInfo();
    if (!info)
    {
        return false;
    }
    if (NaxxSpellIds::MatchesAnySpellId(
            info, {NaxxSpellIds::Decimate10, NaxxSpellIds::Decimate25, NaxxSpellIds::Decimate25Alt}))
    {
        return true;
    }

    return info->SpellName[LOCALE_enUS] && botAI->EqualLowercaseName(info->SpellName[LOCALE_enUS], "decimate");
}

bool GluthBossHelper::InDecimateWindow() const
{
    return _decimate_cast_ms != 0 && getMSTime() - _decimate_cast_ms < DecimateWindowMs;
}

void GluthBossHelper::Reset()
{
    _unit = nullptr;
    _unitGuid.Clear();
    _combat_start_ms = 0;
    _decimate_cast_ms = 0;
}
