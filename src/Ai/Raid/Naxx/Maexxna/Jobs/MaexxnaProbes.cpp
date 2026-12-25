/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaProbes.h"

#include "NaxxProbes.h"

namespace NaxxMaexxna
{
namespace
{
constexpr float FRENZY_HEALTH_PCT = 30.0f;

enum class Phase : uint8
{
    Start = 1,
    Frenzy = 2
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"maexxna.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"maexxna.holder"};
};
}  // namespace

void NoteBoss(Unit const* boss)
{
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = boss->GetHealthPct() < FRENZY_HEALTH_PCT ? Phase::Frenzy : Phase::Start;
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxMaexxna
