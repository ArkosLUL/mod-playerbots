/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironProbes.h"

#include "SapphironBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxSapphiron
{
namespace
{
enum class Phase : uint8
{
    Ground = 1,
    Flight = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"sapphiron.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"sapphiron.holder"};
};
}  // namespace

void NoteBoss(SapphironBossHelper& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = helper.IsPhaseFlight() ? Phase::Flight : Phase::Ground;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxSapphiron
