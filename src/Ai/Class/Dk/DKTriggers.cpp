/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DKTriggers.h"
#include "GenericTriggers.h"
#include "Playerbots.h"
#include "SharedDefines.h"
#include <string>

bool DKPresenceTrigger::IsActive()
{
    Unit* target = GetTarget();
    return !botAI->HasAura("blood presence", target) && !botAI->HasAura("unholy presence", target) &&
           !botAI->HasAura("frost presence", target);
}

bool PestilenceGlyphTrigger::IsActive()
{
    if (!SpellTrigger::IsActive())
    {
        return false;
    }
    if (!bot->HasAura(63334))
    {
        return false;
    }
    Aura* blood_plague = botAI->GetAura("blood plague", GetTarget(), true, true);
    Aura* frost_fever = botAI->GetAura("frost fever", GetTarget(), true, true);
    if ((blood_plague && blood_plague->GetDuration() <= 3000) || (frost_fever && frost_fever->GetDuration() <= 3000))
    {
        return true;
    }
    return false;
}

// Based on runeSlotTypes
bool HighBloodRuneTrigger::IsActive()
{
    return bot->GetRuneCooldown(0) <= 2000 && bot->GetRuneCooldown(1) <= 2000;
}

bool HighFrostRuneTrigger::IsActive()
{
    return bot->GetRuneCooldown(4) <= 2000 && bot->GetRuneCooldown(5) <= 2000;
}

bool HighUnholyRuneTrigger::IsActive()
{
    return bot->GetRuneCooldown(2) <= 2000 && bot->GetRuneCooldown(3) <= 2000;
}

bool ObliterateRunesTrigger::IsActive()
{
    uint32 frost = 0;
    uint32 unholy = 0;
    uint32 death = 0;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        if (bot->GetRuneCooldown(i) > 2000)
            continue;

        switch (bot->GetCurrentRune(i))
        {
            case RUNE_FROST:
                ++frost;
                break;
            case RUNE_UNHOLY:
                ++unholy;
                break;
            case RUNE_DEATH:
                ++death;
                break;
            default:
                break;
        }
    }
    // A death rune covers the frost half or the unholy half, but not both at once.
    return (frost && unholy) || (death && (frost || unholy)) || death >= 2;
}

bool NoRuneTrigger::IsActive()
{
    for (uint32 i = 0; i < MAX_RUNES; ++i)
    {
        if (!bot->GetRuneCooldown(i))
            return false;
    }
    return true;
}

// Runic power is stored at 10x, so 600 is 60 RP out of a 100 RP cap. Frost Strike costs 40, and an
// Obliterate hands back 20-25, so waiting any longer than this caps and wastes the difference.
bool HighRunicPowerTrigger::IsActive()
{
    return bot->GetPower(POWER_RUNIC_POWER) >= 600;
}

bool DesolationTrigger::IsActive()
{
    return bot->HasAura(66817) && BuffTrigger::IsActive();
}

bool DeathAndDecayCooldownTrigger::IsActive()
{
    uint32 spellId = AI_VALUE2(uint32, "spell id", name);
    if (!spellId)
        return true;

    return bot->GetSpellHistory()->GetRemainingCooldown(spellId) >= 2000;
}

bool HysteriaTrigger::IsActive() { return SpellNoCooldownTrigger::IsActive() && GetTarget(); }
