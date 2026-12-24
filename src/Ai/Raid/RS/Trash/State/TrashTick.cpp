/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashState.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"
#include "TrashDefensives.h"
#include "TrashInterrupts.h"
#include "TrashPack.h"
#include "TrashPlaces.h"
#include "TrashStateWrite.h"
#include "TrashTanks.h"

using namespace RsMiniboss;

namespace RsTrash
{
namespace
{
constexpr uint32 SCAN_MS = 500;

void Refresh(TrashState& state, Player* bot, Creature* unit, uint32 now)
{
    if (state.refreshedMs == now)
        return;

    state.refreshedMs = now;
    if (!state.engagedMs)
        state.engagedMs = now;

    if (Due(state.scanMs, now, SCAN_MS))
    {
        std::vector<Player*> const members = MembersOnMap(bot);
        TrackTrashPack(state, bot, unit, now);
        SeatTrashTanks(state, bot, members, now);
        PlaceTrashTanks(state, bot, members);
        CallTrashHumanTanks(state, bot);
    }

    TrackFlameWaves(state, bot, now);
}
}

void TickTrash(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* unit = EngagedCharscale(botAI);
    if (!bot || !bot->GetInstanceId() || !unit)
        return;

    // mark the pull before any note, notes written without a trace are lost
    if (bot->IsInCombat() && unit->IsInCombat())
        RaidObs::MarkPull(bot->GetMap(), unit, "rs-trash");
    else if (!trashStates.Find(bot->GetInstanceId()))
        return;

    TrashState& state = trashStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    Refresh(state, bot, unit, now);
    UpdateTrashStep(state, bot, now);
    UpdateTrashStand(state, bot);
}
}
