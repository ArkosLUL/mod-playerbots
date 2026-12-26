/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSCOMMON_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSCOMMON_H

#include <array>
#include <span>
#include <string>
#include <vector>

#include "Define.h"
#include "EncounterHelpers.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidFight.h"
#include "RaidObs.h"
#include "RaidRows.h"
#include "ToCSharedHelpers.h"

class Creature;
class Unit;

namespace ToCFactionChampionsFight
{
using namespace TrialOfTheCrusaderHelpers;
using namespace RaidRows;
using EncounterHelpers::HazardCircle;

enum class ToCFactionChampions : uint32
{
    NPC_ALLIANCE_DRUID_RESTORATION   = 34469,
    NPC_ALLIANCE_SHAMAN_RESTORATION  = 34470,
    NPC_ALLIANCE_PALADIN_HOLY        = 34465,
    NPC_ALLIANCE_PRIEST_DISCIPLINE   = 34466,
    NPC_HORDE_DRUID_RESTORATION      = 34459,
    NPC_HORDE_SHAMAN_RESTORATION     = 34444,
    NPC_HORDE_PALADIN_HOLY           = 34445,
    NPC_HORDE_PRIEST_DISCIPLINE      = 34447,

    NPC_ALLIANCE_DEATH_KNIGHT        = 34461,
    NPC_ALLIANCE_DRUID_BALANCE       = 34460,
    NPC_ALLIANCE_HUNTER              = 34467,
    NPC_ALLIANCE_MAGE                = 34468,
    NPC_ALLIANCE_PALADIN_RETRIBUTION = 34471,
    NPC_ALLIANCE_PRIEST_SHADOW       = 34473,
    NPC_ALLIANCE_ROGUE               = 34472,
    NPC_ALLIANCE_SHAMAN_ENHANCEMENT  = 34463,
    NPC_ALLIANCE_WARLOCK             = 34474,
    NPC_ALLIANCE_WARRIOR             = 34475,
    NPC_HORDE_DEATH_KNIGHT           = 34458,
    NPC_HORDE_DRUID_BALANCE          = 34451,
    NPC_HORDE_HUNTER                 = 34448,
    NPC_HORDE_MAGE                   = 34449,
    NPC_HORDE_PALADIN_RETRIBUTION    = 34456,
    NPC_HORDE_PRIEST_SHADOW          = 34441,
    NPC_HORDE_ROGUE                  = 34454,
    NPC_HORDE_SHAMAN_ENHANCEMENT     = 34455,
    NPC_HORDE_WARLOCK                = 34450,
    NPC_HORDE_WARRIOR                = 34453,
};

inline constexpr uint32 SPELL_COUNTERSPELL = 2139;
inline constexpr int32 LATE_INTERRUPT_MS = 600;
inline constexpr uint32 SPELL_CYCLONE = 33786;
inline constexpr uint32 SPELL_PVP_TRINKET = 65547;

inline constexpr uint32 SPELL_UNSTABLE_AFFLICTION = 65812;
inline constexpr uint32 SPELL_HELLFIRE = 65816;
inline constexpr uint32 SPELL_HAND_OF_FREEDOM = 68757;
inline constexpr uint32 SPELL_POWER_WORD_SHIELD = 66099;
inline constexpr uint32 SPELL_RENEW = 66177;
inline constexpr uint32 SPELL_RIPTIDE = 66053;
inline constexpr uint32 SPELL_REJUVENATION = 66065;
inline constexpr uint32 SPELL_LIFEBLOOM = 66093;
inline constexpr uint32 SPELL_REGROWTH = 66067;

inline constexpr std::array<uint32, 6> DEATH_COIL_RANKS = {47860, 47859, 27223, 17926, 17925, 6789};

inline constexpr uint32 SPELL_POLYMORPH = 65801;
inline constexpr uint32 SPELL_FEAR = 65809;
inline constexpr uint32 SPELL_PSYCHIC_SCREAM = 65543;
inline constexpr uint32 SPELL_REPENTANCE = 66008;
inline constexpr uint32 SPELL_HAMMER_OF_JUSTICE_HOLY = 66613;
inline constexpr uint32 SPELL_HAMMER_OF_JUSTICE_RET = 66007;
inline constexpr uint32 SPELL_SILENCE = 65542;
inline constexpr uint32 SPELL_STRANGULATE = 66018;
inline constexpr uint32 SPELL_HEX = 66054;
inline constexpr uint32 SPELL_WYVERN_STING = 65877;
inline constexpr uint32 SPELL_BLADESTORM = 65947;
inline constexpr uint32 SPELL_HAND_OF_PROTECTION = 66009;
inline constexpr uint32 SPELL_DIVINE_SHIELD = 66010;
inline constexpr uint32 SPELL_EARTH_SHIELD = 66063;
inline constexpr uint32 SPELL_HEROISM = 65983;
inline constexpr uint32 SPELL_BLOODLUST = 65980;
inline constexpr uint32 SPELL_AVENGING_WRATH = 66011;
inline constexpr uint32 SPELL_BARKSKIN = 65860;

inline constexpr uint32 SPELL_MASS_DISPEL = 32375;

inline constexpr uint32 NPC_GROUNDING_TOTEM = 5925;
inline constexpr uint32 NPC_WINDFURY_TOTEM = 6112;
inline constexpr uint32 NPC_TREMOR_TOTEM = 5913;

// keep in kill order, the champions are sorted by it
enum class ChampionKind : uint8
{
    HolyPaladin,
    DisciplinePriest,
    RestorationShaman,
    RestorationDruid,
    Hunter,
    Mage,
    Warlock,
    ShadowPriest,
    BalanceDruid,
    Rogue,
    DeathKnight,
    Warrior,
    RetributionPaladin,
    EnhancementShaman,
    None
};

constexpr float CHAMPION_SEARCH_RADIUS = 200.0f;

constexpr float ARENA_FLOOR_RADIUS = 44.0f;

constexpr uint32 SPELL_CHAINS_OF_ICE = 45524;

constexpr uint32 SPELL_DEATH_GRIP = 49576;
constexpr float GRIP_RANGE = 30.0f;

constexpr float GRIP_STAND_DIST = 27.0f;

constexpr float GRIP_MIN_GAIN = 12.0f;

constexpr uint32 GRIP_GUARD_TAIL_MS = 6000;

template <class Spell>
struct SpellAt
{
    Unit* target = nullptr;
    Spell spell{};

