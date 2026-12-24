/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhysicalActions.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

#include "Group.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Playerbots.h"
#include "RSCheats.h"
#include "RtiTargetValue.h"

using namespace RsHalion;

bool RsHalionStartPositionAction::Execute(Event /*event*/)
{
    if (RsHalionBossTank(botAI) == bot)
        return false;

    Unit* boss = RsHalionPhase1Boss(botAI);
    if (!boss || !boss->HealthAbovePct(99))
        return false;

    if (bot->GetExactDist2d(RS_HALION_METEOR_SPOT_A.GetPositionX(), RS_HALION_METEOR_SPOT_A.GetPositionY()) <=
        RS_HALION_METEOR_REACH)
        return false;

    return MoveTo(bot->GetMapId(), RS_HALION_METEOR_SPOT_A.GetPositionX(), RS_HALION_METEOR_SPOT_A.GetPositionY(),
                  RS_HALION_METEOR_SPOT_A.GetPositionZ(), false, false, false, true,
                  MovementPriority::MOVEMENT_COMBAT);
}

bool RsHalionCombustionAction::Execute(Event /*event*/)
{
    if (RsHalionHasCombustion(bot) && RsHalionCombustionAtSpot(bot))
    {
        RsCheatExpireAuras(bot, "hal.combustionoff", {SPELL_FIERY_COMBUSTION, SPELL_MARK_OF_COMBUSTION});
        return false;
    }

    if (RsHalionBossTank(botAI) == bot)
        return false;

    if (!RsHalionHasCombustion(bot))
    {
        if (RsHalionCombustionReturning(bot))
        {
            Position const& rally = RsHalionMeteorSpot(bot);
            return MoveTo(bot->GetMapId(), rally.GetPositionX(), rally.GetPositionY(), rally.GetPositionZ(),
                          false, false, false, true, MovementPriority::MOVEMENT_FORCED);
        }
        return false;
    }

    RsCheatKeepAura(bot, "hal.nitro", RS_SPELL_NITRO_BOOSTS);

    Position const& spot = RsHalionCombustionSpot(bot);

    if (bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) <= RS_HALION_COMBUSTION_REACH)
        return false;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                  false, false, false, true, MovementPriority::MOVEMENT_FORCED);
}

bool RsHalionMeteorAction::Execute(Event /*event*/)
{
    if (PlayerbotAI::IsTank(bot) && !RsHalionAssistTankAsMelee(botAI))
        return false;

    if (!RsHalionAnyPhysicalBoss(botAI))
        return false;

    if (!RsHalionMeteorShouldRally(bot))
        return false;

    bot->CastStop();
    botAI->Reset();

    Position const& target = RsHalionMeteorSpot(bot);
    Position const& mid = RS_HALION_METEOR_MID;

    float const distToTarget = bot->GetExactDist2d(target.GetPositionX(), target.GetPositionY());
    float const midToTarget = mid.GetExactDist2d(target.GetPositionX(), target.GetPositionY());
    float const distToMid = bot->GetExactDist2d(mid.GetPositionX(), mid.GetPositionY());

    Position const& leg = (distToMid > RS_HALION_METEOR_REACH && distToTarget > midToTarget) ? mid : target;

    return MoveTo(bot->GetMapId(), leg.GetPositionX(), leg.GetPositionY(), leg.GetPositionZ(),
                  false, false, false, true, MovementPriority::MOVEMENT_FORCED, true);
}

