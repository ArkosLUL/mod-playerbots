/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusCommon.h"

#include "Playerbots.h"
#include "RSData.h"
#include "RSShared.h"

namespace RsBaltharus
{
namespace
{
constexpr float RS_BALTHARUS_FRONT_RANGE = 16.0f;
}

std::vector<Unit*> RsBaltharusCasters(PlayerbotAI* botAI)
{
    std::vector<Unit*> casters;

    if (Unit* boss = botAI->GetAiObjectContext()->GetValue<Unit*>("find target", "baltharus the warborn")->Get())
        casters.push_back(boss);

    RsCollectTargets(botAI, casters,
                     [](Unit* unit) { return unit->GetEntry() == NPC_BALTHARUS_THE_WARBORN_CLONE; });

    return casters;
}

bool RsBaltharusSpotInFrontOfAny(std::vector<Unit*> const& casters, float x, float y)
{
    for (Unit* caster : casters)
        if (RsSpotInFrontArc(caster, x, y, RS_BALTHARUS_FRONT_RANGE))
            return true;
    return false;
}
}
