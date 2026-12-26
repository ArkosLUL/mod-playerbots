/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCESTATE_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCESTATE_H

#include <unordered_map>
#include <utility>
#include <vector>

#include "FactionChampionsCommon.h"

class Player;
class PlayerbotAI;
class Unit;

namespace ToCFactionChampionsFight
{
struct HazardSource
{
    ObjectGuid guid;
    uint32 spellId = 0;
    Position pos;
    Position walk;
    ObjectGuid victim;
    float radius = 0.0f;
    float clearance = 0.0f;
    ObjectGuid kicker;
};

struct KickDuty
{
    ObjectGuid bot;
    char const* spell = nullptr;
    bool melee = false;
};

struct GripDuty
{
    ObjectGuid dk;
    ObjectGuid target;
    Position stand;
    uint32 sinceMs = 0;
    bool fromHere = false;
};

struct WallDuty
{
    ObjectGuid champion;
    Position stand;
    uint32 sinceMs = 0;
    uint32 grippedMs = 0;
    bool gripped = false;
};

template <class Spell>
struct Duty
{
    ObjectGuid target;
    Spell spell{};
};

template <class Spell>
using Duties = std::unordered_map<ObjectGuid, Duty<Spell>>;

struct LayOnHandsDuty
{
    ObjectGuid member;
    uint32 spellId = 0;
    uint32 sinceMs = 0;
};

struct HealthSample
{
    uint32 ms = 0;
    uint32 health = 0;
};

using ThreatSnapshot = std::vector<std::pair<ObjectGuid, float>>;

struct RepickClock
{
    uint32 repickMs = 0;
    bool seen = false;
    ThreatSnapshot threat;
};

struct FactionChampionsDefenceState
{
    RaidObs::ObsValue<ObjectGuid> physical{"fc.physical"};
    RaidObs::ObsValue<ObjectGuid> nextFocus{"fc.nextfocus"};
    std::unordered_map<ObjectGuid, RepickClock> clocks;
    ThreatSnapshot threatScratch;
    std::unordered_map<ObjectGuid, uint32> predicted;
    std::unordered_map<ObjectGuid, uint32> predictedPhysical;
    uint32 repickNoteMs = 0;
    bool repickNoted = false;
    RaidObs::ObsGuidMap<ObjectGuid> totemKillers{"fc.totem"};
    RaidObs::ObsGuidMap<ObjectGuid> grips{"fc.grip"};
    RaidObs::ObsGuidMap<ObjectGuid> peelNotes{"fc.peel"};
    RaidObs::ObsGuidMap<ObjectGuid> kickNotes{"fc.kick"};
    RaidObs::ObsGuidMap<ObjectGuid> wallNotes{"fc.wall"};
    std::unordered_map<ObjectGuid, KickDuty> kicks;
    GripDuty grip;
    std::unordered_map<ObjectGuid, WallDuty> walls;
    std::unordered_map<ObjectGuid, uint32> airborneMs;
    Duties<uint32> freedoms;
    Duties<uint32> snares;
    Duties<uint32> peels;
    Duties<uint32> protects;
    Duties<uint32> battleRes;
    Duties<char const*> ccDispels;
    Duties<char const*> massDispels;
    Duties<char const*> purges;
    std::unordered_map<ObjectGuid, uint32> layOnHands;
    std::unordered_map<ObjectGuid, LayOnHandsDuty> layOnHandsDuties;
    std::unordered_map<ObjectGuid, std::vector<HealthSample>> healthLog;
    uint32 healthSampleMs = 0;

    uint32 memoMs = 0;
    bool memoValid = false;
    std::vector<HazardSource> hazards;
    std::vector<ObjectGuid> totems;
    std::unordered_map<ObjectGuid, uint32> hazardNotedMs;
    std::unordered_map<ObjectGuid, uint32> aoeBreaks;
    std::vector<ObjectGuid> guarded;
    std::unordered_map<ObjectGuid, std::vector<uint32>> petHolds;
};

FactionChampionsDefenceState const* DefenceOf(Player* bot);
std::vector<uint32>* PetHoldsOf(Player* bot);
void TrackWallGrip(Player* bot, Unit* champion);
void TickFactionChampionsDefence(PlayerbotAI* botAI);
void ResetFactionChampionsDefence(PlayerbotAI* botAI);
}

#endif
