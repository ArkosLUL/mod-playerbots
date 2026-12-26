/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazorscaleHazards.h"

#include <algorithm>
#include <list>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "UldEncounterGate.h"

using namespace EncounterHelpers;

namespace UldRazorscale
{
namespace
{
Unit* NearestFlame(Player* bot, float radius)
{
    return Lowest(
        Hostiles(bot, UNIT_DEVOURING_FLAME), [&](Unit* flame) { return bot->GetDistance2d(flame) <= radius; },
        [bot](Unit* flame) { return bot->GetDistance2d(flame); });
}

bool OnFire(std::vector<Creature*> const& flames, Point at)
{
    return std::ranges::any_of(
        flames, [at](Creature* flame) { return flame->GetExactDist2d(at.x, at.y) < DEVOURING_FLAME_CLEAR_RADIUS; });
}

bool ReadHeldMovers(Player* bot)
{
    if (NearestFlame(bot, DEVOURING_FLAME_CLEAR_RADIUS))
        return true;

    Unit* target = PlayerbotAI::IsMelee(bot) ? CurrentTargetOf(bot) : nullptr;
    return target &&
           OnFire(FlamesAround(bot, DEVOURING_FLAME_CLEAR_RADIUS + bot->GetExactDist2d(target)), At(target));
}

std::vector<Unit*> CloseSentinels(Player* bot)
{
    std::vector<Unit*> sentinels = Hostiles(bot, UNIT_DARK_RUNE_SENTINEL);
    std::erase_if(sentinels, [bot](Unit* sentinel) { return bot->GetDistance2d(sentinel) >= SENTINEL_AVOID_RADIUS; });
    return sentinels;
}

bool IsWhirling(Unit* sentinel)
{
    return sentinel->HasAura(SPELL_SENTINEL_WHIRLWIND) || sentinel->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
}
}

float FlameClearRadius(Player* bot)
{
    bool const holdsAdds = PlayerbotAI::IsMainTank(bot) && IsAirborne(ViewOf(bot).boss);
    return DEVOURING_FLAME_CLEAR_RADIUS * (holdsAdds ? DEVOURING_FLAME_AIRBORNE_TANK_SCALE : 1.0f);
}

std::vector<Creature*> FlamesAround(Player* bot, float radius)
{
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, UNIT_DEVOURING_FLAME, radius);
    std::vector<Creature*> flames(found.begin(), found.end());
    std::erase_if(flames, [](Creature* flame) { return !flame->IsAlive(); });
    return flames;
}

Unit* FlameToLeave(Player* bot) { return ViewOf(bot).boss ? NearestFlame(bot, FlameClearRadius(bot)) : nullptr; }

bool LeaveFlame(RazorscaleMove& act, Player* bot)
{
    Unit* flame = FlameToLeave(bot);
    if (!flame)
        return false;

    constexpr float TURN = RAID_PI / 8.0f;
    constexpr int TURNS_PER_SIDE = 4;
    float const step = std::max(FlameClearRadius(bot) - bot->GetDistance2d(flame) + 1.0f, 1.0f);
    std::vector<Creature*> const flames = FlamesAround(bot, step + DEVOURING_FLAME_CLEAR_RADIUS);
    for (float bearing : Fan(flame->GetAngle(bot), TURN, TURNS_PER_SIDE))
    {
        Point to = Ahead(At(bot), bearing, step);
        float z = bot->GetPositionZ();
        if (bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bot->GetPositionX(), bot->GetPositionY(),
                                                           bot->GetPositionZ(), to.x, to.y, z) &&
            !OnFire(flames, to) &&
            act.MoveTo(bot->GetMapId(), to.x, to.y, z, false, false, true, true, MovementPriority::MOVEMENT_COMBAT))
            return true;
    }

    return act.MoveAway(flame, step);
}

bool FlamesHoldMovers(Player* bot)
{
    return bot->GetMapId() == ULDUAR_MAP_ID && BossStateGateLive(AiOf(bot), ULD_BOSS_RAZORSCALE) &&
           Once(ViewOf(bot).moversHeld, [bot] { return ReadHeldMovers(bot); });
}

bool SentinelTooClose(Player* bot)
{
    return PlayerbotAI::IsRanged(bot) && ViewOf(bot).boss && !CloseSentinels(bot).empty();
}

bool LeaveSentinels(RazorscaleMove& act, Player* bot)
{
    if (!SentinelTooClose(bot))
        return false;

    bool movedAway = false;
    for (Unit* sentinel : CloseSentinels(bot))
        movedAway = act.MoveAway(sentinel, SENTINEL_AVOID_RADIUS) || movedAway;

    return movedAway;
}

Unit* WhirlwindToLeave(Player* bot)
{
    bool const dodges = !PlayerbotAI::IsTank(bot) && ViewOf(bot).boss;
    return dodges ? NearestTo(bot, CloseSentinels(bot), &IsWhirling) : nullptr;
}

bool LeaveWhirlwind(RazorscaleMove& act, Player* bot)
{
    Unit* sentinel = WhirlwindToLeave(bot);
    return sentinel && act.MoveAway(sentinel, SENTINEL_AVOID_RADIUS);
}

bool InFlameBreath(Player* bot)
{
    Unit* boss = ViewOf(bot).boss;
    if (!boss || IsAirborne(boss) || PlayerbotAI::IsMainTank(bot) || PlayerbotAI::IsAssistTankOfIndex(bot, 0))
        return false;

    bool const mayBreathe =
        RazorscaleBossHelper::IsGroundPhaseFor(boss) || boss->HasUnitState(UNIT_STATE_CASTING);
    return mayBreathe && IsBotInFrontalCone(bot, boss, Radians(FLAME_BREATH_CONE_DEG), FLAME_BREATH_RANGE);
}

bool LeaveFlameBreath(RazorscaleMove& act, Player* bot)
{
    if (!InFlameBreath(bot))
        return false;

    Position const to = GetPositionOutsideFrontalCone(bot, ViewOf(bot).boss, Radians(FLAME_BREATH_CONE_DEG));
    return act.MoveTo(bot->GetMapId(), to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false, false, false,
                      true, MovementPriority::MOVEMENT_COMBAT);
}
}
