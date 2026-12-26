/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanProbes.h"

#include "AnubrekhanBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxAnubrekhan
{
namespace
{
enum class Phase : uint8
{
    Normal = 1,
    Swarm = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"rekhan.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"rekhan.holder"};
};
}  // namespace

void NoteBoss(AnubrekhanBossHelper const& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = helper.IsLocustSwarmActive() ? Phase::Swarm : Phase::Normal;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxAnubrekhan
