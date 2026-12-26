/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRCOMMON_H
#define PLAYERBOTS_TOCTWINVALKYRCOMMON_H

#include <array>
#include <optional>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "RaidFight.h"
#include "RaidRows.h"
#include "ToCSharedHelpers.h"
#include "TwinValkyrSoakPlanner.h"

namespace ToCTwinValkyr
{
using namespace TrialOfTheCrusaderHelpers;
using namespace RaidRows;

enum class TwinColour : uint8
{
    None,
    Light,
    Dark
};

enum class TwinCamp : uint8
{
    Staging,
    Light,
    Dark
};

enum class TwinEssenceReason : uint8
{
    None,
    Tank,
    Stack,
    Soak,
    Hold,
    Vortex
};

struct TwinEssenceWant
{
    TwinColour colour = TwinColour::None;
    TwinEssenceReason reason = TwinEssenceReason::None;
};

enum class TwinTankRole : uint8
{
    None,
    Fjola,
    Eydis,
    Both
};

enum class TwinStandRole : uint8
{
    None,
    Tank,
    Stack,
    Soak
};

struct TwinStand
{
    TwinStandRole role = TwinStandRole::None;
    char const* label = "none";
    Position spot;
};

struct TwinKit
{
    uint32 twin = 0;
    uint32 orb = 0;
    uint32 portal = 0;
    uint32 essence = 0;
    uint32 vortex = 0;
    uint32 pact = 0;
    uint32 shield = 0;
};

template <class Held>
using ByColour = std::array<Held, 3>;

constexpr std::size_t Slot(TwinColour colour) { return static_cast<std::size_t>(colour); }

inline constexpr uint32 SPELL_LIGHT_SHIELD = 65858;
inline constexpr uint32 SPELL_DARK_SHIELD = 65874;

inline constexpr uint32 NPC_CONCENTRATED_LIGHT = 34630;
inline constexpr uint32 NPC_CONCENTRATED_DARK = 34628;

inline constexpr std::array<TwinColour, 2> COLOURS = {TwinColour::Light, TwinColour::Dark};

inline constexpr ByColour<TwinKit> KITS = {
    TwinKit{},
    TwinKit{static_cast<uint32>(ToCNpcs::NPC_FJOLA_LIGHTBANE), NPC_CONCENTRATED_LIGHT,
            static_cast<uint32>(ToCNpcs::NPC_LIGHT_ESSENCE), SPELL_LIGHT_ESSENCE, SPELL_LIGHT_VORTEX,
            SPELL_LIGHT_TWIN_PACT, SPELL_LIGHT_SHIELD},
    TwinKit{static_cast<uint32>(ToCNpcs::NPC_EYDIS_DARKBANE), NPC_CONCENTRATED_DARK,
            static_cast<uint32>(ToCNpcs::NPC_DARK_ESSENCE), SPELL_DARK_ESSENCE, SPELL_DARK_VORTEX,
            SPELL_DARK_TWIN_PACT, SPELL_DARK_SHIELD}};

constexpr TwinKit const& KitOf(TwinColour colour) { return KITS[Slot(colour)]; }

inline constexpr float TWIN_STAND_PARK = 1.0f;
inline constexpr float TWIN_STAND_UNPARK = 2.5f;
inline constexpr float TWIN_STACK_MELEE_REACH = 10.0f;

struct TwinOrb : TwinValkyrSoakPlanner::Orb
{
    TwinColour colour = TwinColour::None;
};

struct TwinPortal
{
    ObjectGuid guid;
    TwinColour colour = TwinColour::None;
    Position position;
};

struct TwinAlly
{
    ObjectGuid guid;
    Point at;
    float speed = 0.0f;
    TwinColour essence = TwinColour::None;
};

struct TwinApproach
{
    bool valid = false;
    float mark = 0.0f;
    uint32 sinceMs = 0;
};

struct TwinPull
{
    bool engaged = false;
    uint32 startMs = 0;
    TwinColour raid = TwinColour::Dark;
    TwinCamp camp = TwinCamp::Staging;
    uint8 cycle = 0;
    uint8 special = 0;
    uint8 specials = 0;
    bool bruteShield = false;
    bool lustOpen = false;
    uint32 lustOpenMs = 0;
    ByColour<TwinApproach> approach;
};

struct TwinFight
{
    bool valid = false;
    uint32 stampMs = 0;
    ByColour<ObjectGuid> twins;
    TwinColour vortex = TwinColour::None;
    TwinColour pact = TwinColour::None;
    TwinColour shield = TwinColour::None;
    std::vector<TwinOrb> orbs;
    std::vector<TwinPortal> portals;
    std::vector<TwinAlly> allies;
    GuidVector tanks;
    TwinPull pull;
    bool dealt = false;
    uint32 dealtMs = 0;
    ObjectGuid dealtGroup;
    TwinCamp dealtCamp = TwinCamp::Staging;
    std::unordered_map<ObjectGuid, TwinStand> stands;
    GuidVector soakers;
    std::unordered_map<ObjectGuid, Position> soakSpots;
    TwinColour coverDue = TwinColour::None;
};

inline TwinFight const NO_FIGHT{};

struct OrbHazard
{
    Position at;
    bool splash = false;
};

struct NextPortal
{
    Creature* portal = nullptr;
    TwinEssenceReason reason = TwinEssenceReason::None;
    Position spot;
};

struct TwinView
{
    TwinFight const* fight = &NO_FIGHT;
    ByColour<Creature*> twins{};
    TwinColour held = TwinColour::None;
    TwinTankRole role = TwinTankRole::None;
    TwinStand stand;
    std::optional<TwinEssenceWant> want;
    std::optional<NextPortal> next;
    std::optional<Unit*> dpsTarget;
    std::optional<std::vector<OrbHazard>> hazards;
    std::optional<bool> burstHeld;
};

TwinView& ViewOf(Player* bot);
void ForgetView(Player* bot);
inline TwinFight const& FightOf(Player* bot) { return *ViewOf(bot).fight; }
inline Creature* TwinOf(Player* bot, TwinColour colour) { return ViewOf(bot).twins[Slot(colour)]; }
inline Unit* GetFjola(PlayerbotAI* botAI) { return TwinOf(botAI->GetBot(), TwinColour::Light); }
inline Unit* GetEydis(PlayerbotAI* botAI) { return TwinOf(botAI->GetBot(), TwinColour::Dark); }
inline bool IsTwinAttackable(Unit* twin) { return twin && !twin->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE); }

template <class Test>
TwinColour FirstColour(Test const& test)
{
    for (TwinColour colour : COLOURS)
        if (test(colour))
            return colour;

    return TwinColour::None;
}

TwinColour TwinColourOf(Unit* unit);
TwinColour EssenceOf(Unit* unit);
TwinColour OtherColour(TwinColour colour);
char const* ColourName(TwinColour colour);
Creature* LivingCreature(Player* bot, ObjectGuid guid);
inline Point Flat(Position const& position) { return {position.GetPositionX(), position.GetPositionY()}; }
}

#endif
