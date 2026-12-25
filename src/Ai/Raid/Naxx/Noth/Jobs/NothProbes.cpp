/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothProbes.h"

#include "NothBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxNoth
{
namespace
{
enum class Phase : uint8
{
    Ground = 1,
    Balcony = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"noth.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"noth.holder"};
};
}  // namespace

void NoteBoss(NothBossHelper const& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = helper.IsBalconyPhase() ? Phase::Balcony : Phase::Ground;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxNoth
