/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidTankDefensive.h"

#include "DBCStores.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SharedDefines.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

#include <algorithm>
#include <array>

namespace
{
constexpr uint32 SPELL_DIVINE_PROTECTION = 498;
// Divine Shield, Divine Protection, Hand of Protection and a self Lay on Hands put it up for 2 min, and
// it blocks the other three.
constexpr uint32 SPELL_FORBEARANCE = 25771;
// Avenging Wrath's 30 s marker, which locks Divine Protection the same way.
constexpr uint32 SPELL_AVENGING_WRATH_MARKER = 61987;

// Weakest first, which here is shortest cooldown first: the strongest button stays in hand longest.
// Bubbles are deliberately absent - a paladin under Divine Shield does no damage and holds nothing. So
// is short rotational mitigation (shield block, bone shield, spell reflection), which keeps running on
// its own class logic; only the real cooldowns are sequenced. Cast names are the strings the class
// contexts already register, so one row serves the hold and the trace note. The cast and the aura both
// go by id: PlayerbotAI::HasAura and the spellbook lookup behind CanCastSpell both compare the DBC
// string exactly, and "anti magic shell" is not "Anti-Magic Shell".
//
// `tank` marks the nine NextTankDefensive has always offered. The two dps-only rows at the bottom are
// out of that set, so the bosses that hold a tank's buttons do not also start holding a rogue's.
//
// `windowMs` is the buff's own duration, which decides whether a button fired now is still up when the
// hit lands. `cutPct` is what it takes off that hit; 0 means it adds health or healing instead of
// cutting damage, which is worth casting but is not something a caller can do arithmetic with.
struct TankDefensive
{
    uint8 playerClass;
    char const* castName;
    uint32 spellId;
    bool magicOnly;
    uint32 windowMs;
    uint8 cutPct;
    bool tank;
    // The buff when the cast is a dummy that triggers it: Last Stand 12975 puts up 12976.
    uint32 auraId = 0;

    uint32 AuraSpell() const { return auraId ? auraId : spellId; }
};

std::array<TankDefensive, 11> const TANK_DEFENSIVES = { {
    { CLASS_WARRIOR, "last stand", 12975, false, 20000, 0, true, 12976 },         // 180s
    { CLASS_WARRIOR, "shield wall", 871, false, 12000, 60, true },                // 300s
    { CLASS_PALADIN, "divine protection", 498, false, 12000, 50, true },          // 180s
    { CLASS_DRUID, "barkskin", 22812, false, 12000, 20, true },                   //  60s
    { CLASS_DRUID, "frenzied regeneration", 22842, false, 10000, 0, true },       // 180s
    { CLASS_DRUID, "survival instincts", 61336, false, 20000, 0, true },          // 180s
    { CLASS_DEATH_KNIGHT, "anti magic shell", 48707, true, 5000, 75, true },      //  45s
    { CLASS_DEATH_KNIGHT, "vampiric blood", 55233, false, 10000, 0, true },       //  60s
    { CLASS_DEATH_KNIGHT, "icebound fortitude", 48792, false, 12000, 30, true },  // 120s
    { CLASS_SHAMAN, "shamanistic rage", 30823, false, 15000, 30, false },         //  60s
    // Cloak of Shadows does not reduce the hit, it takes 90% off the attacker's chance to land a spell
    // at all, and area damage rolls to hit like anything else. So it is a near-total dodge of a magic
    // AoE and worth nothing against a physical one.
    { CLASS_ROGUE, "cloak of shadows", 31224, true, 5000, 90, false },            //  90s
} };

constexpr uint32 HEALTH_ROW_AFTER_HIT_MS = 3000;

bool RunesReady(Player* bot, SpellInfo const* info, uint32 withinMs)
{
    SpellRuneCostEntry const* cost = info->RuneCostID ? sSpellRuneCostStore.LookupEntry(info->RuneCostID) : nullptr;
    if (!cost || cost->NoRuneCost() || bot->getClass() != CLASS_DEATH_KNIGHT)
        return true;

    int32 need[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        need[type] = static_cast<int32>(cost->RuneCost[type]);

    int32 death = 0;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        if (bot->GetRuneCooldown(i) > withinMs)
            continue;

        RuneType const rune = bot->GetCurrentRune(i);
        if (rune == RUNE_DEATH)
            ++death;
        else if (rune < RUNE_DEATH && need[rune] > 0)
            --need[rune];
    }

    int32 shortBy = 0;
    for (int32 const left : need)
        shortBy += std::max(left, 0);

    return shortBy <= death;
}

bool CanPayDefensive(Player* bot, uint32 spellId, uint32 withinMs = 0)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info || bot->GetCommandStatus(CHEAT_POWER) || info->PowerType == POWER_HEALTH ||
        info->PowerType >= MAX_POWERS)
        return true;

    if (info->PowerType == POWER_RUNE && !RunesReady(bot, info, withinMs))
        return false;

    return withinMs || info->CalcPowerCost(bot, info->GetSchoolMask()) <=
                           static_cast<int32>(bot->GetPower(Powers(info->PowerType)));
}

