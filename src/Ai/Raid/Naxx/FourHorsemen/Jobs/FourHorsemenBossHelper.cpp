/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenBossHelper.h"

#include <cmath>
#include <list>
#include <utility>
#include <vector>

#include "FourHorsemenSpellIds.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "RaidDifficulty.h"
#include "Timer.h"

bool FourhorsemanBossHelper::UpdateBossAI()
{
    _sir = ObjectAccessor::GetUnit(*bot, _sirGuid);
    if (!bot->IsInCombat())
    {
        Reset();
    }
    else if (_combat_start_ms == 0)
    {
        _combat_start_ms = getMSTime();
    }
    if (_sirGuid && (!_sir || !_sir->IsAlive()))
    {
        Reset();
    }
    if (!_sir)
    {
        _sir = AI_VALUE2(Unit*, "find target", "sir zeliek");
        _sirGuid = _sir ? _sir->GetGUID() : ObjectGuid::Empty;
        if (!_sir)
        {
            return false;
        }
    }
    _lady = AI_VALUE2(Unit*, "find target", "lady blaumeux");
    return true;
}

void FourhorsemanBossHelper::Reset()
{
    _sir = nullptr;
    _sirGuid.Clear();
    _lady = nullptr;
    _combat_start_ms = 0;
    posToGo = 0;
}

bool FourhorsemanBossHelper::IsEncounterUp()
{
    if (UpdateBossAI())
    {
        return true;
    }
    for (char const* name : {"lady blaumeux", "thane korth'azz", "baron rivendare", "highlord mograine"})
    {
        if (AI_VALUE2(Unit*, "find target", name))
        {
            return true;
        }
    }
    return false;
}

bool FourhorsemanBossHelper::IsAttracter(Player* bot)
{
    if (IsRaid25Man(bot))
    {
        return PlayerbotAI::IsAssistRangedDpsOfIndex(bot, 0) || PlayerbotAI::IsAssistHealOfIndex(bot, 0) ||
               PlayerbotAI::IsAssistHealOfIndex(bot, 1) || PlayerbotAI::IsAssistHealOfIndex(bot, 2);
    }
    return PlayerbotAI::IsAssistRangedDpsOfIndex(bot, 0) || PlayerbotAI::IsAssistHealOfIndex(bot, 0);
}

void FourhorsemanBossHelper::CalculatePosToGo(Player* bot)
{
    bool raid25 = IsRaid25Man(bot);
    Unit* lady = _lady;
    if (!lady)
    {
        posToGo = 0;
    }
    else
    {
        uint32 elapsed_ms = _combat_start_ms ? getMSTime() - _combat_start_ms : 0;
        // Interval: 24s - 15s - 15s - ...
        posToGo = !(elapsed_ms <= 9000 || ((elapsed_ms - 9000) / 67500) % 2 == 0);
        if (PlayerbotAI::IsAssistRangedDpsOfIndex(bot, 0) || (raid25 && PlayerbotAI::IsAssistHealOfIndex(bot, 1)))
        {
            posToGo = 1 - posToGo;
        }
    }
}

std::pair<float, float> FourhorsemanBossHelper::CurrentAttractPos()
{
    bool raid25 = IsRaid25Man(bot);
    float posX = attractPos[posToGo].first, posY = attractPos[posToGo].second;
    if (posToGo == 1)
    {
        float offset_x = 0.0f;
        float offset_y = 0.0f;
        float bias = 4.5f;
        if (raid25)
        {
            offset_x = -bias;
            offset_y = bias;
        }
        posX += offset_x;
        posY += offset_y;
    }
    return {posX, posY};
}

Unit* FourhorsemanBossHelper::CurrentAttackTarget()
{
    if (posToGo == 0)
    {
        return _sir;
    }
    return _lady;
}

std::pair<float, float> FourhorsemanBossHelper::DodgeVoidZones(float posX, float posY)
{
    std::vector<Unit*> zones;
    std::list<Creature*> creatures;
    bot->GetCreatureListWithEntryInGrid(creatures, NaxxSpellIds::FourHorsemenVoidZoneEntry, VoidZoneScanRadius);
    for (Creature* creature : creatures)
    {
        if (creature && creature->IsAlive())
        {
            zones.push_back(creature);
        }
    }
    if (zones.empty() || IsClearOfVoidZones(posX, posY, zones))
    {
        return {posX, posY};
    }

    // Fixed candidate order, nearest ring first: as long as the puddles do not change the bot
    // keeps picking the same spot instead of jittering between equally good ones.
    constexpr uint8 numAngles = 12;
    for (float dist = VoidZoneHazardRadius; dist <= VoidZoneMaxCornerOffset; dist += 2.0f)
    {
        for (uint8 i = 0; i < numAngles; ++i)
        {
            float const angle = i * 2.0f * static_cast<float>(M_PI) / numAngles;
            float const candidateX = posX + std::cos(angle) * dist;
            float const candidateY = posY + std::sin(angle) * dist;
            if (IsClearOfVoidZones(candidateX, candidateY, zones))
            {
                return {candidateX, candidateY};
            }
        }
    }
    return {posX, posY};
}

bool FourhorsemanBossHelper::IsClearOfVoidZones(float x, float y, std::vector<Unit*> const& zones) const
{
    for (Unit* zone : zones)
    {
        if (zone->GetExactDist2d(x, y) < VoidZoneHazardRadius)
        {
            return false;
        }
    }
    return true;
}
