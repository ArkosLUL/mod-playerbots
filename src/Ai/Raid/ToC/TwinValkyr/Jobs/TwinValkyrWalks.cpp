/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrWalks.h"

#include <algorithm>
#include <cmath>

#include "AiObjectContext.h"
#include "LastMovementValue.h"
#include "Spell.h"
#include "TwinValkyrOrbs.h"
#include "TwinValkyrState.h"
#include "TwinValkyrVortex.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr uint32 STALLED_WALK_MS = 500;
constexpr float SAME_WALK_DESTINATION = 1.0f;
constexpr float CAMP_FLOOR_TOLERANCE = 3.0f;
constexpr int32 WALK_CHANNEL_WAIT_MS = 1500;
constexpr uint32 ORB_WAIT_MS = 3000;
constexpr uint32 ORB_WAIT_GAP_MS = 2000;
constexpr float HEAL_STOP_RANGE = 40.0f;
constexpr float HEAL_STOP_PCT = 35.0f;

bool LongChannel(Player* bot)
{
    Spell* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    return channel && channel->getState() == SPELL_STATE_CASTING &&
           channel->GetCastTimeRemaining() > WALK_CHANNEL_WAIT_MS;
}

bool CriticalAllyNear(Player* bot)
{
    return std::ranges::any_of(LivingRaiders(bot),
                               [bot](Player* member)
                               {
                                   return member->GetHealthPct() < HEAL_STOP_PCT &&
                                          bot->GetExactDist2d(member) <= HEAL_STOP_RANGE;
                               });
}

bool WaitsOn(TwinWaitBudget& budget, uint32 now)
{
    if (!budget.lastMs || getMSTimeDiff(budget.lastMs, now) > ORB_WAIT_GAP_MS)
        budget.sinceMs = now;

    budget.lastMs = now;
    return getMSTimeDiff(budget.sinceMs, now) <= ORB_WAIT_MS;
}

char const* WaitReason(Player* bot, Position const& to, TwinEssenceReason reason, TwinColour swap,
                       TwinWaitBudget& budget)
{
    bool const vortex = reason == TwinEssenceReason::Vortex;
    if (vortex && !VortexWalkFits(bot, bot->GetExactDist2d(to)))
        return nullptr;

    bool const swaps = swap != TwinColour::None;
    TwinOrbs const threats = Threats(bot, ViewOf(bot).held);
    float const stand = ClosestPass(bot, threats, bot->GetPosition());
    if (!swaps && !vortex && stand >= TWIN_ORB_SAFE_PASS && PlayerbotAI::IsHeal(bot) && CriticalAllyNear(bot))
        return "heal";

    float const moved =
        swaps ? ClosestPass(bot, Threats(bot, swap), bot->GetPosition()) : ClosestPass(bot, threats, to);
    if (moved >= TWIN_ORB_SAFE_PASS || moved >= stand || !WaitsOn(budget, getMSTime()))
        return nullptr;

    return swaps ? "swap" : "orb";
}
}

LastMovement& BookedWalk(Player* bot)
{
    return AiOf(bot)->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
}

void ReleaseWalk(Player* bot, Position const& to, bool dropOther)
{
    LastMovement& last = BookedWalk(bot);
    if (!last.msTime)
        return;

    bool const stalled = !bot->isMoving() && getMSTimeDiff(last.msTime, getMSTime()) > STALLED_WALK_MS;
    if (stalled || (dropOther && last.lastMoveShort.GetExactDist2d(to) > SAME_WALK_DESTINATION))
        last.clear();
}

Position CampFloor(Player* bot, Position const& spot)
{
    float const ground = bot->GetMapWaterOrGroundLevel(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ());
    if (std::fabs(ground - spot.GetPositionZ()) > CAMP_FLOOR_TOLERANCE)
        return spot;

    return Position(spot.GetPositionX(), spot.GetPositionY(), ground);
}

void StopPinningCast(Player* bot, bool atOnce)
{
    if (bot->IsMovementPreventedByCasting() && (atOnce || LongChannel(bot)))
        bot->InterruptNonMeleeSpells(true);
}

std::optional<bool> WaitFor(Player* bot, Position const& to, TwinEssenceReason reason, TwinColour swap,
                            TwinWaitBudget& budget)
{
    char const* const wait = WaitReason(bot, to, reason, swap, budget);
    NoteDerived(bot, "tv.wait", wait ? wait : "none");
    if (!wait)
        return std::nullopt;

    if (bot->isMoving())
        bot->StopMoving();

    BookedWalk(bot).clear();
    return !PlayerbotAI::IsHeal(bot) && !OrbThreatens(bot);
}
}
