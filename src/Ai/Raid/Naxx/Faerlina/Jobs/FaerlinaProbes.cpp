/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaProbes.h"

#include "FaerlinaSpellIds.h"
#include "NaxxProbes.h"
#include "NaxxSpellIds.h"

namespace NaxxFaerlina
{
namespace
{
enum class Phase : uint8
{
    Calm = 1,
    Frenzy = 2,
    Embrace = 3
};

struct Probes
{
    RaidObs::ObsValue<Phase> phase{"faerlina.phase"};
    RaidObs::ObsValue<ObjectGuid> holder{"faerlina.holder"};
};

Phase PhaseOf(Unit* boss)
{
    if (NaxxSpellIds::HasAnyAura(boss, {NaxxSpellIds::FaerlinaWidowsEmbrace, NaxxSpellIds::FaerlinaWidowsEmbrace25}))
        return Phase::Embrace;

    return NaxxSpellIds::HasAnyAura(boss, {NaxxSpellIds::FaerlinaFrenzy, NaxxSpellIds::FaerlinaFrenzy25})
               ? Phase::Frenzy
               : Phase::Calm;
}
}  // namespace

void NoteBoss(Unit* boss)
{
    Probes* probes = NaxxProbes::For<Probes>(boss);
    if (!probes)
        return;

    probes->phase = PhaseOf(boss);
    probes->holder = NaxxProbes::HolderOf(boss);
}
}  // namespace NaxxFaerlina
