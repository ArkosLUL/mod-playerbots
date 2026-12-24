/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSENCOUNTERGATE_H
#define PLAYERBOTS_RSENCOUNTERGATE_H

#include "RaidEncounter.h"

class PlayerbotAI;

// must match DataTypes in core ruby_sanctum.h, a stale id keys a gate to another boss's state
enum RsEncounterId : uint32
{
    RS_BOSS_BALTHARUS_THE_WARBORN = 0,
    RS_BOSS_GENERAL_ZARITHRIAN = 1,
    RS_BOSS_SAVIANA_RAGEFIRE = 2,
    RS_BOSS_HALION = 6,

    RS_DATA_TWILIGHT_HALION = 11,
    RS_DATA_ORB_CARRIER = 13,

    RS_BOSS_NONE = 255
};

bool RsTrashGateOpen(PlayerbotAI* botAI, uint32 encounterId);
inline bool RsTrashGateLive(PlayerbotAI* /*botAI*/, uint32 /*encounterId*/) { return false; }
inline constexpr EncounterGate RsTrashGate{&RsTrashGateOpen, &RsTrashGateLive, nullptr};

#endif
