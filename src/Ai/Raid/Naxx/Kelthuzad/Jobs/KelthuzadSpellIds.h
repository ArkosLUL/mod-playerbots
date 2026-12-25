/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_KELTHUZADSPELLIDS_H
#define PLAYERBOTS_KELTHUZADSPELLIDS_H

#include "Define.h"

namespace NaxxSpellIds
{
    static constexpr uint32 FrostBlast = 27808;
    static constexpr uint32 DetonateMana = 27819;
    static constexpr uint32 ChainsOfKelthuzad = 28410;
    static constexpr uint32 ShadowFissure = 27810;
    static constexpr uint32 FrostBoltSingle = 28478;
    static constexpr uint32 FrostBoltMulti = 28479;
    // 25-man single-target Frost Bolt id from spelldifficulty_dbc (28478->55802).
    static constexpr uint32 FrostBoltSingle25 = 55802;
    // Druid Cyclone - used to lock down a raider charmed by Chains of Kel'Thuzad.
    static constexpr uint32 Cyclone = 33786;
}  // namespace NaxxSpellIds

#endif
