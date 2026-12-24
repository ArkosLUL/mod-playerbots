/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaState.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "SavianaAirPhase.h"
#include "SavianaCommon.h"
#include "SavianaDefensives.h"
#include "SavianaPlaces.h"
#include "SavianaStateWrite.h"
#include "SavianaTanks.h"
#include "Timer.h"

using namespace RsMiniboss;

namespace RsSaviana
{
namespace
{
constexpr uint32 SEARCH_MS = 500;
constexpr uint32 SCAN_MS = 500;
constexpr uint32 MARK_MS = 200;
constexpr float SEARCH_RANGE = 200.0f;

Creature* FindBoss(SavianaState& state, Player* bot, uint32 now)
{
    Creature* boss = CreatureOf(bot, state.boss);
    if (!boss && Due(state.searchMs, now, SEARCH_MS))
    {
        std::vector<Creature*> const found = CreaturesNear(bot, {NPC_SAVIANA_RAGEFIRE}, SEARCH_RANGE);
        boss = found.empty() ? nullptr : found.front();
        state.boss = boss ? boss->GetGUID() : ObjectGuid::Empty;
    }

    return boss && boss->IsInCombat() ? boss : nullptr;
}

void Refresh(SavianaState& state, PlayerbotAI* botAI, Creature* boss, uint32 now)
{
    if (state.refreshedMs == now)
        return;

    state.refreshedMs = now;
    bool const air = boss->HasReactState(REACT_PASSIVE);
    if (air && state.phase.Get() != SAV_PHASE_AIR)
        state.markedThisFlight.clear();

    state.phase = air ? SAV_PHASE_AIR : SAV_PHASE_GROUND;
    state.holder = boss->GetVictim() ? boss->GetVictim()->GetGUID() : ObjectGuid::Empty;

    bool const enraged = boss->HasAura(SPELL_SAV_ENRAGE);
    if (enraged && !state.enrage.Get())
        state.enrageMs = now;

    state.enrage = enraged ? 1 : 0;

    Player* bot = botAI->GetBot();
    bool const scan = Due(state.scanMs, now, SCAN_MS);
    bool const marks = Due(state.markMs, now, MARK_MS);
    if (!scan && !marks)
        return;

    std::vector<Player*> const members = MembersOnMap(bot);
    if (scan)
    {
        Creature* stray = EngagedCharscale(botAI);
        state.stray = stray ? stray->GetGUID() : ObjectGuid::Empty;
        SeatSavianaTanks(state, boss, members, now);
        DealSavianaPlaces(state, members);
        CallSavianaHumanTank(state, bot, boss);
    }

    if (marks)
        TrackSavianaMarks(state, members, now);
}
}

void TickSaviana(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return;

    SavianaState& state = savianaStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    Creature* boss = FindBoss(state, bot, now);
    if (!boss)
        return;

    Refresh(state, botAI, boss, now);
    UpdateSavianaYield(state, bot, boss);
    UpdateSavianaStep(state, bot);
    UpdateSavianaStand(state, bot, boss);
}
}
