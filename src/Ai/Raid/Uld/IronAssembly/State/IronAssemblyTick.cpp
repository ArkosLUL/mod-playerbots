/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyBattleRez.h"
#include "IronAssemblyLastRune.h"
#include "IronAssemblyMeltdown.h"
#include "IronAssemblyNature.h"
#include "IronAssemblyPunch.h"
#include "IronAssemblyRebuff.h"
#include "IronAssemblyStands.h"
#include "IronAssemblyStateWrite.h"
#include "PlayerbotAI.h"
#include "Timer.h"

#include <algorithm>
#include <cstdio>

namespace UldIronAssembly
{
namespace
{
void NoteCircle(uint32 spellId, Unit* origin, float radius, float clearance)
{
    char params[48];
    snprintf(params, sizeof(params), "\"rad\":%.1f,\"clear\":%.1f", radius, clearance);
    RaidObs::NoteHazard(origin->GetMap(), spellId, origin->GetPosition(), "circle", params,
                        ULDUAR_IRON_ASSEMBLY_HAZARD_NOTE_INTERVAL_MS);
}

void NoteFight(IronAssemblyEncounterState& state, Player* bot)
{
    if (!RaidObs::Active())
        return;

    CouncilView const& view = ViewOf(bot);
    IronAssemblyTargets const& members = view.members;
    state.membersAlive =
        static_cast<uint8>((members.steelbreaker ? 1 : 0) | (members.molgeim ? 2 : 0) | (members.brundir ? 4 : 0));

    if (state.hazardNoteMs && GetMSTimeDiffToNow(state.hazardNoteMs) < ULDUAR_IRON_ASSEMBLY_HAZARD_NOTE_INTERVAL_MS)
        return;

    state.hazardNoteMs = getMSTime();
    if (view.overload)
        NoteCircle(SPELL_OVERLOAD_DAMAGE, members.brundir, ULDUAR_IRON_ASSEMBLY_OVERLOAD_RADIUS,
                   ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE);

    if (view.tendrils)
        NoteCircle(members.brundir->HasAura(SPELL_LIGHTNING_TENDRILS_25_MAN) ? SPELL_LIGHTNING_TENDRILS_DAMAGE_25_MAN
                                                                             : SPELL_LIGHTNING_TENDRILS_DAMAGE_10_MAN,
                   members.brundir, ULDUAR_IRON_ASSEMBLY_TENDRILS_RADIUS, ULDUAR_IRON_ASSEMBLY_TENDRILS_CLEARANCE);

    for (Player* member : Raid(bot))
        if (PowerLeftMs(member))
            NoteCircle(SPELL_MELTDOWN, member, ULDUAR_IRON_ASSEMBLY_MELTDOWN_RADIUS,
                       ULDUAR_IRON_ASSEMBLY_MELTDOWN_CLEARANCE);
}
}

void TickIronAssembly(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    if (!InHall(bot))
        return;

    IronAssemblyEncounterState& state = ironAssemblyStates.For(bot->GetInstanceId());
    uint32 const now = std::max<uint32>(getMSTime(), 1);
    state.refreshMs = now;

    CouncilView const& view = ViewOf(bot);
    if (!view.active)
        return;

    if (!state.engagedAtMs && view.members.AliveCount() == 3)
        state.engagedAtMs = now;

    NoteFight(state, bot);
    UpdateLastRune(state, bot);
    TickPrediction(state, bot);

    if (bot->getClass() == CLASS_SHAMAN)
        ElectNatureTotem(state, bot);

    if (view.ranged)
    {
        state.stackShiftHeading = StackOf(bot).heading;
        if (view.empowered)
            EnsureSpreadSlot(state, bot);
    }

    if (view.tank)
        UpdateMeltdownRunner(state, bot);
    else if (bot->getClass() == CLASS_DRUID)
        UpdateRez(state, bot);

    UpdateTankRises(state, bot);
}
}
