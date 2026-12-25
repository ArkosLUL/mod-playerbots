/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusProbes.h"

#include "NaxxProbes.h"
#include "ThaddiusBossHelper.h"

namespace NaxxThaddius
{
namespace
{
enum class Phase : uint8
{
    Pets = 1,
    Transition = 2,
    Thaddius = 3
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"thaddius.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"thaddius.holder"};
};
}  // namespace

void NoteBoss(ThaddiusBossHelper& helper)
{
    Unit const* boss = helper.GetBoss();
    Unit const* feugen = helper.GetFeugen();
    Unit const* stalagg = helper.GetStalagg();
    Probes* probes = NaxxProbes::For<Probes>(boss ? boss : feugen ? feugen : stalagg);
    if (!probes)
        return;

    if (helper.IsPhasePet())
    {
        probes->phase = Phase::Pets;
        return;
    }
    if (!boss)
        return;

    if (!helper.IsPhaseTransition())
    {
        probes->phase = Phase::Thaddius;
        probes->holder = NaxxProbes::HolderOf(boss);
    }
    // a bot that never had one of the pair on its threat list would call their fight a transition
    else if (feugen && stalagg)
        probes->phase = Phase::Transition;
}
}  // namespace NaxxThaddius
