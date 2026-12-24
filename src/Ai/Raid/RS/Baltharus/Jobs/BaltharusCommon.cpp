/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BaltharusCommon.h"

#include "Creature.h"
#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RSEncounterGate.h"
#include "RSMiniboss.h"

namespace RsBaltharus
{
Creature* GetBaltharus(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = instance ? instance->GetCreature(RS_BOSS_BALTHARUS_THE_WARBORN) : nullptr;
    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}

bool IsBaltharusLive(PlayerbotAI* botAI) { return GetBaltharus(botAI) != nullptr; }

bool IsBaltharusUnit(Unit* unit)
{
    return unit && (unit->GetEntry() == NPC_BALTHARUS_THE_WARBORN ||
                    unit->GetEntry() == NPC_BALTHARUS_THE_WARBORN_CLONE || RsMiniboss::IsCharscale(unit));
}
}
