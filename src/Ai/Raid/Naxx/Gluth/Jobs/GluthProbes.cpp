/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthProbes.h"

#include "GluthBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxGluth
{
namespace
{
enum class Phase : uint8
{
    Fight = 1,
    Decimate = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"gluth.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"gluth.holder"};
};
}  // namespace

void NoteBoss(GluthBossHelper& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = helper.BeforeDecimate() ? Phase::Decimate : Phase::Fight;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxGluth
