/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_HEIGANSPELLIDS_H
#define PLAYERBOTS_HEIGANSPELLIDS_H

#include "Define.h"

namespace NaxxSpellIds
{
    // Cast by the floor GameObjects, never by the boss - see instance_naxxramas HeiganEruptSections.
    static constexpr uint32 Eruption = 29371;
    static constexpr uint32 DecrepitFever10 = 29998;
    static constexpr uint32 DecrepitFever25 = 55011;
    static constexpr uint32 SpellDisruption = 29310;
    static constexpr uint32 PlagueCloud = 29350;
    static constexpr uint32 TeleportSelf = 30211;
}  // namespace NaxxSpellIds

#endif