uint32 CoverMs(TankDefensive const& entry, uint32 needMs)
{
    return entry.cutPct ? needMs : needMs + HEALTH_ROW_AFTER_HIT_MS;
}

bool CoversHit(TankDefensive const& entry, Aura const* aura, uint32 needMs)
{
    return aura->GetDuration() < 0 || static_cast<uint32>(aura->GetDuration()) >= CoverMs(entry, needMs);
}

// The row the bot would cast, or the one already running on it, or nullptr. `running` says which of the
// two came back: a button still up past the hit means nothing else should go on top of it.
TankDefensive const* PickDefensive(PlayerbotAI* botAI, Player* bot, bool physicalOnly, bool tankOnly,
                                   uint32 needMs, bool& running)
{
    running = false;
    if (!botAI || !bot)
        return nullptr;

    TankDefensive const* weakest = nullptr;
    for (TankDefensive const& entry : TANK_DEFENSIVES)
    {
        if (entry.playerClass != bot->getClass() || (physicalOnly && entry.magicOnly))
            continue;

        if (tankOnly && !entry.tank)
            continue;

        if (Aura const* aura = bot->GetAura(entry.AuraSpell()))
        {
            if (CoversHit(entry, aura, needMs))
            {
                running = true;
                return &entry;
            }

            continue;
        }

        if (entry.windowMs < CoverMs(entry, needMs))
            continue;

        if (!weakest && botAI->CanCastSpell(entry.spellId, bot) && CanPayDefensive(bot, entry.spellId))
            weakest = &entry;
    }

    return weakest;
}

uint32 NextDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, bool physicalOnly,
                     bool tankOnly, uint32 needMs)
{
    bool running = false;
    TankDefensive const* picked = PickDefensive(botAI, bot, physicalOnly, tankOnly, needMs, running);
    bool const cast = picked && !running;

    if (noteKind && RaidObs::Active())
        RaidObs::NoteDerived(bot, noteKind, cast ? picked->castName : (running ? "covered" : "none"));

    return cast ? picked->spellId : 0;
}

bool TankDefensiveReady(Player* bot, TankDefensive const& entry, bool physicalOnly, uint32 withinMs, uint32 needMs)
{
    if (!entry.tank || entry.playerClass != bot->getClass() || (physicalOnly && entry.magicOnly) ||
        entry.windowMs < needMs)
        return false;

    if (entry.spellId == SPELL_DIVINE_PROTECTION)
    {
        for (uint32 const lock : {SPELL_FORBEARANCE, SPELL_AVENGING_WRATH_MARKER})
        {
            Aura const* aura = bot->GetAura(lock);
            if (aura && (aura->GetDuration() < 0 || static_cast<uint32>(aura->GetDuration()) > withinMs))
                return false;
        }
    }

    return bot->HasSpell(entry.spellId) && bot->GetSpellHistory()->GetRemainingCooldown(entry.spellId) <= withinMs &&
           CanPayDefensive(bot, entry.spellId, withinMs);
}

