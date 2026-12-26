/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSSTATE_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "FactionChampionsCommon.h"
#include "FactionChampionsGripChain.h"
#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"

class Player;
class PlayerbotAI;
class Unit;

namespace ToCFactionChampionsFight
{
struct Champion
{
    ObjectGuid guid;
    ChampionKind kind = ChampionKind::None;
    Point at;
    float healthPct = 0.0f;
    float packDist = 0.0f;
    uint32 ccAura = 0;
    bool inCombat = false;
    bool touchable = false;
    bool disarmed = false;
    bool pulled = false;
    bool escapee = false;
    bool covered = false;
    bool iced = false;

    bool Heals() const { return IsHealer(kind); }
};

struct TrackPoint
{
    uint32 ms = 0;
    Point at;
};

struct CcDuty
{
    ObjectGuid target;
    uint32 spellId = 0;
    uint32 sinceMs = 0;
    bool walk = false;
};

struct FactionChampionsState
{
    RaidObs::ObsValue<ObjectGuid> killTarget{"fc.kill"};
    RaidObs::ObsGuidMap<ObjectGuid> ccTargets{"fc.cc"};
    RaidObs::ObsGuidMap<uint32> ccAuras{"fc.ccaura"};
    RaidObs::ObsValue<ObjectGuid> danger{"fc.danger"};

    uint32 memoMs = 0;
    bool memoValid = false;
    bool live = false;
    uint32 liveSinceMs = 0;
    Position packCentre;
    std::vector<Champion> champions;
    ObjectGuid suspended;
    ObjectGuid skulled;
    ObjectGuid outOnce;
    std::unordered_map<ObjectGuid, std::vector<TrackPoint>> tracks;
    std::unordered_set<ObjectGuid> gripped;
    std::unordered_map<ObjectGuid, CcDuty> ccDuties;
    RaidObs::ObsGuidMap<ObjectGuid> ice{"fc.ice"};

    template <class Wanted>
    Champion const* First(Wanted const& wanted) const
    {
        for (Champion const& champion : champions)
            if (wanted(champion))
                return &champion;

        return nullptr;
    }

    Champion const* Fighting(ObjectGuid guid) const
    {
        return First([guid](Champion const& champion) { return champion.guid == guid && champion.inCombat; });
    }

    bool KillTargetOut() const { return !outOnce.IsEmpty() && outOnce == killTarget.Get(); }
};

struct GripChainState
{
    RaidObs::ObsValue<ObjectGuid> target{"fc.chain"};
    FactionChampionsGripChain::Chain turns;
    RaidObs::ObsGuidMap<uint32> posts{"fc.link"};
    ObjectGuid lastTarget;
    uint32 lastLinkMs = 0;
    uint32 tickMs = 0;
    bool ticked = false;
};

bool IsLive(Player* bot);
FactionChampionsState const* ChampionsOf(Player* bot);
FactionChampionsState const* LiveChampions(Player* bot);
GripChainState const* ChainOf(Player* bot);
bool RequestChain(Player* bot, Player* requester);
void TrackChainGrip(Player* bot, Unit* target);
void TickFactionChampions(PlayerbotAI* botAI);
void FactionChampionsTakePullRequest(PlayerbotAI* botAI);
void FactionChampionsTakePullCount(PlayerbotAI* botAI);
}

#endif
