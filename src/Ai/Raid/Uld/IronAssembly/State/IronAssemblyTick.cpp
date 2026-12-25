/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyState.h"

#include "Group.h"
#include "IronAssemblyBattleRez.h"
#include "IronAssemblyLastRune.h"
#include "IronAssemblyMeltdown.h"
#include "IronAssemblyNature.h"
#include "IronAssemblyPredict.h"
#include "IronAssemblyRebuff.h"
#include "IronAssemblyStands.h"
#include "IronAssemblyStateWrite.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"
#include "UldHardMode.h"
#include "Unit.h"

#include <algorithm>
#include <cstdio>

namespace UldIronAssembly
{
namespace
{
void NoteIronAssemblyCircle(Map* map, uint32 spellId, Position const& origin, float radius, float clearance)
{
    char params[48];
    snprintf(params, sizeof(params), "\"rad\":%.1f,\"clear\":%.1f", radius, clearance);

    RaidObs::NoteHazard(map, spellId, origin, "circle", params,
                        ULDUAR_IRON_ASSEMBLY_HAZARD_NOTE_INTERVAL_MS);
}

void TickIronAssemblyObs(IronAssemblyEncounterState& state, Player* bot, IronAssemblyTargets const& targets)
{
    if (!RaidObs::Active())
        return;

    uint8 alive = 0;
    if (targets.steelbreaker)
        alive |= 1;
    if (targets.molgeim)
        alive |= 2;
    if (targets.brundir)
        alive |= 4;

    state.membersAlive = alive;

    if (state.hazardNoteMs &&
        GetMSTimeDiffToNow(state.hazardNoteMs) < ULDUAR_IRON_ASSEMBLY_HAZARD_NOTE_INTERVAL_MS)
        return;

    state.hazardNoteMs = getMSTime();

    Map* map = bot->GetMap();

    if (targets.brundir)
    {
        if (IronAssemblyOverloadActive(targets.brundir))
            NoteIronAssemblyCircle(map, SPELL_OVERLOAD_DAMAGE, targets.brundir->GetPosition(),
                                   ULDUAR_IRON_ASSEMBLY_OVERLOAD_RADIUS,
                                   ULDUAR_IRON_ASSEMBLY_OVERLOAD_CLEARANCE);

        uint32 tendrils = 0;
        if (targets.brundir->HasAura(SPELL_LIGHTNING_TENDRILS_25_MAN))
            tendrils = SPELL_LIGHTNING_TENDRILS_DAMAGE_25_MAN;
        else if (targets.brundir->HasAura(SPELL_LIGHTNING_TENDRILS_10_MAN))
            tendrils = SPELL_LIGHTNING_TENDRILS_DAMAGE_10_MAN;

        if (tendrils)
            NoteIronAssemblyCircle(map, tendrils, targets.brundir->GetPosition(),
                                   ULDUAR_IRON_ASSEMBLY_TENDRILS_RADIUS,
                                   ULDUAR_IRON_ASSEMBLY_TENDRILS_CLEARANCE);
    }

    Group* group = bot->GetGroup();
    if (!group)
        return;

    uint32 const instanceId = bot->GetInstanceId();
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (IronAssemblyMemberCounts(member, instanceId) && IronAssemblyHasOverwhelmingPower(member))
            NoteIronAssemblyCircle(map, SPELL_MELTDOWN, member->GetPosition(),
                                   ULDUAR_IRON_ASSEMBLY_MELTDOWN_RADIUS,
                                   ULDUAR_IRON_ASSEMBLY_MELTDOWN_CLEARANCE);
    }
}

void UpdateIronAssemblyEngage(IronAssemblyEncounterState& state, IronAssemblyTargets const& targets)
{
    if (!IronAssemblyTargetsEngaged(targets))
        return;

    if (!state.engagedAtMs && targets.AliveCount() == 3)
        state.engagedAtMs = std::max<uint32>(getMSTime(), 1);
}
}

void TickIronAssembly(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID || !bot->GetInstanceId() || !IronAssemblyBotInHall(bot))
        return;

    IronAssemblyTargets targets;
    GatherIronAssemblyTargets(botAI, targets);

    IronAssemblyEncounterState& state = ironAssemblyStates.For(bot->GetInstanceId());
    state.refreshMs = std::max<uint32>(getMSTime(), 1);
    UpdateIronAssemblyEngage(state, targets);
    if (!IronAssemblyTargetsEngaged(targets))
        return;

    TickIronAssemblyObs(state, bot, targets);
    UpdateIronAssemblyLastRune(state, botAI, bot, targets);
    IronAssemblyTickPrediction(state, botAI, targets.steelbreaker);

    if (bot->getClass() == CLASS_SHAMAN)
        ElectIronAssemblyNatureTotem(state, bot);

    if (IronAssemblyTakesRaidSpot(botAI, bot))
    {
        UpdateIronAssemblyStackShift(state, botAI);
        if (IsSteelbreakerEmpowered(botAI, targets.steelbreaker, targets.molgeim, targets.brundir))
            EnsureIronAssemblySpreadSlot(state, botAI, bot);
    }

    if (PlayerbotAI::IsTank(bot))
        UpdateIronAssemblyMeltdownRunner(state, botAI, bot, targets);

    if (bot->getClass() == CLASS_DRUID && !PlayerbotAI::IsTank(bot))
        ElectIronAssemblyRez(state, botAI, bot, targets);

    UpdateIronAssemblyTankRises(state, bot);
}

void ResetIronAssemblyEncounter(PlayerbotAI* botAI)
{
    IronAssemblyEncounterState* state = ironAssemblyStates.Find(botAI->GetBot()->GetInstanceId());
    if (!state)
        return;

    state->engagedAtMs = 0;
    state->meltdownRunners.clear();
    state->rezDruid = ObjectGuid::Empty;
    state->rezTank = ObjectGuid::Empty;
    state->tankUpAtMs.clear();
    state->lastRune = IronAssemblyLastRune();
    state->steelbreakerAloneAtMs = 0;
    PredictiveHealing::Stop(state->prediction);
}
}
