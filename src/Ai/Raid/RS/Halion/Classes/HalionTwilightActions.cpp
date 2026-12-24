/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTwilightActions.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>
#include <vector>

#include "Group.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "HalionTwilight.h"
#include "MotionMaster.h"
#include "Pet.h"
#include "Playerbots.h"
#include "RSCheats.h"
#include "RSData.h"
#include "RtiTargetValue.h"

using namespace RsHalion;

bool RsHalionCutterAction::Execute(Event /*event*/)
{
    if (bot->HasAura(SPELL_MARK_OF_CONSUMPTION) || bot->HasAura(SPELL_SOUL_CONSUMPTION))
        return false;

    Unit* boss = RsHalionTwilightBoss(botAI);
    if (!boss)
        return false;

    std::vector<std::pair<Unit*, Unit*>> pairs;
    if (!RsHalionCollectOrbPairs(boss, pairs))
        return false;

    if (!RsHalionCutterShouldMove(bot))
        return false;

    if (RsHalionPortalCommit(botAI, bot))
        return false;

    float const bossX = boss->GetPositionX();
    float const bossY = boss->GetPositionY();

    auto nearestBeamDist = [&](float px, float py) -> float
    {
        float best = std::numeric_limits<float>::max();
        for (auto const& pair : pairs)
            best = std::min(best, std::fabs(RsHalionBeamSignedDist(px, py, pair.first, pair.second)));
        return best;
    };

    Player* twilightTank = RsHalionTwilightTank(botAI);

    float const spinSign = RsHalionCutterSpinSign(bot);

    if (twilightTank == bot)
    {
        if (boss->GetVictim() != bot)
            return false;

        float const radius = RS_HALION_CUTTER_FLANK_DIST;
        float const distToBoss = bot->GetExactDist2d(bossX, bossY);
        float const tankAngle = std::atan2(bot->GetPositionY() - bossY, bot->GetPositionX() - bossX);

        if (std::fabs(distToBoss - radius) > 2.0f)
        {
            float const rx = bossX + std::cos(tankAngle) * radius;
            float const ry = bossY + std::sin(tankAngle) * radius;
            if (bot->IsWithinLOS(rx, ry, bot->GetPositionZ()))
                return MoveTo(bot->GetMapId(), rx, ry, bot->GetPositionZ(), false, false, false, true,
                              MovementPriority::MOVEMENT_FORCED, true, false);
        }

        float const trailAngle = RS_HALION_CUTTER_TANK_TRAIL / radius;
        float const tolAngle = RS_HALION_CUTTER_TANK_TRAIL_TOL / radius;

        float bestDist = std::numeric_limits<float>::max();
        float follow = 0.0f;
        for (auto const& pair : pairs)
        {
            float const phi = std::atan2(pair.second->GetPositionY() - pair.first->GetPositionY(),
                                         pair.second->GetPositionX() - pair.first->GetPositionX());
            for (float const c : {phi, phi + static_cast<float>(M_PI)})
            {
                float const targetAngle = c - spinSign * trailAngle;
                float f = spinSign * (targetAngle - tankAngle);
                while (f > static_cast<float>(M_PI))
                    f -= 2.0f * static_cast<float>(M_PI);
                while (f < -static_cast<float>(M_PI))
                    f += 2.0f * static_cast<float>(M_PI);
                if (std::fabs(f) < bestDist)
                {
                    bestDist = std::fabs(f);
                    follow = f;
                }
            }
        }

        if (std::fabs(follow) <= tolAngle)
            return false;

        float const stepLen = 3.0f;
        float const stepAngle = std::min(std::fabs(follow), stepLen / radius);
        float const moveSign = follow >= 0.0f ? spinSign : -spinSign;
        float const moveAngle = tankAngle + moveSign * stepAngle;

        float const moveX = bossX + std::cos(moveAngle) * radius;
        float const moveY = bossY + std::sin(moveAngle) * radius;

        if (nearestBeamDist(moveX, moveY) <= RS_HALION_CUTTER_HALF_WIDTH)
            return false;
        if (!bot->IsWithinLOS(moveX, moveY, bot->GetPositionZ()))
            return false;

        return MoveTo(bot->GetMapId(), moveX, moveY, bot->GetPositionZ(), false, false, false, true,
                      MovementPriority::MOVEMENT_FORCED, true);
    }

    return false;
}

