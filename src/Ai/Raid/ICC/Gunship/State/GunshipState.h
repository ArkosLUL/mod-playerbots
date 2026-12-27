/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCGUNSHIPSTATE_H
#define PLAYERBOTS_ICCGUNSHIPSTATE_H

#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "GunshipCommon.h"
#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"

namespace IccGunship
{
enum class GsbStandKind : uint8
{
    None,
    Tank,
    Landing,
    Launch,
    Exit,
    Edge,
    Hold,
    Cannon
};

struct GsbStand
{
    Position spot;
    GsbStandKind kind = GsbStandKind::None;
    bool parked = false;
};

struct GsbSpent
{
    GsbDeck deck = GsbDeck::None;
    uint8 window = 0;
};

struct GsbSeatRush
{
    bool on = false;
    bool rocketTaken = false;
    Position rocket;
};

struct GsbFlight
{
    Position landing;
    uint32 startMs = 0;
    bool flew = false;
};

struct GsbState
{
    uint32 unitsMs = 0;
    ObjectGuid homeShip;
    ObjectGuid enemyShip;
    ObjectGuid captain;
    ObjectGuid mage;
    std::vector<ObjectGuid> cannons;
    std::vector<ObjectGuid> gunners;
    std::vector<ObjectGuid> mortars;
    std::vector<ObjectGuid> boarders;
    std::vector<Position> edgeSlots;

    uint32 rosterMs = 0;
    std::unordered_map<ObjectGuid, GsbDuty> duty;
    std::unordered_map<ObjectGuid, uint32> edgeSlot;
    std::unordered_map<ObjectGuid, ObjectGuid> seat;
    std::unordered_map<ObjectGuid, GsbSeatRush> seatRush;
    bool rangedBoard = false;

    bool boarding = false;
    bool frozen = false;
    bool thawed = false;
    uint32 frozenSinceMs = 0;
    uint32 releasedMs = 0;
    RaidObs::ObsValue<uint32> retreat{"gsb.retreat", 0};
    RaidObs::ObsValue<uint32> fury{"gsb.fury", 0};

    std::unordered_map<ObjectGuid, GsbStand> stands;
    std::unordered_set<ObjectGuid> placed;
    std::unordered_map<ObjectGuid, GsbFlight> flights;
    std::unordered_set<ObjectGuid> jumpRefused;
    std::unordered_map<ObjectGuid, Position> notedCasts;

    RaidObs::ObsValue<uint32> furyWindow{"gsb.furywindow", 0};
    std::unordered_map<ObjectGuid, GsbSpent> defensiveSpent;
    uint32 humanCallMs = 0;
};

GsbState const* StateOf(Player* bot);
GsbDuty DutyIn(GsbState const& state, Player* bot);
void NoteGsbTankDefensive(PlayerbotAI* botAI);
void NoteGsbJump(PlayerbotAI* botAI, Position const& landing);
void HoldGsbShip(PlayerbotAI* botAI);
bool HasGsbLegacyRti(PlayerbotAI* botAI);
void GsbTick(PlayerbotAI* botAI);
void GsbReset(PlayerbotAI* botAI);
}

#endif
