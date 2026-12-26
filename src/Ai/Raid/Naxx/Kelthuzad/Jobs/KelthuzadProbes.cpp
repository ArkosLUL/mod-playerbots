/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadProbes.h"

#include "KelthuzadBossHelper.h"
#include "NaxxProbes.h"

namespace NaxxKelthuzad
{
namespace
{
constexpr float GUARDIANS_HEALTH_PCT = 45.0f;

enum class Phase : uint8
{
    Adds = 1,
    Fight = 2,
    Guardians = 3
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"kel.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"kel.holder"};
};
}  // namespace

void NoteBoss(KelthuzadBossHelper& helper)
{
    Unit const* boss = helper.GetBoss();
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    if (helper.IsPhaseOne())
        probes->phase = Phase::Adds;
    else
        probes->phase = boss->GetHealthPct() < GUARDIANS_HEALTH_PCT ? Phase::Guardians : Phase::Fight;

    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxKelthuzad
