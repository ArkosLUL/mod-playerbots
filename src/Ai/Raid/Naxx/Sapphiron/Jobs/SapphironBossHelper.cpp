/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironBossHelper.h"

#include <cmath>
#include <vector>

#include "DynamicObject.h"
#include "Group.h"
#include "NaxxSpellIds.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SapphironSpellIds.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "Timer.h"

bool SapphironBossHelper::UpdateBossAI()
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
        _unit = AI_VALUE2(Unit*, "find target", "sapphiron");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
        if (!_unit)
        {
            return false;
        }
    }
    bool now_flying = _unit->IsFlying();
    if (_was_flying && !now_flying)
    {
        _last_land_ms = getMSTime();
    }
    _was_flying = now_flying;
    UpdateIceboltState();
    return true;
}

bool SapphironBossHelper::JustLanded()
{
    if (!_last_land_ms)
    {
        return false;
    }
    return getMSTime() - _last_land_ms <= POSITION_TIME_AFTER_LANDED;
}

bool SapphironBossHelper::WaitForExplosion()
{
    if (!IsPhaseFlight())
    {
        return false;
    }
    return HasIceboltInGroup();
}

bool SapphironBossHelper::IsBreathWindow()
{
    if (!IsPhaseFlight())
    {
        return false;
    }
    if (IsBreathCasting())
    {
        return true;
    }
    if (!_last_icebolt_ms)
    {
        return false;
    }
    uint32 elapsed = getMSTime() - _last_icebolt_ms;
    return elapsed >= BREATH_MIN_MS && elapsed <= BREATH_MAX_MS;
}

bool SapphironBossHelper::HasLifeDrainInGroup()
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return false;
    }
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member)
        {
            continue;
        }
        if (NaxxSpellIds::HasAnyAura(member, {NaxxSpellIds::LifeDrain}) || botAI->HasAura("life drain", member))
        {
            return true;
        }
    }
    return false;
}

bool SapphironBossHelper::FindPosToAvoidChill(std::vector<float>& dest)
{
    Aura* aura = NaxxSpellIds::GetAnyAura(bot, {NaxxSpellIds::Chill25});
    if (!aura)
    {
        aura = botAI->GetAura("chill", bot);
    }
    if (!aura)
    {
        return false;
    }
    /*DynamicObject* dyn_obj = aura->GetDynobjOwner();
    if (!dyn_obj)*/
    // Prefer the dynobject (classic ground effect), but keep a fallback for cases where
    // the aura is applied by a moving caster (e.g. Blizzard NPC) without a dynobject.
    WorldObject* source = aura->GetDynobjOwner();
    if (!source)
    {
        //return false;
        if (Unit* caster = ObjectAccessor::GetUnit(*bot, aura->GetCasterGUID()))
        {
            source = caster;
        }
    }
    if (!source)
    {
        return false;
    }
    Unit* currentTarget = AI_VALUE(Unit*, "current target");
    float angle = 0;
    uint32 index = botAI->GetGroupSlotIndex(bot);
    if (currentTarget)
    {
        if (PlayerbotAI::IsRanged(bot))
        {
            if (bot->GetExactDist2d(currentTarget) <= 45.0f)
            {
                angle = bot->GetAngle(source) - M_PI + (rand_norm() - 0.5) * M_PI / 2;
            }
            else
            {
                if (index % 2 == 0)
                {
                    angle = bot->GetAngle(currentTarget) + M_PI / 2;
                }
                else
                {
                    angle = bot->GetAngle(currentTarget) - M_PI / 2;
                }
            }
        }
        else
        {
            if (index % 3 == 0)
            {
                angle = bot->GetAngle(currentTarget);
            }
            else if (index % 3 == 1)
            {
                angle = bot->GetAngle(currentTarget) + M_PI / 2;
            }
            else
            {
                angle = bot->GetAngle(currentTarget) - M_PI / 2;
            }
        }
    }
    else
    {
        angle = bot->GetAngle(source) - M_PI + (rand_norm() - 0.5) * M_PI / 2;
    }
    dest = {bot->GetPositionX() + cos(angle) * 5.0f, bot->GetPositionY() + sin(angle) * 5.0f, bot->GetPositionZ()};
    return true;
}

void SapphironBossHelper::Reset()
{
    _unit = nullptr;
    _unitGuid.Clear();
    _was_flying = false;
    _last_land_ms = 0;
    _last_icebolt_ms = 0;
}

bool SapphironBossHelper::HasIceboltInGroup()
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return false;
    }
    bool hasIcebolt = false;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member)
        {
            continue;
        }
        if (NaxxSpellIds::HasAnyAura(member, {NaxxSpellIds::Icebolt10, NaxxSpellIds::Icebolt25}) ||
            botAI->HasAura("icebolt", member, false, false, -1, true))
        {
            hasIcebolt = true;
            break;
        }
    }
    if (hasIcebolt)
    {
        _last_icebolt_ms = getMSTime();
    }
    return hasIcebolt;
}

void SapphironBossHelper::UpdateIceboltState()
{
    if (!IsPhaseFlight())
    {
        _last_icebolt_ms = 0;
        return;
    }
    HasIceboltInGroup();
}

bool SapphironBossHelper::IsBreathCasting()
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
    return NaxxSpellIds::MatchesAnySpellId(info, {NaxxSpellIds::FrostMissile, NaxxSpellIds::FrostExplosion});
}
