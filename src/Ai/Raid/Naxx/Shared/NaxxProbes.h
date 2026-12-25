/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NAXXPROBES_H
#define PLAYERBOTS_NAXXPROBES_H

#include "ObjectGuid.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "Unit.h"

namespace NaxxProbes
{
template <typename Probes>
Probes* For(Unit const* boss)
{
    static RaidInstanceState<Probes> states;
    if (!RaidObs::Active() || !boss || !boss->IsInCombat() || !boss->GetInstanceId())
        return nullptr;

    return &states.For(boss->GetInstanceId());
}

inline ObjectGuid HolderOf(Unit const* boss)
{
    Unit const* victim = boss->GetVictim();
    return victim ? victim->GetGUID() : ObjectGuid::Empty;
}
}  // namespace NaxxProbes

#endif
