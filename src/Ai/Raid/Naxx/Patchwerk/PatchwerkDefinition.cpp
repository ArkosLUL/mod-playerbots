/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"

namespace
{
void DefinePatchwerk(EncounterBuilder& /*e*/) {}
}  // namespace

EncounterDefinition const& NaxxPatchwerkDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_PATCHWERK, BossStateGate, "patchwerk", &DefinePatchwerk);
    return definition;
}
