/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaDrakesCommon.h"

#include "Creature.h"
#include "ICCData.h"
#include "ICCSindragosa.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"
#include "RaidEncounter.h"
#include "RaidResistAura.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 DRAKE_SLOTS[DRAKE_COUNT] = {SG_DRAKE_DATA_RIMEFANG, SG_DRAKE_DATA_SPINESTALKER};

bool Fights(Player* bot, Creature* drake)
{
    if (!drake || !drake->IsAlive() || !drake->IsInCombat())
        return false;

    return InGroup(bot, drake->GetVictim()) || bot->IsInCombatWith(drake);
}

Creature* FirstFighting(Player* bot)
{
    for (uint8 index = 0; index < DRAKE_COUNT; ++index)
        if (Creature* drake = FightingDrake(bot, index))
            return drake;

    return nullptr;
}
}

Creature* DrakeUnit(Player* bot, uint8 index) { return SlotCreature(bot, DRAKE_SLOTS[index]); }

int DrakeIndex(Unit* unit)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_SG_DRAKE_RIMEFANG:
            return RIMEFANG;
        case NPC_SG_DRAKE_SPINESTALKER:
            return SPINESTALKER;
        default:
            return -1;
    }
}

bool IsDrake(Unit* unit) { return DrakeIndex(unit) >= 0; }

Creature* FightingDrake(Player* bot, uint8 index)
{
    Creature* drake = DrakeUnit(bot, index);
    return Fights(bot, drake) ? drake : nullptr;
}

bool RimefangUp(Creature* rimefang)
{
    return rimefang && rimefang->IsInCombat() && (rimefang->HasReactState(REACT_PASSIVE) || rimefang->IsLevitating());
}

Creature* FocusDrake(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsDrake))
        if (Creature* drake = skull->ToCreature())
            if (Fights(bot, drake))
                return drake;

    Creature* first = FirstFighting(bot);
    if (DrakeIndex(first) == RIMEFANG && RimefangUp(first) && !PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot))
        if (Creature* spinestalker = FightingDrake(bot, SPINESTALKER))
            return spinestalker;

    return first;
}

Creature* GetSgDrake(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || !bot->IsAlive())
        return nullptr;

    Creature* drake = UnitGateLiveUnit<NPC_SG_DRAKE_RIMEFANG, NPC_SG_DRAKE_SPINESTALKER>(botAI);
    return drake && drake->IsAlive() && drake->IsInCombat() ? drake : nullptr;
}

bool IsSgDrakesLive(PlayerbotAI* botAI) { return GetSgDrake(botAI) != nullptr; }

uint8 IccSindragosaDrakesResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_FROST; }
}
