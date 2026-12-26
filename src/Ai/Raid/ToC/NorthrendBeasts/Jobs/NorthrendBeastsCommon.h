/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCNORTHRENDBEASTSCOMMON_H
#define PLAYERBOTS_TOCNORTHRENDBEASTSCOMMON_H

#include <array>
#include <cmath>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "PlayerbotAI.h"
#include "RaidFight.h"
#include "RaidObs.h"
#include "RaidRows.h"
#include "Timer.h"
#include "ToCData.h"

namespace ToCNorthrendBeasts
{
using namespace TrialOfTheCrusaderHelpers;
using namespace RaidRows;
using EncounterHelpers::HazardCircle;
using EncounterHelpers::HazardSweepCache;

using Circles = std::vector<HazardCircle>;
using SpotTest = std::function<bool(float, float)>;

enum NorthrendBeast : uint8
{
    GORMOK,
    ACIDMAW,
    DREADSCALE,
    ICEHOWL,
    BEAST_COUNT
};

// keep in deal order, HOLD_GORMOK before SWAP_GORMOK: Gormok's victim gets the hold, never the swap
enum BeastsTankDuty : uint8
{
    NO_DUTY,
    HOLD_GORMOK,
    HOLD_ICEHOWL,
    HOLD_MOBILE_WORM,
    SWAP_GORMOK,
    HOLD_STATIONARY_WORM,
    DUTY_COUNT
};

inline constexpr uint32 BEASTS_STAGE_GORMOK = 1;
inline constexpr uint32 BEASTS_STAGE_WORMS = 2;
inline constexpr uint32 BEASTS_STAGE_ICEHOWL = 4;

inline constexpr uint32 BEASTS_STALE_MS = 2000;
inline constexpr float WALK_SPOT_TOLERANCE = 0.5f;

inline uint32 MsSince(uint32 stampMs) { return getMSTimeDiff(stampMs, getMSTime()); }

struct RefreshStamp
{
    uint32 readMs = 0;
    bool read = false;

    bool Claim();
    bool Fresh() const { return read && MsSince(readMs) <= BEASTS_STALE_MS; }
};

struct BeastsDpsPick
{
    Unit* unit = nullptr;
    char const* why = "";
};

struct BombSpots
{
    std::vector<Position> young;
    std::vector<Position> old;
};

struct BeastsView
{
    std::array<Creature*, BEAST_COUNT> engaged{};
    bool dreadscaleCame = false;
    bool tank = false;
    bool heal = false;
    bool ranged = false;
    std::optional<BeastsTankDuty> duty;
    std::optional<BeastsDpsPick> pick;
    std::optional<std::vector<Creature*>> snobolds;
    std::optional<bool> carriesSnobold;
    std::optional<BombSpots> bombs;
};

BeastsView& ViewOf(Player* bot);
void ForgetView(Player* bot);
Creature* EngagedBeast(Player* bot, NorthrendBeast beast);
Creature* EngagedCreature(Player* bot, ObjectGuid const& guid);
bool HoldsAnyBeast(Player* bot, Unit* holder);
bool IsBeastsTank(Player* player);
std::vector<Player*> Fighters(Player* bot);
Player* Among(std::vector<Player*> const& players, ObjectGuid const& guid);
uint32 TankDefensive(Player* bot, char const* note);

inline float TurnBetween(float from, float to) { return std::fabs(std::remainder(to - from, 2.0f * RAID_PI)); }
Position Offset(Position const& from, float bearing, float yards);
bool ClearOf(Circles const& circles, Position const& at);
void AddCircles(Circles& circles, std::vector<Position> const& centres, float radius);
std::optional<Position> ClearSpot(Player* bot, Circles const& circles, float radius, Position const* preferNear,
                                  SpotTest const& accept, HazardSweepCache& sweep);
std::string Yards(float distance);
}

#endif
