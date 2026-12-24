/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionPhaseThreeActions.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "GameObject.h"
#include "HalionCommon.h"
#include "HalionPhaseThree.h"
#include "HalionState.h"
#include "HalionTwilight.h"
#include "MotionMaster.h"
#include "Playerbots.h"
#include "RSCheats.h"
#include "RSData.h"

using namespace RsHalion;

bool RsHalionEnterPortalAction::Execute(Event /*event*/)
{
    if (PlayerbotAI::IsMainTank(bot))
        return false;

    Unit* physBoss = RsHalionAnyPhysicalBoss(botAI);
    bool const phase3 = physBoss != nullptr && !physBoss->HealthAbovePct(50);

    bool p3TwilightExit = false;
    if (RsHalionInTwilight(bot))
    {
        Unit* twilightBoss = RsHalionTwilightBoss(botAI);
        bool const tBossLow = twilightBoss != nullptr && !twilightBoss->HealthAbovePct(50);
        if (!tBossLow || RsHalionP3TwilightAssigned(bot))
            return false;

        if (RsHalionHasConsumption(bot))
            return false;

        if (!RsHalionPortalCommit(botAI, bot))
            return false;

        p3TwilightExit = true;
    }
    else if (RsHalionPortalHeldForAdds(botAI))
    {
        if (RsHalionFirstCrosser(botAI) == bot)
        {
            uint32 const remaining = RsHalionPortalAddHoldRemainingMs(botAI);
            uint32 const shown = (remaining + 999) / 1000 + 2;

            if (ShowPortalCountdown(bot, shown))
                botAI->Yell(std::to_string(shown));
        }
        return false;
    }

    GameObject* portal = RsHalionPortalTarget(botAI);
    if (!portal)
        return false;

    bool const isFirstCrosser = (p3TwilightExit || phase3) ? false : (RsHalionFirstCrosser(botAI) == bot);
    if (!isFirstCrosser && !p3TwilightExit && !phase3)
    {
        Player* firstCrosser = RsHalionFirstCrosser(botAI);
        if (!firstCrosser || !RsHalionInTwilight(firstCrosser))
            return false;

        if (!RsHalionPortalSeenLongEnough(bot))
            return false;
    }

    float const distToPortal = bot->GetExactDist2d(portal->GetPositionX(), portal->GetPositionY());

    if (distToPortal > INTERACTION_DISTANCE - 0.5f)
    {
        float goalX = portal->GetPositionX();
        float goalY = portal->GetPositionY();

        std::vector<Unit*> pools;
        RsHalionCollectHazardPools(bot, pools);
        if (!pools.empty())
        {
            float const dx = goalX - bot->GetPositionX();
            float const dy = goalY - bot->GetPositionY();
            float const len = std::sqrt(dx * dx + dy * dy);
            if (len > 0.01f)
            {
                float const ux = dx / len;
                float const uy = dy / len;
                float const probe = std::min(len, RS_HALION_CONSUMPTION_STEP);
                float const aheadX = bot->GetPositionX() + ux * probe;
                float const aheadY = bot->GetPositionY() + uy * probe;

                if (!RsHalionSpotClearOfPools(pools, aheadX, aheadY))
                {
                    bool routed = false;
                    for (float const deg : {35.0f, -35.0f, 60.0f, -60.0f, 90.0f, -90.0f})
                    {
                        float const a = std::atan2(uy, ux) + deg * static_cast<float>(M_PI) / 180.0f;
                        float const sideX = bot->GetPositionX() + std::cos(a) * probe;
                        float const sideY = bot->GetPositionY() + std::sin(a) * probe;
                        if (RsHalionSpotClearOfPools(pools, sideX, sideY) &&
                            bot->IsWithinLOS(sideX, sideY, bot->GetPositionZ()))
                        {
                            goalX = sideX;
                            goalY = sideY;
                            routed = true;
                            break;
                        }
                    }
                    if (!routed)
                        return false;
                }
            }
        }

        if (p3TwilightExit && RsHalionCutterShouldMove(bot) && !bot->HasAura(RS_SPELL_MAGIC_BARRIER))
            RsCheatBarrierFor(botAI, "hal.portalbarrier", 5000);

        return MoveTo(bot->GetMapId(), goalX, goalY, portal->GetPositionZ(),
                      false, false, false, false, MovementPriority::MOVEMENT_FORCED);
    }

    RsHalionDropPortalTarget(bot);
    botAI->RemoveShapeshift();
    bot->GetMotionMaster()->Clear();
    bot->StopMoving();
    bot->SetFacingToObject(portal);

    portal->Use(bot);

    if (p3TwilightExit)
        RsCheatDropAura(bot, "hal.realmexit", SPELL_TWILIGHT_REALM);

    if (!p3TwilightExit && !phase3)
        RsCheatBarrierFor(botAI, "hal.portalbarrier", 5000);

    return true;
}