bool RsHalionTankPositionAction::Execute(Event /*event*/)
{
    if (RsHalionBossTank(botAI) != bot)
        return false;

    Unit* boss = RsHalionAnyPhysicalBoss(botAI);
    if (!boss || !boss->IsInCombat())
        return false;

    context->GetValue<std::string>("rti")->Set("skull");

    if (bot->GetTarget() != boss->GetGUID())
        bot->SetTarget(boss->GetGUID());

    std::vector<Unit*> adds;
    RsHalionCollectAdds(botAI, adds);

    for (Unit* add : adds)
        RsCheatForceThreat(botAI, "hal.addthreat", add);

    if (Group* group = bot->GetGroup())
    {
        Unit* skullTarget = nullptr;

        Unit* current = ObjectAccessor::GetUnit(*bot, group->GetTargetIcon(RtiTargetValue::skullIndex));
        bool const currentIsAliveAdd = current && current->IsAlive() &&
            std::find(adds.begin(), adds.end(), current) != adds.end();

        if (currentIsAliveAdd)
        {
            skullTarget = current;
        }
        else if (!adds.empty())
        {
            for (Unit* add : adds)
            {
                if (add->GetEntry() == NPC_LIVING_INFERNO)
                {
                    skullTarget = add;
                    break;
                }
            }
            if (!skullTarget)
            {
                float best = std::numeric_limits<float>::max();
                for (Unit* add : adds)
                {
                    float const d = bot->GetExactDist2d(add);
                    if (d < best)
                    {
                        best = d;
                        skullTarget = add;
                    }
                }
            }
        }
        else
        {
            skullTarget = boss;
        }

        if (skullTarget && group->GetTargetIcon(RtiTargetValue::skullIndex) != skullTarget->GetGUID())
            group->SetTargetIcon(RtiTargetValue::skullIndex, bot->GetGUID(), skullTarget->GetGUID());

        if (!adds.empty())
        {
            if (group->GetTargetIcon(RtiTargetValue::starIndex) != boss->GetGUID())
                group->SetTargetIcon(RtiTargetValue::starIndex, bot->GetGUID(), boss->GetGUID());
        }
        else if (!group->GetTargetIcon(RtiTargetValue::starIndex).IsEmpty())
        {
            group->SetTargetIcon(RtiTargetValue::starIndex, bot->GetGUID(), ObjectGuid::Empty);
        }
    }

    RsCheatAddThreat(botAI, "hal.threat", boss);

    bool const committed = RsHalionTankMeteorCommitted(botAI);
    Position const& home = committed ? RS_HALION_TANK_METEOR_SPOT : RS_HALION_TANK_POSITION;

    if (bot->GetExactDist2d(home) > 1.0f)
    {
        if (committed)
        {
            bot->CastStop();
            RsCheatKeepAura(bot, "hal.nitro", RS_SPELL_NITRO_BOOSTS);
        }

        return MoveTo(bot->GetMapId(), home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(),
                      false, false, false, true, MovementPriority::MOVEMENT_FORCED, true, false);
    }

    bot->SetFacingToObject(boss);

    return false;
}

bool RsHalionAvoidConesAction::Execute(Event /*event*/)
{
    if (PlayerbotAI::IsMainTank(bot))
        return false;

    if (PlayerbotAI::IsTank(bot) && !RsHalionAssistTankAsMelee(botAI))
        return false;

    Unit* boss = RsHalionAnyPhysicalBoss(botAI);
    if (!boss)
        return false;

    bool const melee = PlayerbotAI::IsMelee(bot);
    bool const addsUp = RsHalionAnyAddAlive(botAI);

    if (!PlayerbotAI::IsTank(bot) && !addsUp && RsHalionRealmThrottled(botAI, bot) &&
        (RsHalionLeadingTooMuch(botAI, bot) || RsHalionInThrottledHalf(bot)))
    {
        if (bot->GetVictim())
            bot->AttackStop();
        if (Pet* pet = bot->GetPet())
            if (pet->GetVictim())
                pet->AttackStop();
    }

    if (melee && addsUp)
        context->GetValue<std::string>("rti")->Set("star");
    else
        context->GetValue<std::string>("rti")->Set("skull");

    if (melee && bot->GetTarget() != boss->GetGUID())
        bot->SetTarget(boss->GetGUID());

    float const bossX = boss->GetPositionX();
    float const bossY = boss->GetPositionY();

    Position const& spot = RsHalionStandsAtSpotA(bot) ? RS_HALION_METEOR_SPOT_A : RS_HALION_METEOR_SPOT_B;

    if (bot->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) <= RS_HALION_LINE_LEASH)
        return false;

    float const lineX = spot.GetPositionX() - bossX;
    float const lineY = spot.GetPositionY() - bossY;
    float const lineLen = std::sqrt(lineX * lineX + lineY * lineY);
    if (lineLen < 0.01f)
        return false;

    float const ux = lineX / lineLen;
    float const uy = lineY / lineLen;

    float const minDist = melee ? RS_HALION_LINE_MELEE_MIN : RS_HALION_LINE_RANGED_MIN;
    float const maxDist = melee ? RS_HALION_LINE_MELEE_MAX : RS_HALION_LINE_RANGED_MAX;

    float const distToBoss = bot->GetExactDist2d(bossX, bossY);

    float const botDX = bot->GetPositionX() - bossX;
    float const botDY = bot->GetPositionY() - bossY;
    float const along = botDX * ux + botDY * uy;
    float const offset = std::fabs(botDX * uy - botDY * ux);

    bool const onLine = along > 0.0f && offset <= RS_HALION_LINE_OFFSET_OK;
    bool const inBand = distToBoss >= minDist && distToBoss <= maxDist;

    if (onLine && inBand)
        return false;

    float desired = distToBoss;
    if (desired < minDist)
        desired = minDist;
    else if (desired > maxDist)
        desired = maxDist;

    float const moveX = bossX + ux * desired;
    float const moveY = bossY + uy * desired;

    if (!bot->IsWithinLOS(moveX, moveY, bot->GetPositionZ()))
        return false;

    return MoveTo(bot->GetMapId(), moveX, moveY, bot->GetPositionZ(), false, false, false, false,
                  MovementPriority::MOVEMENT_COMBAT, true);
}
