/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianState.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include "ZarithrianApproach.h"
#include "ZarithrianCommon.h"
#include "ZarithrianDefensives.h"
#include "ZarithrianPlaces.h"
#include "ZarithrianStateWrite.h"
#include "ZarithrianTanks.h"
#include "ZarithrianTargets.h"

using namespace RsMiniboss;

namespace RsZarithrian
{
namespace
{
constexpr uint32 SCAN_MS = 500;

void Refresh(ZarithrianState& state, PlayerbotAI* botAI, Creature* boss, uint32 now)
{
    if (state.refreshedMs == now)
        return;

    if (!state.refreshedMs)
        state.approaches.clear();

    state.refreshedMs = now;
    state.holder = boss->GetVictim() ? boss->GetVictim()->GetGUID() : ObjectGuid::Empty;

    uint32 const worn = Stacks(boss->GetVictim(), SPELL_ZAR_CLEAVE_ARMOR);
    if (worn >= ZAR_SWAP_STACKS && state.armor.Get() < ZAR_SWAP_STACKS)
        state.wornMs = now;

    state.armor = worn;
    TrackZarithrianRoar(state, boss, now);
    if (!Due(state.scanMs, now, SCAN_MS))
        return;

    Player* bot = botAI->GetBot();
    std::vector<Player*> const members = MembersOnMap(bot);
    TrackZarithrianAdds(state, botAI, boss, now);
    SeatZarithrianTanks(state, bot, boss, members, now);
    PickZarithrianFearKeepers(state, bot, members);
    DealZarithrianPlaces(state, members);
    CallZarithrianHumanTank(state, bot, boss);
}
}

void TickZarithrian(PlayerbotAI* botAI)
{
    Creature* boss = FindZarithrian(botAI);
    if (!boss)
        return;

    Player* bot = botAI->GetBot();
    ZarithrianState& state = zarithrianStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!boss->IsInCombat())
    {
        UpdateZarithrianApproach(state, botAI, boss, now);
        TellZarithrianLane(state, botAI, boss);
        return;
    }

    Refresh(state, botAI, boss, now);
    UpdateZarithrianYield(state, bot, boss);
    UpdateZarithrianStand(state, bot, boss);
}
}
