/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideState.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace IccPutricide
{
namespace
{
constexpr uint8 CLOUD_REPICK_STACKS = 2;
}

RaidInstanceState<PpState> ppStates;

PpState* LiveState(PlayerbotAI* botAI, Creature** boss)
{
    Creature* putricide = GetPpBoss(botAI);
    if (boss)
        *boss = putricide;

    return putricide ? ppStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

std::vector<Creature*> Resolve(Player* bot, std::vector<Add> const& adds)
{
    std::vector<Creature*> out;
    for (Add const& add : adds)
        if (Creature* unit = bot->GetMap()->GetCreature(add.guid))
            if (unit->IsAlive() && unit->IsInCombat())
                out.push_back(unit);

    return out;
}

Creature* KillPick(Player* bot, std::vector<Add> const& adds)
{
    Creature* pick = nullptr;
    for (Creature* unit : Resolve(bot, adds))
        if (!pick || std::make_tuple(unit->GetHealthPct(), unit->GetGUID()) <
                         std::make_tuple(pick->GetHealthPct(), pick->GetGUID()))
            pick = unit;

    return pick;
}

bool IsVictimOf(std::vector<Add> const& adds, ObjectGuid guid)
{
    return std::any_of(adds.begin(), adds.end(), [guid](Add const& add) { return add.victim == guid; });
}

bool IsHolder(Player* bot, PpState const& st) { return !st.holder.IsEmpty() && st.holder == bot->GetGUID(); }

bool IsTankHolder(Player* bot, PpState const& st) { return IsHolder(bot, st) && IsTankPlayer(bot); }

bool CloudRepicking(Add const& cloud) { return cloud.victim.IsEmpty() || cloud.stacks <= CLOUD_REPICK_STACKS; }

Creature* KiteCloud(PpState const& st, Player* bot)
{
    for (Add const& cloud : st.clouds)
        if (cloud.victim == bot->GetGUID())
            if (Creature* unit = bot->GetMap()->GetCreature(cloud.guid))
                if (unit->IsAlive())
                    return unit;

    return nullptr;
}

bool IsCarrier(PpState const& st, Player* bot)
{
    return std::find(st.carriers.begin(), st.carriers.end(), bot->GetGUID()) != st.carriers.end();
}
}
