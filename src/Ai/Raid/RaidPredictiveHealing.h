/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAIDPREDICTIVEHEALING_H
#define PLAYERBOTS_RAIDPREDICTIVEHEALING_H

#include <functional>
#include <limits>
#include <unordered_map>
#include <vector>

#include "Define.h"
#include "ObjectGuid.h"
#include "SharedDefines.h"

class Creature;
class Player;
class PlayerbotAI;
class Spell;
class SpellInfo;
class Unit;

namespace PredictiveHealing
{
constexpr float BEACON_RANGE = 60.0f;

struct TankHit
{
    ObjectGuid by;
    uint32 inMs = 0;
    uint32 size = 0;
    uint32 schools = SPELL_SCHOOL_MASK_NORMAL;
    bool later = false;
    uint32 everyMs = 0;
};

struct TankAbsorb
{
    uint32 schools = SPELL_SCHOOL_MASK_ALL;
    uint32 amount = 0;
    uint32 pctOfHit = 100;
    uint32 lastsMs = std::numeric_limits<uint32>::max();
};

struct HealGain
{
    uint32 inMs = 0;
    uint32 amount = 0;
    uint32 absorbSchools = 0;
};

struct TankForecast
{
    ObjectGuid tank;
    uint32 health = 0;
    uint32 maxHealth = 0;
    std::vector<TankAbsorb> absorbs;
    std::vector<TankHit> hits;
    std::vector<HealGain> gains;
    uint32 killSize = 0;
    uint32 killMs = 0;
    uint32 shortBy = 0;
};

struct HealAhead
{
    ObjectGuid tank;
    ObjectGuid target;
    ObjectGuid by;
    uint32 spell = 0;
    uint32 startMs = 0;
    uint32 size = 0;
    int32 leftPct = 0;
    uint32 seenMs = 0;
    uint32 leftMs = 0;
    uint32 dueMs = 0;
    Spell const* cast = nullptr;
};

struct SpikeAnswer
{
    ObjectGuid tank;
    uint32 spell = 0;
    uint32 killMs = 0;
    uint32 shortBy = 0;
};

struct Prediction
{
    Prediction(char const* ahead, char const* spike) : aheadKey(ahead), spikeKey(spike) {}

    char const* aheadKey;
    char const* spikeKey;
    uint32 ranMs = 0;
    bool ran = false;
    std::vector<TankForecast> forecast;
    std::unordered_map<ObjectGuid, HealAhead> aheads;
    std::unordered_map<ObjectGuid, HealAhead> aheadCasts;
    std::unordered_map<ObjectGuid, SpikeAnswer> spikes;
};

struct Attacker
{
    Creature* unit = nullptr;
    float laterShare = 0.0f;
};

struct CastHit
{
    ObjectGuid tank;
    TankHit hit;
};

struct Healer
{
    Player* player = nullptr;
    bool ahead = false;
};

struct Fight
{
    std::vector<Player*> members;
    std::vector<Player*> tanks;
    std::vector<Attacker> attackers;
    std::vector<CastHit> casts;
    std::vector<Healer> healers;
    float floorPct = 40.0f;

    std::function<bool(Player*)> busy;
    std::function<bool(Player*)> instantsOnly;
    std::function<bool(Player*, uint32)> spellHeld;
    std::function<Player*(Player*)> beaconFeed;
    std::function<bool(Player*)> dying;
    std::function<bool(Player*)> tankHealDue;
    std::function<void()> afterSpikes;
};

bool IsOn(uint32 instanceId);
bool InHealReach(Player* healer, Player* member);
bool HoldsBeacon(Player* healer, Player* member);
bool BeaconCopies(Player* healer, Player* healed, Player* tank);
uint32 AddCast(Fight& fight, Unit* caster, Player* tank, SpellInfo const* info, uint32 inMs);

bool BeginRun(Prediction& prediction, uint32 now);
void Run(Prediction& prediction, Player* bot, Fight const& fight, uint32 now);
void Stop(Prediction& prediction);

HealAhead const* DueAhead(Prediction const& prediction, Player* healer, bool& hold);
bool CastAhead(PlayerbotAI* botAI, HealAhead const& plan, Player* target);
void NoteAheadCast(Prediction& prediction, Player* healer, HealAhead const& plan);

SpikeAnswer const* DueSpike(Prediction const& prediction, Player* healer);
bool CastSpike(PlayerbotAI* botAI, SpikeAnswer const& answer, Player* tank, bool instantsOnly,
               std::function<bool(uint32)> const& spellHeld = {});
void NoteSpikeCast(Prediction& prediction, Player* healer, SpikeAnswer const& answer);
}

#endif