bool RsHalionConsumptionAction::Execute(Event /*event*/)
{
    if (!bot->HasAura(SPELL_MARK_OF_CONSUMPTION) && !bot->HasAura(SPELL_SOUL_CONSUMPTION))
    {
        RsHalionEndConsumptionRun(bot);
        return false;
    }

    if (RsHalionIsPhase3(botAI) && bot->HealthBelowPct(RS_HALION_CONSUMPTION_HOLD_PCT))
    {
        if (bot->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
        {
            bot->GetMotionMaster()->Clear();
            bot->StopMoving();
        }
        return false;
    }

    Unit* boss = RsHalionTwilightBoss(botAI);
    if (!boss)
        return false;

    if (RsHalionStartConsumptionRun(bot) &&
        bot->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
    {
        bot->GetMotionMaster()->Clear();
        bot->StopMoving();
    }

    RsCheatKeepAura(bot, "hal.nitro", RS_SPELL_NITRO_BOOSTS);

    float const bossX = boss->GetPositionX();
    float const bossY = boss->GetPositionY();
    float const distToBoss = bot->GetExactDist2d(bossX, bossY);

    if (distToBoss >= RS_HALION_CONSUMPTION_OUT_DIST - RS_HALION_CONSUMPTION_OUT_REACH)
    {
        RsCheatExpireAuras(bot, "hal.consumptionoff", {SPELL_SOUL_CONSUMPTION, SPELL_MARK_OF_CONSUMPTION});
        return false;
    }

    std::vector<std::pair<Unit*, Unit*>> pairs;
    RsHalionCollectOrbPairs(boss, pairs);

    std::vector<Unit*> pools;
    RsHalionCollectHazardPools(bot, pools);

    auto beamClear = [&](float px, float py) -> bool
    {
        for (auto const& pair : pairs)
            if (std::fabs(RsHalionBeamSignedDist(px, py, pair.first, pair.second)) <= RS_HALION_CUTTER_BOT_CLEAR)
                return false;
        return true;
    };

    bool const startInPool = !RsHalionSpotClearOfPools(pools, bot->GetPositionX(), bot->GetPositionY());

    float const radAngle = distToBoss > 0.01f
        ? std::atan2(bot->GetPositionY() - bossY, bot->GetPositionX() - bossX)
        : 0.0f;
    float const stepArc = static_cast<float>(M_PI) / 36.0f;

    bool moveResult = false;
    auto tryReachOut = [&](bool needBeamClear, bool needPoolClear, bool needPathClear) -> bool
    {
        for (int i = 0; i <= 24; ++i)
        {
            for (float const sign : {1.0f, -1.0f})
            {
                float const a = radAngle + sign * stepArc * static_cast<float>(i);
                float const goalX = bossX + std::cos(a) * RS_HALION_CONSUMPTION_OUT_DIST;
                float const goalY = bossY + std::sin(a) * RS_HALION_CONSUMPTION_OUT_DIST;

                if (needBeamClear && !beamClear(goalX, goalY))
                    continue;
                if (needPoolClear && !RsHalionSpotClearOfPools(pools, goalX, goalY))
                    continue;

                float const dx = goalX - bot->GetPositionX();
                float const dy = goalY - bot->GetPositionY();
                float const dist = std::sqrt(dx * dx + dy * dy);
                float const stepLen = std::min(RS_HALION_CONSUMPTION_STEP, dist);
                float const moveX = dist < 0.01f ? goalX : bot->GetPositionX() + (dx / dist) * stepLen;
                float const moveY = dist < 0.01f ? goalY : bot->GetPositionY() + (dy / dist) * stepLen;

                if (needBeamClear && !beamClear(moveX, moveY))
                    continue;
                if (needPoolClear && !RsHalionSpotClearOfPools(pools, moveX, moveY))
                    continue;
                if (needPathClear && !startInPool &&
                    !RsHalionPathClearOfPools(pools, bot->GetPositionX(), bot->GetPositionY(), moveX, moveY))
                    continue;
                if (!bot->IsWithinLOS(moveX, moveY, bot->GetPositionZ()))
                    continue;

                moveResult = MoveTo(bot->GetMapId(), moveX, moveY, bot->GetPositionZ(), false, false, false,
                                    true, MovementPriority::MOVEMENT_FORCED);
                return true;
            }
        }
        return false;
    };

    if (tryReachOut(true, true, true) || tryReachOut(true, true, false) ||
        tryReachOut(true, false, false) || tryReachOut(false, false, false))
        return moveResult;

    return false;
}

bool RsHalionHealConsumptionAction::Execute(Event /*event*/)
{
    Player* target = RsHalionConsumptionHealTarget(botAI);
    if (!target)
        return false;

    if (bot->GetExactDist2d(target) > 36.0f)
        return MoveTo(bot->GetMapId(), target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                      false, false, false, false, MovementPriority::MOVEMENT_COMBAT);

    switch (bot->getClass())
    {
        case CLASS_PRIEST:
            return botAI->CastSpell("flash heal", target) || botAI->CastSpell("greater heal", target) ||
                   botAI->CastSpell("renew", target);
        case CLASS_DRUID:
            return botAI->CastSpell("regrowth", target) || botAI->CastSpell("nourish", target) ||
                   botAI->CastSpell("rejuvenation", target);
        case CLASS_SHAMAN:
            return botAI->CastSpell("lesser healing wave", target) || botAI->CastSpell("healing wave", target) ||
                   botAI->CastSpell("riptide", target);
        case CLASS_PALADIN:
            return botAI->CastSpell("flash of light", target) || botAI->CastSpell("holy light", target);
        default:
            break;
    }

    return false;
}

bool RsHalionP2TankPositionAction::Execute(Event /*event*/)
{
    if (RsHalionTwilightTank(botAI) != bot || !RsHalionInTwilight(bot))
        return false;

    Unit* boss = RsHalionTwilightBoss(botAI);
    if (!boss)
        return false;

    if (bot->GetTarget() != boss->GetGUID())
        bot->SetTarget(boss->GetGUID());

    if (Group* group = bot->GetGroup())
    {
        if (group->GetTargetIcon(RtiTargetValue::crossIndex) != boss->GetGUID())
            group->SetTargetIcon(RtiTargetValue::crossIndex, bot->GetGUID(), boss->GetGUID());
    }

    RsCheatAddThreat(botAI, "hal.twithreat", boss);
    RsCheatFixate(botAI, "hal.twifixate", boss);

    context->GetValue<std::string>("rti")->Set("cross");

    float const distToBoss = bot->GetExactDist2d(boss->GetPositionX(), boss->GetPositionY());
    if (std::fabs(distToBoss - RS_HALION_CUTTER_FLANK_DIST) > 2.0f)
    {
        float const tankAngle = std::atan2(bot->GetPositionY() - boss->GetPositionY(),
                                           bot->GetPositionX() - boss->GetPositionX());
        float const rx = boss->GetPositionX() + std::cos(tankAngle) * RS_HALION_CUTTER_FLANK_DIST;
        float const ry = boss->GetPositionY() + std::sin(tankAngle) * RS_HALION_CUTTER_FLANK_DIST;
        if (bot->IsWithinLOS(rx, ry, bot->GetPositionZ()))
            return MoveTo(bot->GetMapId(), rx, ry, bot->GetPositionZ(), false, false, false, false,
                          MovementPriority::MOVEMENT_COMBAT, true, false);
    }

    return false;
}

bool RsHalionP2AvoidConesAction::Execute(Event /*event*/)
{
    if (RsHalionTwilightTank(botAI) == bot)
        return false;

    Unit* boss = RsHalionTwilightBoss(botAI);
    if (!boss)
        return false;

    if (RsHalionPortalCommit(botAI, bot))
        return false;

    if (RsHalionCutterShouldMove(bot) && RsHalionDropPortalTarget(bot) &&
        bot->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
    {
        bot->GetMotionMaster()->Clear();
        bot->StopMoving();
    }

    if (!PlayerbotAI::IsTank(bot) && RsHalionRealmThrottled(botAI, bot) &&
        (RsHalionLeadingTooMuch(botAI, bot) || RsHalionInThrottledHalf(bot)))
    {
        if (bot->GetVictim())
            bot->AttackStop();
        if (Pet* pet = bot->GetPet())
            if (pet->GetVictim())
                pet->AttackStop();
    }

    if (PlayerbotAI::IsTank(bot))
    {
        Player* twilightTank = RsHalionTwilightTank(botAI);
        if (!twilightTank)
            return false;
        if (bot->GetExactDist2d(twilightTank) <= 2.0f)
            return false;
        return MoveTo(bot->GetMapId(), twilightTank->GetPositionX(), twilightTank->GetPositionY(),
                      twilightTank->GetPositionZ(), false, false, false, false,
                      MovementPriority::MOVEMENT_COMBAT);
    }

    context->GetValue<std::string>("rti")->Set("cross");

    Player* tank = RsHalionTwilightTank(botAI);
    if (!tank)
        return false;

    std::vector<std::pair<Unit*, Unit*>> pairs;
    bool const singleCutter = RsHalionCollectOrbPairs(boss, pairs) && pairs.size() == 1;
    bool const cutterFiring = RsHalionCutterActive(bot);

    if (RsHalionCutterBeamDanger(botAI, bot) && singleCutter && cutterFiring)
    {
        bot->CastStop();

        Unit* na = pairs[0].first;
        Unit* nb = pairs[0].second;
        float const nearestSigned = RsHalionBeamSignedDist(bot->GetPositionX(), bot->GetPositionY(), na, nb);
        float const nearest = std::fabs(nearestSigned);
        float const ex = nb->GetPositionX() - na->GetPositionX();
        float const ey = nb->GetPositionY() - na->GetPositionY();
        float const elen = std::sqrt(ex * ex + ey * ey);
        if (elen > 0.01f)
        {
            float const side = nearestSigned >= 0.0f ? 1.0f : -1.0f;
            float const nx = side * ey / elen;
            float const ny = side * -ex / elen;
            float const clear = RS_HALION_CUTTER_DANGER + RS_HALION_CUTTER_MARGIN;
            float const stepLen = std::max(clear - nearest, RS_HALION_P2_STEP);
            float const moveX = bot->GetPositionX() + nx * stepLen;
            float const moveY = bot->GetPositionY() + ny * stepLen;
            if (bot->IsWithinLOS(moveX, moveY, bot->GetPositionZ()))
                return MoveTo(bot->GetMapId(), moveX, moveY, bot->GetPositionZ(), false, false, false,
                              true, MovementPriority::MOVEMENT_FORCED, true);
        }
    }

    bool const lockedClass = bot->getClass() == CLASS_ROGUE || bot->getClass() == CLASS_WARRIOR;
    bool const loose = RsHalionCutterShouldMove(bot) &&
        !lockedClass &&
        !RsHalionCutterBeamDanger(botAI, bot);

    if (loose && bot->IsNonMeleeSpellCast(false, false, true))
        return false;

    if (RsHalionCutterBeamDanger(botAI, bot) && cutterFiring)
        bot->CastStop();

    float const bossX = boss->GetPositionX();
    float const bossY = boss->GetPositionY();
    float const bossToTank = std::atan2(tank->GetPositionY() - bossY, tank->GetPositionX() - bossX);
    float const radius = PlayerbotAI::IsMelee(bot) ? RS_HALION_P2_MELEE_DIST : RS_HALION_P2_RANGED_DIST;
    float slotAngle = bossToTank + static_cast<float>(M_PI) * 95.0f / 180.0f;

    if (singleCutter && cutterFiring)
    {
        float const clear = RS_HALION_CUTTER_DANGER + RS_HALION_CUTTER_MARGIN;
        auto slotClear = [&](float ang) -> bool
        {
            float const sx = bossX + std::cos(ang) * radius;
            float const sy = bossY + std::sin(ang) * radius;
            return std::fabs(RsHalionBeamSignedDist(sx, sy, pairs[0].first, pairs[0].second)) > clear;
        };

        if (!slotClear(slotAngle))
        {
            float const stepArc = static_cast<float>(M_PI) / 18.0f;
            for (int i = 1; i <= 18; ++i)
            {
                if (slotClear(slotAngle + stepArc * static_cast<float>(i)))
                {
                    slotAngle += stepArc * static_cast<float>(i);
                    break;
                }
                if (slotClear(slotAngle - stepArc * static_cast<float>(i)))
                {
                    slotAngle -= stepArc * static_cast<float>(i);
                    break;
                }
            }
        }
    }

    float const targetX = bossX + std::cos(slotAngle) * radius;
    float const targetY = bossY + std::sin(slotAngle) * radius;

    float const dx = targetX - bot->GetPositionX();
    float const dy = targetY - bot->GetPositionY();
    float const dist = std::sqrt(dx * dx + dy * dy);
    if (dist <= (loose ? RS_HALION_P2_STEP : 1.0f))
        return false;

    float const botZ = bot->GetPositionZ();
    auto losOk = [&](float x, float y) -> bool
    {
        return bot->IsWithinLOS(x, y, botZ) || bot->IsWithinLOS(x, y, botZ + 2.0f) ||
               bot->IsWithinLOS(x, y, botZ - 2.0f);
    };

    float const stepLen = std::min(dist, RS_HALION_P2_STEP);
    float const moveX = bot->GetPositionX() + (dx / dist) * stepLen;
    float const moveY = bot->GetPositionY() + (dy / dist) * stepLen;

    if (losOk(moveX, moveY))
        return MoveTo(bot->GetMapId(), moveX, moveY, botZ, false, false, false, false,
                      MovementPriority::MOVEMENT_FORCED, true);

    float const toBossX = bossX - bot->GetPositionX();
    float const toBossY = bossY - bot->GetPositionY();
    float const toBossLen = std::sqrt(toBossX * toBossX + toBossY * toBossY);
    if (toBossLen < 0.01f)
        return false;

    float const radialStep = std::min(toBossLen, RS_HALION_P2_STEP);
    float const radialX = bot->GetPositionX() + (toBossX / toBossLen) * radialStep;
    float const radialY = bot->GetPositionY() + (toBossY / toBossLen) * radialStep;
    if (!losOk(radialX, radialY))
        return false;

    return MoveTo(bot->GetMapId(), radialX, radialY, botZ, false, false, false, false,
                  MovementPriority::MOVEMENT_FORCED, true);
}
