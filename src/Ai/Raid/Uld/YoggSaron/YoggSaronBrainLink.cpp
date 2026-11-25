/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronBrainLink.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <limits>
#include <list>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "AiObjectContext.h"
#include "CellImpl.h"
#include "Creature.h"
#include "DBCEnums.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "InstanceScript.h"
#include "Item.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidHumanTankCall.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThreatManager.h"
#include "Timer.h"
#include "UldEncounterGate.h"
#include "UldHardMode.h"
#include "Unit.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "YoggSaronCommon.h"

namespace UldYoggSaron
{
namespace
{
struct YoggSaronBrainLinkPair
{
    ObjectGuid owner;
    ObjectGuid partner;
    uint32 seenMs = 0;
};

RaidInstanceState<std::vector<YoggSaronBrainLinkPair>> yoggSaronBrainLinkPairs;
}

void YoggSaronNoteBrainLinkPair(Unit* owner, Unit* partner)
{
    if (!owner || !partner || owner == partner)
        return;

    uint32 const now = getMSTime();
    std::vector<YoggSaronBrainLinkPair>& pairs = yoggSaronBrainLinkPairs.For(owner->GetInstanceId());

    for (YoggSaronBrainLinkPair& pair : pairs)
    {
        if (pair.owner == owner->GetGUID())
        {
            pair.partner = partner->GetGUID();
            pair.seenMs = now;
            return;
        }
    }

    pairs.push_back(YoggSaronBrainLinkPair{owner->GetGUID(), partner->GetGUID(), now});
}

Player* YoggSaronBrainLinkTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();

    if (bot->GetPositionZ() < ULDUAR_YOGG_SARON_BOSS_ROOM_AXIS_Z_PATHING_ISSUE_DETECT)
        return nullptr;

    uint32 const now = getMSTime();
    std::vector<YoggSaronBrainLinkPair>& pairs = yoggSaronBrainLinkPairs.For(bot->GetInstanceId());

    pairs.erase(std::remove_if(pairs.begin(), pairs.end(),
                               [now](YoggSaronBrainLinkPair const& pair)
                               { return getMSTimeDiff(pair.seenMs, now) > ULDUAR_YOGG_SARON_BRAIN_LINK_PAIR_TTL_MS; }),
                pairs.end());

    ObjectGuid other;
    for (YoggSaronBrainLinkPair const& pair : pairs)
    {
        if (pair.owner == bot->GetGUID())
            other = pair.partner;
        else if (pair.partner == bot->GetGUID())
            other = pair.owner;
    }

    Player* partner = other ? ObjectAccessor::FindPlayer(other) : nullptr;
    if (partner && (!partner->IsAlive() || partner->GetMapId() != bot->GetMapId()))
        partner = nullptr;

    bool const tooFar = partner && bot->GetExactDist2d(partner) > ULDUAR_YOGG_SARON_BRAIN_LINK_CLOSE;

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "yogg.brainlink", !partner ? "none" : (tooFar ? "closing" : "clear"));

    return tooFar ? partner : nullptr;
}
}
