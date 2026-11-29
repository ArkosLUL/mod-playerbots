/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionDodges.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SartharionRealm.h"
#include "SartharionTanks.h"
#include "SartharionTsunami.h"
#include "Timer.h"

#include <cmath>
#include <list>

namespace OsSartharion
{
SartharionSnapshot const& SartharionSnapshotFor(PlayerbotAI* botAI)
{
    thread_local PlayerbotAI* cachedFor = nullptr;
    thread_local uint32 cachedAtMs = 0;
    thread_local SartharionSnapshot cached;

    uint32 const now = getMSTime();
    if (cachedFor == botAI && cachedAtMs == now && cachedAtMs)
        return cached;

    cachedFor = botAI;
    cachedAtMs = now;
    cached = SartharionSnapshot();

    Player* bot = botAI->GetBot();
    cached.encounterActive = SartharionEncounterActive(bot);
    if (!cached.encounterActive)
        return cached;

    cached.boss = GetSartharion(bot);
    cached.dodgeLive = ClassifyTsunamiWave(bot) != TsunamiWave::None ||
                       FindUnitByEntries(bot, {NpcId::TwilightFissure}, FISSURE_CLEAR_RADIUS, false) != nullptr;
    return cached;
}

bool NeedsPlatformReturn(Player* bot)
{
    if (bot->GetMapId() != OS_MAP_ID || !SartharionEncounterActive(bot))
        return false;

    if (!InsideRoom(bot))
        return true;

    if (PlayerbotAI::IsMainTank(bot) && !MainTankDragDone(bot))
        return false;

    return OffThePlatform(bot);
}

bool NeedsTsunamiDodge(Player* bot)
{
    if (HasTwilightShift(bot))
    {
        if (!TwilightRealmWaveWait(bot) || WaveClearsY(bot->GetPositionY(), ClassifyTsunamiWave(bot)))
            return false;

        return std::abs(bot->GetPositionY() - SafeCorridorY(bot)) > CorridorToleranceFor(bot);
    }

    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    TsunamiWave const wave = ClassifyTsunamiWave(bot);
    if (wave == TsunamiWave::None)
        return false;

    if (WaveClearsY(bot->GetPositionY(), wave))
        return false;

    return std::abs(bot->GetPositionY() - SafeCorridorY(bot)) > CorridorToleranceFor(bot);
}

bool NeedsFissureDodge(Player* bot)
{
    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    return FindUnitByEntries(bot, {NpcId::TwilightFissure}, FISSURE_CLEAR_RADIUS, false) != nullptr;
}

bool FissureBlocks(Player* bot, float x, float y)
{
    if (!bot)
        return false;

    float const radius = FISSURE_CLEAR_RADIUS + bot->GetExactDist2d(x, y);

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NpcId::TwilightFissure, radius);

    for (Creature* fissure : found)
    {
        if (!fissure || !fissure->IsAlive() || !InsideRoom(fissure))
            continue;

        if (fissure->GetExactDist2d(x, y) < FISSURE_CLEAR_RADIUS)
            return true;
    }
    return false;
}

SartharionMechanic LiveMechanic(PlayerbotAI* botAI)
{
    thread_local PlayerbotAI* cachedFor = nullptr;
    thread_local uint32 cachedAtMs = 0;
    thread_local SartharionMechanic cached = SartharionMechanic::None;

    uint32 const now = getMSTime();
    if (cachedFor == botAI && cachedAtMs == now && cachedAtMs)
        return cached;

    cachedFor = botAI;
    cachedAtMs = now;

    Player* bot = botAI->GetBot();
    if (NeedsPlatformReturn(bot))
        cached = SartharionMechanic::OffPlatform;
    else if (NeedsTsunamiDodge(bot))
        cached = SartharionMechanic::Tsunami;
    else if (NeedsFissureDodge(bot))
        cached = SartharionMechanic::Fissure;
    else
        cached = SartharionMechanic::None;

    return cached;
}
}
