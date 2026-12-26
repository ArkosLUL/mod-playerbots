/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_EOESPEEDKILLSTATE_H
#define PLAYERBOTS_EOESPEEDKILLSTATE_H

#include "EoEEncounter_Malygos.h"
#include "ObjectGuid.h"

#include <map>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Player;
class PlayerbotAI;
class Unit;

namespace EoESpeedKill
{
using Spot = std::pair<float, float>;

enum class Job : uint8
{
    Ready,
    Grip,
    Chains,
    Stun,
    Nova,
    Banish,
};

struct Order
{
    Job job = Job::Ready;
    ObjectGuid spark;
    uint32 at = 0;
    bool endsHold = false;
    bool forward = false;
    bool aside = false;
    Spot stand;
};

struct SparkTrack
{
    ObjectGuid warlock;
    ObjectGuid gripper;
    ObjectGuid next;
    ObjectGuid fetcher;
    ObjectGuid spentFor;
    uint32 seenAt = 0;
    uint32 grippedAt = 0;
    uint32 endsAt = 0;
    uint32 freedAt = 0;
    uint32 looseAt = 0;
    uint32 turnAt = 0;
    float bossDist = 0.0f;
    float spotDist = 0.0f;
    Spot landing;
    bool aside = false;
    bool held = false;
    bool kept = false;
    bool doomed = false;
    bool stray = false;
    bool dead = false;
    bool gone = false;
    char const* why = nullptr;
};

enum Missing : uint8
{
    MISSING_KNIGHT = 1 << 0,
    MISSING_ONE_WARLOCK = 1 << 1,
    MISSING_TWO_WARLOCKS = 1 << 2,
    MISSING_BANISH = 1 << 3,
};

struct State
{
    uint32 refreshedAt = 0;
    bool engaged = false;
    bool runs = false;
    bool over = false;
    bool fellBack = false;
    uint8 missing = 0;
    uint32 shortSince = 0;

    uint32 landedAt = 0;
    uint32 nextVortexAt = 0;
    uint8 landings = 0;
    bool vortex = false;
    bool waitedVortex = false;

    uint32 holdAt = 0;
    bool tankHeld = false;
    uint32 releasedAt = 0;
    uint32 burnAt = 0;
    uint32 halfAt = 0;
    Spot burnSpot;
    bool banishRefused = false;

    uint32 addsAt = 0;
    std::vector<ObjectGuid> scionFirst;
    std::set<ObjectGuid> sheltered;
    std::optional<bool> finishes;

    uint32 rosterAt = 0;
    std::vector<ObjectGuid> knights;
    std::vector<ObjectGuid> warlocks;
    std::vector<ObjectGuid> helpers;

    std::map<ObjectGuid, SparkTrack> sparks;
    ObjectGuid ending;
    bool alert = false;
    std::unordered_map<ObjectGuid, Order> orders;
    std::unordered_map<ObjectGuid, uint32> pulses;
    char const* step = nullptr;
};

struct Places
{
    float bearing = 0.0f;
    Spot tank;
    Spot pool;
    Spot knight;
    Spot healer;
    Spot hunter;
    Spot flank;
};

State& StateOf(Player* bot);
State* FindState(Player* bot);
Places GetPlaces(Player* bot);

int32 Until(uint32 at, uint32 now);
bool IsListed(std::vector<ObjectGuid> const& guids, Player* bot);
Player* ActingMember(Player* bot, ObjectGuid const& guid);
uint32 BanishSpell(Player* warlock);
bool IsHeldByBanish(Unit* spark);

uint8 CountPools(Player* bot, Spot const& spot, uint32 minLeftMs, Spot* centre = nullptr);

void PlanSparks(Player* bot, State& state, Unit* boss, uint32 now);
void NoteSpentCooldowns(Player* bot);

void KeepPulsing(PlayerbotAI* botAI, State& state, uint32 now);

void Note(Player* bot, char const* key, std::string const& text);
}

#endif
