/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganProbes.h"

#include "HeiganBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxHeigan
{
namespace
{
enum class Phase : uint8
{
    SlowDance = 1,
    FastDance = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"heigan.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"heigan.holder"};
};
}  // namespace

void NoteBoss(HeiganBossHelper const& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = helper.IsFastDance() ? Phase::FastDance : Phase::SlowDance;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxHeigan
