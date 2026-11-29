/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionTsunami.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "OSShared.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <list>

namespace OsSartharion
{
namespace
{
std::array<int32, 9> const LEFT_WAVE_Y = {476, 484, 492, 524, 532, 540, 572, 580, 588};
std::array<int32, 6> const RIGHT_WAVE_Y = {500, 508, 516, 548, 556, 564};

constexpr float TSUNAMI_LETHAL_HALF_WIDTH = 8.5f;
constexpr float TSUNAMI_SPENT_SCALE = 0.5f;
constexpr uint32 TSUNAMI_HAZARD_TTL_MS = 11000;

template <size_t N>
float NearestWaveLine(float y, std::array<int32, N> const& lines)
{
    float best = std::fabs(y - static_cast<float>(lines[0]));
    for (int32 const line : lines)
        best = std::min(best, std::fabs(y - static_cast<float>(line)));

    return best;
}

char const* WaveName(TsunamiWave wave)
{
    switch (wave)
    {
        case TsunamiWave::Left:
            return "left";
        case TsunamiWave::Right:
            return "right";
        default:
            return "none";
    }
}

char const* CorridorGroupName(CorridorGroup group)
{
    switch (group)
    {
        case CorridorGroup::Tank:
            return "tank";
        case CorridorGroup::Melee:
            return "melee";
        default:
            return "raid";
    }
}

TsunamiWave WaveSideOf(Creature const* tsunami)
{
    int32 const y = int32(tsunami->GetPositionY());
    if (std::find(LEFT_WAVE_Y.begin(), LEFT_WAVE_Y.end(), y) != LEFT_WAVE_Y.end())
        return TsunamiWave::Left;
    if (std::find(RIGHT_WAVE_Y.begin(), RIGHT_WAVE_Y.end(), y) != RIGHT_WAVE_Y.end())
        return TsunamiWave::Right;

    return TsunamiWave::None;
}

Player* PlatformEyes(Player* bot)
{
    if (!bot)
        return nullptr;

    if (!HasTwilightShift(bot))
        return bot;

    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    Player* fallback = nullptr;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMapId() != OS_MAP_ID || HasTwilightShift(member) ||
            !InsideRoom(member) || !IsOsDutyBot(member))
        {
            continue;
        }

        if (PlayerbotAI::IsMainTank(member) || IsOffTank(member))
            return member;

        if (!fallback)
            fallback = member;
    }
    return fallback;
}

void CollectTsunamis(Player* bot, std::list<Creature*>& out)
{
    if (Player* eyes = PlatformEyes(bot))
        eyes->GetCreatureListWithEntryInGrid(out, NpcId::FlameTsunami, ROOM_SEARCH_RADIUS);
}

TsunamiWave ComputeTsunamiWave(Player* bot)
{
    std::list<Creature*> tsunamis;
    CollectTsunamis(bot, tsunamis);

    for (Creature* tsunami : tsunamis)
    {
        if (!tsunami || !tsunami->IsAlive() || tsunami->GetObjectScale() < TSUNAMI_SPENT_SCALE)
            continue;

        switch (WaveSideOf(tsunami))
        {
            case TsunamiWave::Left:
                if (tsunami->GetPositionX() <= bot->GetPositionX() + TSUNAMI_LETHAL_HALF_WIDTH)
                    return TsunamiWave::Left;
                break;
            case TsunamiWave::Right:
                if (tsunami->GetPositionX() >= bot->GetPositionX() - TSUNAMI_LETHAL_HALF_WIDTH)
                    return TsunamiWave::Right;
                break;
            default:
                break;
        }
    }

    return TsunamiWave::None;
}
}

