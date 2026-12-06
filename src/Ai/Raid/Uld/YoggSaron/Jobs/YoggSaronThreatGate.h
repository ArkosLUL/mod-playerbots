/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAID_ULDYOGGSARONTHREATGATE_H
#define PLAYERBOTS_RAID_ULDYOGGSARONTHREATGATE_H

namespace YoggSaronThreatGate
{
inline constexpr float START_SHARE = 0.8f;
inline constexpr float KEEP_SHARE = 0.95f;
inline constexpr float MELEE_TAKEOVER = 1.1f;
inline constexpr float RANGED_TAKEOVER = 1.3f;
inline constexpr float LANDING_MARGIN = 20000.0f;

inline bool Allows(float own, float tank, bool holding, bool inMeleeReach)
{
    float const takeover = (inMeleeReach ? MELEE_TAKEOVER : RANGED_TAKEOVER) * tank;

    return own < (holding ? KEEP_SHARE : START_SHARE) * tank && own + LANDING_MARGIN < takeover;
}
}

#endif
