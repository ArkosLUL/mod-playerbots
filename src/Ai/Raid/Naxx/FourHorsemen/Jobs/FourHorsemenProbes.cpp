/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenProbes.h"

#include "NaxxProbes.h"

namespace NaxxFourHorsemen
{
namespace
{
struct Probes
{
    RaidObs::ObsValue<ObjectGuid> zeliek{"horsemen.zeliek"};
    RaidObs::ObsValue<ObjectGuid> blaumeux{"horsemen.blaumeux"};
};
}  // namespace

void NoteBosses(Unit const* zeliek, Unit const* blaumeux)
{
    Probes* probes = NaxxProbes::For<Probes>(zeliek);
    if (!probes)
        return;

    probes->zeliek = NaxxProbes::HolderOf(zeliek);
    if (blaumeux)
        probes->blaumeux = NaxxProbes::HolderOf(blaumeux);
}
}  // namespace NaxxFourHorsemen