// Needs no bot AI, so it answers for a human too.
TankDefensive const* FindReadyTankDefensive(Player* bot, bool physicalOnly, uint32 withinMs, uint32 needMs)
{
    if (!bot)
        return nullptr;

    for (TankDefensive const& entry : TANK_DEFENSIVES)
        if (TankDefensiveReady(bot, entry, physicalOnly, withinMs, needMs))
            return &entry;

    return nullptr;
}
}  // namespace

uint32 NextTankDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, bool physicalOnly)
{
    return NextDefensive(botAI, bot, noteKind, physicalOnly, true, 0);
}

uint32 NextMagicDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, uint32 needMs)
{
    return NextDefensive(botAI, bot, noteKind, false, false, needMs);
}

uint32 NextPhysicalDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, uint32 needMs)
{
    return NextDefensive(botAI, bot, noteKind, true, false, needMs);
}

uint8 BestMagicDefensiveCut(PlayerbotAI* botAI, Player* bot, uint32 needMs)
{
    bool running = false;
    TankDefensive const* picked = PickDefensive(botAI, bot, false, false, needMs, running);

    return picked ? picked->cutPct : 0;
}

char const* ReadyTankDefensive(Player* bot, bool physicalOnly, uint32 withinMs)
{
    TankDefensive const* entry = FindReadyTankDefensive(bot, physicalOnly, withinMs, 0);
    return entry ? entry->castName : nullptr;
}

uint32 ReadyTankDefensiveSpell(Player* bot, bool physicalOnly, uint32 withinMs, uint32 needMs)
{
    TankDefensive const* entry = FindReadyTankDefensive(bot, physicalOnly, withinMs, needMs);
    return entry ? entry->spellId : 0;
}

uint8 ReadyTankDefensiveCount(Player* bot, bool physicalOnly)
{
    uint8 ready = 0;
    for (TankDefensive const& entry : TANK_DEFENSIVES)
        if (bot && TankDefensiveReady(bot, entry, physicalOnly, 0, 0))
            ++ready;

    return ready;
}

bool IsMagicOnlyTankDefensive(uint32 spellId)
{
    for (TankDefensive const& entry : TANK_DEFENSIVES)
    {
        if (entry.tank && entry.spellId == spellId)
            return entry.magicOnly;
    }

    return false;
}

char const* RunningTankDefensive(Player* bot, bool physicalOnly, uint32 forMs)
{
    if (!bot)
        return nullptr;

    for (TankDefensive const& entry : TANK_DEFENSIVES)
    {
        if (!entry.tank || entry.playerClass != bot->getClass() || (physicalOnly && entry.magicOnly))
            continue;

        Aura const* aura = bot->GetAura(entry.AuraSpell());
        if (aura && (aura->GetDuration() < 0 || static_cast<uint32>(aura->GetDuration()) >= forMs))
            return entry.castName;
    }

    return nullptr;
}

bool IsHeldTankDefensive(std::string const& actionName)
{
    for (TankDefensive const& entry : TANK_DEFENSIVES)
    {
        if (entry.tank && actionName == entry.castName)
            return true;
    }
    return false;
}

std::vector<std::string> HeldTankDefensiveNames()
{
    std::vector<std::string> names;
    for (TankDefensive const& entry : TANK_DEFENSIVES)
    {
        if (entry.tank)
            names.push_back(entry.castName);
    }

    return names;
}

std::vector<std::string> HeldMagicDefensiveNames()
{
    std::vector<std::string> names;
    for (TankDefensive const& entry : TANK_DEFENSIVES)
        names.push_back(entry.castName);

    return names;
}
