/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikProbes.h"

#include "GothikBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxGothik
{
namespace
{
enum class Phase : uint8
{
    Waves = 1,
    Down = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"gothik.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"gothik.holder"};
};
}  // namespace

void NoteBoss(GothikBossHelper const& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = helper.IsPhaseTwo() ? Phase::Down : Phase::Waves;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxGothik
