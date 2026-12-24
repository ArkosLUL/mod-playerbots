/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSHARED_H
#define PLAYERBOTS_RSSHARED_H

#include <vector>

#include "PlayerbotAI.h"
#include "Playerbots.h"

class Action;

template <typename Pred>
void RsCollectTargets(PlayerbotAI* botAI, std::vector<Unit*>& out, Pred pred)
{
    GuidVector const targets = botAI->GetAiObjectContext()->GetValue<GuidVector>("possible targets no los")->Get();
    for (ObjectGuid const& guid : targets)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->IsAlive() && pred(unit))
            out.push_back(unit);
    }
}

template <typename Pred>
Unit* RsFindTarget(PlayerbotAI* botAI, Pred pred)
{
    GuidVector const targets = botAI->GetAiObjectContext()->GetValue<GuidVector>("possible targets no los")->Get();
    for (ObjectGuid const& guid : targets)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (unit && unit->IsAlive() && pred(unit))
            return unit;
    }
    return nullptr;
}

bool RsReleaseIfFollowing(Player* bot);
bool RsIsDesignatedMarker(Player* bot);
void RsUpdateSkullMarker(Player* bot, Unit* priorityAdd);
float RsAngleDiff(float a, float b);
bool RsSpotInFrontArc(Unit* caster, float x, float y, float range);
bool RsCastClassTaunt(PlayerbotAI* botAI, Player* bot, Unit* target, char const* threatKey, char const* tauntKey);
bool RsIsAoeDamageAction(Action* action);

#endif
