/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NOTHSPELLIDS_H
#define PLAYERBOTS_NOTHSPELLIDS_H

#include "Define.h"

namespace NaxxSpellIds
{
    // 25-man remaps these through spelldifficulty_dbc, so anything matching on a cast or an aura has
    // to fall back to the name or to the dispel type.
    static constexpr uint32 CurseOfThePlaguebringer = 29213;
    static constexpr uint32 UnrelentingPlague = 29214;
    static constexpr uint32 Cripple = 29212;
    static constexpr uint32 Blink = 29208;
    static constexpr uint32 NothPlaguedWarriorEntry = 16984;
    static constexpr uint32 NothPlaguedChampionEntry = 16983;
    static constexpr uint32 NothPlaguedGuardianEntry = 16981;
}  // namespace NaxxSpellIds

#endif