    explicit operator bool() const { return target != nullptr; }
};

template <auto Find>
bool CastFound(Player* bot)
{
    auto const cast = Find(bot);
    return cast && AiOf(bot)->CastSpell(cast.spell, cast.target);
}

template <class Held, class Gone>
void Release(RaidObs::ObsGuidMap<Held>& held, Gone const& gone)
{
    std::vector<ObjectGuid> released;
    for (auto const& [guid, value] : held.Raw())
        if (gone(guid, value))
            released.push_back(guid);

    for (ObjectGuid const& guid : released)
        held.erase(guid);
}

std::vector<uint32> const& ChampionEntries();
ChampionKind KindOf(uint32 entry);
ChampionKind KindOf(Unit const* champion);
bool IsHealer(ChampionKind kind);
bool IsMelee(ChampionKind kind);
bool IsMelee(Unit const* champion);
bool IsFactionChampion(uint32 entry);
bool IsChampion(Unit const* unit);

std::vector<Player*> Fighters(Player* bot);
Creature* AliveCreature(Player* bot, ObjectGuid guid);
bool InControl(Player* player);
bool MidJump(Unit* unit);
bool MayMove(Unit* unit);
float SwingReach(Unit* champion, Unit* victim);
float StrikeReach(Unit* champion, Unit* victim);
bool IsPackTank(Player* player);
bool CanGrip(Player* player);
bool StandForCast(Player* bot, uint32 spellId);
bool ShiftForCast(Player* bot, uint32 spellId);
bool Lands(uint32 spellId, Unit* target);

uint32 FirstKnownRank(Player* player, std::span<uint32 const> ranks);
bool CanPayFor(Player* player, uint32 spellId);
bool SpellReady(Player* player, uint32 spellId);
Point MeanOf(std::vector<Point> const& points);
}

#endif