TsunamiWave ClassifyTsunamiWave(Player* bot)
{
    thread_local ObjectGuid cachedFor;
    thread_local uint32 cachedAtMs = 0;
    thread_local TsunamiWave cached = TsunamiWave::None;

    uint32 const now = getMSTime();
    if (cachedAtMs != now || !cachedAtMs || cachedFor != bot->GetGUID())
    {
        cachedFor = bot->GetGUID();
        cachedAtMs = now;
        cached = ComputeTsunamiWave(bot);
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sartharion.wave", WaveName(cached));

    return cached;
}

void NoteTsunamiHazards(Player* bot, std::unordered_set<ObjectGuid>& traced)
{
    std::list<Creature*> tsunamis;
    CollectTsunamis(bot, tsunamis);

    for (Creature* tsunami : tsunamis)
    {
        if (!tsunami || !tsunami->IsAlive() || !traced.insert(tsunami->GetGUID()).second)
            continue;

        TsunamiWave const side = WaveSideOf(tsunami);
        if (side == TsunamiWave::None)
            continue;

        char params[64];
        snprintf(params, sizeof(params), "\"y\":%d,\"side\":\"%s\",\"half\":%.1f", int32(tsunami->GetPositionY()),
                 WaveName(side), TSUNAMI_LETHAL_HALF_WIDTH);

        RaidObs::NoteHazard(bot->GetMap(), SpellId::FlameTsunamiDamageAura, tsunami->GetPosition(), "wave", params,
                            TSUNAMI_HAZARD_TTL_MS);
    }
}

bool WaveClearsY(float y, TsunamiWave wave)
{
    float const margin = TSUNAMI_LETHAL_HALF_WIDTH + CORRIDOR_ARRIVAL_TOLERANCE;

    switch (wave)
    {
        case TsunamiWave::Left:
            return NearestWaveLine(y, LEFT_WAVE_Y) >= margin;
        case TsunamiWave::Right:
            return NearestWaveLine(y, RIGHT_WAVE_Y) >= margin;
        default:
            return true;
    }
}

CorridorGroup CorridorGroupFor(Player* bot)
{
    if (!bot)
        return CorridorGroup::Raid;

    if (HasTwilightShift(bot))
        return CorridorGroup::Raid;

    if (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot))
        return CorridorGroup::Raid;

    Unit* boss = GetSartharion(bot);
    if (!boss)
        return CorridorGroup::Raid;

    if (PlayerbotAI::IsMainTank(bot))
        return CorridorGroup::Tank;

    return bot->GetVictim() == boss ? CorridorGroup::Melee : CorridorGroup::Raid;
}

float SafeCorridorY(Player* bot)
{
    CorridorGroup const group = CorridorGroupFor(bot);
    TsunamiWave const wave = ClassifyTsunamiWave(bot);

    float y;

    if (group == CorridorGroup::Melee)
        y = wave == TsunamiWave::Right ? RAID_CORRIDOR_RIGHT_Y : TANK_CORRIDOR_LEFT_Y;
    else if (group == CorridorGroup::Tank)
        y = wave == TsunamiWave::Right ? TANK_CORRIDOR_RIGHT_Y : TANK_CORRIDOR_LEFT_Y;
    else
        y = wave == TsunamiWave::Left ? RAID_CORRIDOR_LEFT_Y : RAID_CORRIDOR_RIGHT_Y;

    if (RaidObs::Active())
    {
        char note[32];
        snprintf(note, sizeof(note), "%s %.1f", CorridorGroupName(group), y);
        RaidObs::NoteDerived(bot, "sartharion.corridor", note);
    }

    return y;
}

float TankHoldX(Player* bot)
{
    return ClassifyTsunamiWave(bot) == TsunamiWave::Right ? TANK_HOLD_RIGHT_X : TANK_HOLD_LEFT_X;
}

float CorridorToleranceFor(Player* bot)
{
    return bot && PlayerbotAI::IsMainTank(bot) ? TANK_ARRIVAL_TOLERANCE : CORRIDOR_ARRIVAL_TOLERANCE;
}

float RaidLineX(Player* bot)
{
    float x = RAID_ENTRY_ANCHOR_X + RAID_LINE_OFFSET_X;
    float y = SafeCorridorY(bot);
    ClampDestination(x, y);
    return x;
}
}
