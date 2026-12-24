/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ZarithrianCommon.h"

#include "Creature.h"
#include "InstanceScript.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "RSEncounterGate.h"
#include "RSMiniboss.h"

namespace RsZarithrian
{
Creature* FindZarithrian(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != MAP_THE_RUBY_SANCTUM || !bot->GetInstanceId())
        return nullptr;

    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = instance ? instance->GetCreature(RS_BOSS_GENERAL_ZARITHRIAN) : nullptr;
    return boss && boss->IsAlive() ? boss : nullptr;
}

Creature* GetZarithrian(PlayerbotAI* botAI)
{
    Creature* boss = FindZarithrian(botAI);
    return boss && boss->IsInCombat() ? boss : nullptr;
}

bool IsZarithrianLive(PlayerbotAI* botAI) { return GetZarithrian(botAI) != nullptr; }

bool IsZarithrianAtSpot(Creature* boss) { return boss->GetExactDist2d(ZAR_BOSS_SPOT) <= ZAR_BOSS_DRIFT; }

bool IsZarithrianUnit(Unit* unit)
{
    return unit && (unit->GetEntry() == NPC_GENERAL_ZARITHRIAN || unit->GetEntry() == NPC_ONYX_FLAMECALLER ||
                    RsMiniboss::IsCharscale(unit));
}
}
