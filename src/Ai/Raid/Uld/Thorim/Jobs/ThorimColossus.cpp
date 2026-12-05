/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimColossus.h"

#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "ThorimGauntlet.h"
#include "ThorimSquads.h"
#include "ThorimState.h"
#include "Timer.h"
#include "Unit.h"

namespace UldThorim
{
namespace
{
void NoteRunicSmashLane(Player* bot, Unit* colossus, bool leftLane, uint32 spellId)
{
    if (!RaidObs::Active())
        return;

    RaidObs::NoteHazard(bot->GetMap(), spellId, colossus->GetPosition(), "lane",
                        leftLane ? "\"side\":\"left\"" : "\"side\":\"right\"",
                        ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS);
}

bool ThorimClearOfRunicSmash(Player const* bot, bool safeLeftLane)
{
    float const clearance =
        ULDUAR_THORIM_RUNIC_SMASH_RADIUS + bot->GetCombatReach() + ULDUAR_THORIM_RUNIC_SMASH_MARGIN;
    return safeLeftLane ? bot->GetPositionX() >= ULDUAR_THORIM_RUNIC_SMASH_LEFT_HAND_MAX_X + clearance
                        : bot->GetPositionX() <= ULDUAR_THORIM_RUNIC_SMASH_RIGHT_HAND_MIN_X - clearance;
}

Unit* ThorimBarrierBailColossus(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return nullptr;

    if (!PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsTank(bot) || !NearThorimEncounter(bot) ||
        GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet)
        return nullptr;

    return GetThorimRunicColossus(botAI);
}

bool ThorimColossusShielded(Unit* colossus)
{
    return colossus && colossus->IsAlive() && colossus->HasAura(SPELL_THORIM_RUNIC_BARRIER);
}
}

void TickRunicSmash(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    if (!NearThorimEncounter(bot))
        return;

    if (state.smashScanMs && GetMSTimeDiffToNow(state.smashScanMs) < ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS)
        return;

    state.smashScanMs = getMSTime();

    if (!state.gauntletTraced && bot->IsInCombat())
    {
        state.gauntletTraced = true;
        RaidObs::MarkPull(bot->GetMap(), GetThorim(botAI));
    }

    Unit* colossus = GetThorimRunicColossus(botAI);

    if (!colossus || !colossus->IsAlive() || colossus->IsInCombat())
    {
        state.runicSmashSide = 0;
        state.runicSmashSeenMs = 0;
        return;
    }

    if (colossus->FindCurrentSpellBySpellId(SPELL_THORIM_RUNIC_SMASH_LEFT))
    {
        state.runicSmashSide = SPELL_THORIM_RUNIC_SMASH_LEFT;
        state.runicSmashSeenMs = state.smashScanMs;
        NoteRunicSmashLane(bot, colossus, true, SPELL_THORIM_RUNIC_SMASH_LEFT);
    }
    else if (colossus->FindCurrentSpellBySpellId(SPELL_THORIM_RUNIC_SMASH_RIGHT))
    {
        state.runicSmashSide = SPELL_THORIM_RUNIC_SMASH_RIGHT;
        state.runicSmashSeenMs = state.smashScanMs;
        NoteRunicSmashLane(bot, colossus, false, SPELL_THORIM_RUNIC_SMASH_RIGHT);
    }
}

bool ThorimPreferredGauntletLane(PlayerbotAI* botAI, bool& useLeftLane)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return false;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || !state->runicSmashSide)
        return false;

    useLeftLane = state->runicSmashSide == SPELL_THORIM_RUNIC_SMASH_RIGHT;
    return true;
}

bool ThorimRunicSmashImminent(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return false;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || !state->runicSmashSeenMs)
        return false;

    return GetMSTimeDiffToNow(state->runicSmashSeenMs) < ULDUAR_THORIM_RUNIC_SMASH_LATCH_MS;
}

