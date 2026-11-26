/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsCommon.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidEncounter.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccDogs
{
namespace
{
using IcecrownHelpers::TauntName;
}

uint32 Wounds(Unit* unit)
{
    Aura const* aura = unit->GetAura(SPELL_DOGS_MORTAL_WOUND);
    return aura ? aura->GetStackAmount() : 0;
}

bool CastingDecimate(Creature* dog)
{
    Spell* spell = dog->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return spell && spell->GetSpellInfo() && spell->GetSpellInfo()->Id == SPELL_DOGS_DECIMATE;
}

Creature* GetDogsBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->IsAlive())
        return nullptr;

    Creature* dog = UnitGateLiveUnit<NPC_STINKY, NPC_PRECIOUS>(botAI);
    return dog && dog->IsAlive() && dog->IsInCombat() ? dog : nullptr;
}

bool IsDogsLive(PlayerbotAI* botAI) { return GetDogsBoss(botAI) != nullptr; }
}
