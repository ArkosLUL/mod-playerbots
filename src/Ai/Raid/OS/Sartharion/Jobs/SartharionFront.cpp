/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionFront.h"

#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "SartharionDodges.h"
#include "SartharionTanks.h"
#include "SartharionTsunami.h"

#include <algorithm>
#include <cmath>

namespace OsSartharion
{
namespace
{
constexpr float EXIT_RING_STEP = 4.0f;
constexpr float EXIT_MAX_WALK = 24.0f;
constexpr int32 EXIT_BEARINGS = 16;
constexpr float EXIT_CLAMP_SLACK = 0.5f;

template <typename InFront>
bool NearestStandOutside(Player* bot, InFront const& inFront, Position& stand)
{
    TsunamiWave const wave = ClassifyTsunamiWave(bot);
    for (float walk = EXIT_RING_STEP; walk <= EXIT_MAX_WALK; walk += EXIT_RING_STEP)
    {
        for (int32 i = 0; i < EXIT_BEARINGS; ++i)
        {
            float const bearing = 2.0f * static_cast<float>(M_PI) * i / EXIT_BEARINGS;
            float const rawX = bot->GetPositionX() + walk * std::cos(bearing);
            float const rawY = bot->GetPositionY() + walk * std::sin(bearing);
            float x = rawX;
            float y = rawY;
            ClampDestination(x, y);
            if (std::abs(x - rawX) + std::abs(y - rawY) > EXIT_CLAMP_SLACK || !WaveClearsY(y, wave))
                continue;

            Position const point(x, y, bot->GetPositionZ(), 0.0f);
            if (inFront(point) || FissureBlocks(bot, x, y))
                continue;

            stand = point;
            return true;
        }
    }
    return false;
}
}

bool InPullFront(Player* bot, Position const& point)
{
    uint32 const elapsed = EncounterElapsedMs(bot);
    if (elapsed < PULL_FRONT_FROM_MS || elapsed >= PULL_FALLBACK_MS)
        return false;

    Unit* boss = GetSartharion(bot);
    if (!boss)
        return false;

    if (InFrontArc(*boss, point, SARTHARION_CONE_MARGIN_DEGREES))
        return true;

    Player* tank = EncounterHelpers::GetGroupMainTank(bot);
    if (!tank || !tank->IsAlive() || boss->GetVictim() == tank || HumanTankOn(boss))
        return false;

    Position turned = boss->GetPosition();
    turned.SetOrientation(boss->GetAngle(tank));
    return InFrontArc(turned, point, SARTHARION_CONE_MARGIN_DEGREES);
}

bool StepsOutOfPullFront(Player* bot)
{
    if (PlayerbotAI::IsMainTank(bot) || !OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    Unit* boss = GetSartharion(bot);
    return boss && boss->GetVictim() != bot && InPullFront(bot, *bot);
}

bool PullFrontKeepsOffLine(Player* bot)
{
    return InPullFront(bot, *bot) ||
           InPullFront(bot, Position(RaidLineX(bot), SafeCorridorY(bot), bot->GetPositionZ(), 0.0f));
}

bool PullFrontExit(Player* bot, Position& stand)
{
    return NearestStandOutside(bot, [bot](Position const& point) { return InPullFront(bot, point); }, stand);
}

bool DrakeLeadsIntoHisFront(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsRaidDpsBot(bot) || !PlayerbotAI::IsMelee(bot) || !OnThePlatform(bot))
        return false;

    Unit* drake = bot->GetVictim();
    if (!drake || !IsDrakeEntry(drake->GetEntry()))
        return false;

    Position point = bot->GetPosition();
    if (!bot->IsWithinMeleeRange(drake))
    {
        float const bearing = drake->GetAngle(bot);
        float const reach = std::max(bot->GetMeleeRange(drake) - FLANK_STAND_BACK, 1.0f);
        point.Relocate(drake->GetPositionX() + reach * std::cos(bearing),
                       drake->GetPositionY() + reach * std::sin(bearing));
    }
    return InFlameBreath(GetSartharion(bot), point, SARTHARION_FRONT_MARGIN_DEGREES);
}

bool DrakeFrontExit(Player* bot, Position& stand)
{
    Unit* boss = GetSartharion(bot);
    if (!InFlameBreath(boss, *bot, SARTHARION_FRONT_MARGIN_DEGREES))
        return false;

    return NearestStandOutside(bot, [boss](Position const& point) { return InFlameBreath(boss, point); }, stand);
}
}