bool ThorimRunicSmashArmed(PlayerbotAI* botAI, Player* bot)
{
    return bot && ThorimRunicSmashImminent(botAI) && bot->GetPositionZ() <= ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD &&
           PastThorimPortcullis(bot) && GetThorimSquad(botAI, bot) == ThorimSquad::Gauntlet;
}

void ThorimTickRunicSmashCastBreaks(ThorimEncounterState& state, PlayerbotAI* botAI)
{
    if (!state.runicSmashSeenMs || GetMSTimeDiffToNow(state.runicSmashSeenMs) >= ULDUAR_THORIM_RUNIC_SMASH_LATCH_MS)
        return;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group)
        return;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        PlayerbotAI* memberAI = member ? GET_PLAYERBOT_AI(member) : nullptr;
        if (!memberAI || !MemberCounts(member, bot->GetInstanceId()) || member->HasUnitState(UNIT_STATE_ROOT))
            continue;

        Spell* cast = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!cast || cast->getState() != SPELL_STATE_PREPARING || !member->IsMovementPreventedByCasting() ||
            cast->GetCastTimeRemaining() <= static_cast<int32>(ULDUAR_THORIM_CAMP_CAST_BREAK_MIN_MS))
            continue;

        ThorimMine& mine = state.mine[member->GetGUID()];
        if (mine.smashBreakMs && GetMSTimeDiffToNow(mine.smashBreakMs) < ULDUAR_THORIM_RUNIC_SMASH_BREAK_GAP_MS)
            continue;

        if (!ThorimRunicSmashArmed(memberAI, member) || !IsThorimRunicSmashDodgeDue(memberAI, member))
            continue;

        mine.smashBreakMs = getMSTime();
        memberAI->RequestSpellInterrupt();
        RaidObs::Note(member, "thorim.smashbreak", cast->GetSpellInfo()->SpellName[0]);
    }
}

void ThorimTickBarrierBail(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || bot->GetMapId() != ULDUAR_MAP_ID)
        return;

    if (!PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsTank(bot) || !NearThorimEncounter(bot))
        return;

    if (!ThorimColossusShielded(ThorimBarrierBailColossus(botAI, bot)))
    {
        state.barrierBailing.erase(bot->GetGUID());
        return;
    }

    if (state.barrierBailing.count(bot->GetGUID()))
    {
        if (bot->GetHealthPct() >= ULDUAR_THORIM_BARRIER_RESUME_HEALTH_PCT)
            state.barrierBailing.erase(bot->GetGUID());

        return;
    }

    if (bot->GetHealthPct() <= ULDUAR_THORIM_BARRIER_BAIL_HEALTH_PCT)
        state.barrierBailing.insert(bot->GetGUID());
}

bool ThorimBarrierBailLatched(PlayerbotAI* botAI, Player* bot)
{
    if (!ThorimColossusShielded(ThorimBarrierBailColossus(botAI, bot)))
        return false;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    return state && state->barrierBailing.count(bot->GetGUID());
}

bool IsThorimRunicSmashDodgeDue(PlayerbotAI* botAI, Player* bot)
{
    bool safeLane = false;
    if (!ThorimRunicSmashImminent(botAI) || !ThorimPreferredGauntletLane(botAI, safeLane))
        return false;

    if (bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD)
        return false;

    if (GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet)
        return false;

    if (ThorimClearOfRunicSmash(bot, safeLane))
        return false;

    uint8 index = 0;
    return ThorimResolveGauntletIndex(botAI, bot, index);
}

bool IsThorimBarrierBailDue(PlayerbotAI* botAI, Player* bot)
{
    if (!ThorimBarrierBailLatched(botAI, bot))
        return false;

    Unit* colossus = GetThorimRunicColossus(botAI);
    return colossus && bot->GetDistance(colossus) < ULDUAR_THORIM_BARRIER_BAIL_DISTANCE;
}
}
