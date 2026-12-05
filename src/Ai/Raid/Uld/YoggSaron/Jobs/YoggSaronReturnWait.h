/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAID_ULDYOGGSARONRETURNWAIT_H
#define PLAYERBOTS_RAID_ULDYOGGSARONRETURNWAIT_H

namespace YoggSaronReturnWait
{
inline constexpr unsigned RETURN_MS = 8000;
inline constexpr unsigned WAIT_MS = 8000;

enum class Way : unsigned char
{
    Hold,
    Defense,
    Any
};

struct Clock
{
    unsigned sinceReleaseMs = 0;
    bool held = false;
    unsigned sinceHeldMs = 0;
};

inline bool Open(Clock const& clock)
{
    return clock.sinceReleaseMs <= RETURN_MS || (clock.held && clock.sinceHeldMs <= WAIT_MS + RETURN_MS);
}

inline bool WaitOver(Clock const& clock) { return clock.held && clock.sinceHeldMs >= WAIT_MS; }

inline Way WayOf(bool otherTauntReady, bool keepsReckoning, bool waitOver)
{
    if (otherTauntReady || waitOver)
        return Way::Any;

    return keepsReckoning ? Way::Defense : Way::Hold;
}
}

#endif
