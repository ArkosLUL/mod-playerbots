/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutTargets.h"

#include <algorithm>

#include "Creature.h"
#include "FestergutState.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
struct TargetMemo
{
    ObjectGuid bot;
    uint32 ms = 0;
    Unit* pick = nullptr;
};

bool IsFgUnit(Unit* unit) { return unit && unit->GetEntry() == NPC_FG_FESTERGUT; }

std::vector<uint32> PetBuffs(Pet* pet)
{
    std::vector<uint32> buffs;
    for (uint8 pos = 0; pos < pet->GetPetAutoSpellSize(); ++pos)
    {
        uint32 const spellId = pet->GetPetAutoSpellOnPos(pos);
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && info->IsPositive() && pet->HasSpell(spellId))
            buffs.push_back(spellId);
    }

    return buffs;
}

Unit* ResolveTarget(PlayerbotAI* botAI, FgState const& state, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (state.brake.count(bot->GetGUID()))
    {
        NoteDerived(bot, "fg.target", "brake");
        return nullptr;
    }

    Unit* pick = GetRaidHumanSkull(botAI, &IsFgUnit);
    NoteDerived(bot, "fg.target", pick ? "skull" : "boss");
    return pick ? pick : boss;
}
}

Unit* GetFgTarget(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    if (!boss)
        return nullptr;

    thread_local TargetMemo memo;
    ObjectGuid const guid = botAI->GetBot()->GetGUID();
    uint32 const now = getMSTime();
    if (memo.bot != guid || memo.ms != now)
    {
        memo.bot = guid;
        memo.ms = now;
        memo.pick = ResolveTarget(botAI, *state, boss);
    }

    return memo.pick;
}

bool IsFgPetHeld(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    return state && !state->petsFree.Get() && IsDutyBot(botAI->GetBot());
}

bool IsFgPetBuffing(Player* bot)
{
    Pet* pet = bot->GetPet();
    return pet && pet->IsAlive() && !PetBuffs(pet).empty();
}

bool HoldFgPetBuffs(Player* bot, bool held, std::vector<uint32>& heldBuffs)
{
    Pet* pet = bot->GetPet();
    if (!pet || !pet->IsAlive())
        return false;

    if (held)
    {
        std::vector<uint32> const buffs = PetBuffs(pet);
        for (uint32 const spellId : buffs)
        {
            pet->ToggleAutocast(sSpellMgr->GetSpellInfo(spellId), false);
            if (std::find(heldBuffs.begin(), heldBuffs.end(), spellId) == heldBuffs.end())
                heldBuffs.push_back(spellId);
        }

        if (!buffs.empty())
            NoteDerived(bot, "fg.petbuffs", "held");

        return !buffs.empty();
    }

    if (heldBuffs.empty())
        return false;

    for (uint32 const spellId : heldBuffs)
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId))
            if (pet->HasSpell(spellId))
                pet->ToggleAutocast(info, true);

    heldBuffs.clear();
    NoteDerived(bot, "fg.petbuffs", "free");
    return true;
}
}
