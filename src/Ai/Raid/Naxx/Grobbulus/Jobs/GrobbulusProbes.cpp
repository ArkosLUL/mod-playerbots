/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GrobbulusProbes.h"

#include "NaxxProbes.h"

namespace NaxxGrobbulus
{
namespace
{
struct Probes
{
    RaidObs::ObsValue<ObjectGuid> holder{"grobbulus.holder"};
};
}  // namespace

void NoteBoss(Unit const* boss)
{
    if (Probes* probes = NaxxProbes::For<Probes>(boss))
        probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxGrobbulus
