/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaDrakesState.h"

#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "ICCHelpers_Shared.h"
#include "ICCSindragosaDrakesCommon.h"
#include "ICCSindragosaDrakesHazards.h"
#include "ICCSindragosaDrakesStands.h"
#include "ICCSindragosaDrakesStateWrite.h"
#include "ICCSindragosaDrakesTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 DUTY_MS = 250;

void RefreshDrakeDuties(DrakeState& st, Player* bot, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_MS)
        return;

    st.dutiesRan = true;
    st.dutyMs = now;
    std::vector<Player*> const members = MembersOnMap(bot);
    AssignTanks(st, bot, members);
    AssignHealers(st, bot, members);
    st.air = static_cast<uint8>(RimefangUp(FightingDrake(bot, RIMEFANG)) ? 1 : 0);
    UpdateRoarClock(st, bot, now);
}
}

void TickSgDrakesEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    bool fighting = false;
    for (uint8 index = 0; index < DRAKE_COUNT; ++index)
        if (Creature* drake = DrakeUnit(bot, index))
            fighting = fighting || (drake->IsAlive() && drake->IsInCombat());

    if (!fighting)
    {
        if (drakeStates.Find(bot->GetInstanceId()))
            drakeStates.Reset(bot->GetInstanceId());
        return;
    }

    Creature* drake = GetSgDrake(botAI);
    if (!drake)
        return;

    IccMarkPull(bot, drake, "sindragosa");

    DrakeState& st = drakeStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    ScanDrakes(st, bot, now);
    RefreshDrakeDuties(st, bot, now);
    CallDrakeHumanTank(st, bot, now);
    UpdateBrake(st, botAI);
    UpdateStand(st, botAI, now);
}
}
