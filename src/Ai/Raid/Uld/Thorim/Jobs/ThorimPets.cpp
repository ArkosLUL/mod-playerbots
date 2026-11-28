/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimPets.h"

#include <vector>

#include "CharmInfo.h"
#include "MotionMaster.h"
#include "PetDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SpellAuraDefines.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThorimRing.h"
#include "ThorimSquads.h"
#include "ThorimStands.h"
#include "ThorimState.h"
#include "Timer.h"
#include "Unit.h"

namespace UldThorim
{
namespace
{

constexpr uint32 ULDUAR_THORIM_PET_RECALL_INTERVAL_MS = 2000;

}

bool ThorimStrayPets(PlayerbotAI* botAI, Player* bot, std::vector<Unit*>& out)
{
    out.clear();

    if (!botAI || !bot || !ThorimSplitActive(botAI))
        return false;

    ThorimSquad const squad = GetThorimSquad(botAI, bot);
    if (squad == ThorimSquad::None)
        return false;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state)
        return false;

    Position const& centre = ULDUAR_THORIM_NEAR_ARENA_CENTER;

    for (Unit* pet : bot->m_Controlled)
    {
        if (!pet || !pet->IsAlive() || pet->IsTotem())
            continue;

        if (!pet->IsPet() && !pet->IsGuardian())
            continue;

        if (!pet->IsInWorld() || pet->GetMapId() != bot->GetMapId())
            continue;

        bool home;
        if (squad == ThorimSquad::Arena)
            home = ThorimInArenaBox(pet) && pet->GetExactDist2d(centre.GetPositionX(), centre.GetPositionY()) <=
                                                ULDUAR_THORIM_ARENA_LEASH_RADIUS;
        else
            home = pet->GetExactDist2d(bot->GetPositionX(), bot->GetPositionY()) <=
                   ULDUAR_THORIM_PET_OWNER_LEASH_RADIUS;

        if (home)
            continue;

        auto const sent = state->petRecallMs.find(pet->GetGUID());
        if (sent != state->petRecallMs.end() &&
            GetMSTimeDiffToNow(sent->second) < ULDUAR_THORIM_PET_RECALL_INTERVAL_MS)
            continue;

        out.push_back(pet);
    }

    return !out.empty();
}

void ThorimRecallPet(Player* bot, Unit* pet)
{
    if (!bot || !pet)
        return;

    if (!ThorimStateOf(bot))
        return;

    ThorimNotePetRecall(bot, pet);

    pet->AttackStop();
    pet->CastStop();
    pet->GetMotionMaster()->MoveFollow(bot, PET_FOLLOW_DIST, pet->GetFollowAngle());

    CharmInfo* charmInfo = pet->GetCharmInfo();
    if (!charmInfo)
        return;

    charmInfo->SetCommandState(COMMAND_FOLLOW);
    charmInfo->SetIsCommandAttack(false);
    charmInfo->SetIsAtStay(false);
    charmInfo->SetIsReturning(true);
    charmInfo->SetIsCommandFollow(true);
    charmInfo->SetIsFollowing(false);
    charmInfo->RemoveStayPosition();
}

namespace
{

uint8 ThorimPetRingSlot(PlayerbotAI* botAI, Player* bot)
{
    uint8 slot = 0;
    if (GetThorimPhase2Role(botAI, bot) == ThorimPhase2Role::MeleeRing && MeleeSlotOf(bot, slot))
        return slot;

    return static_cast<uint8>(bot->GetGUID().GetCounter() % ULDUAR_THORIM_MELEE_SLOTS);
}

}

bool ThorimPetsOffRingSlot(PlayerbotAI* botAI, Player* bot, std::vector<Unit*>& out)
{
    out.clear();

    if (!botAI || !bot || !ThorimPhase2Active(botAI))
        return false;

    Unit* boss = GetThorim(botAI);
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!boss || !state || !state->ringLatched)
        return false;

    float const bearing = state->ringSlots[ThorimPetRingSlot(botAI, bot)].composed;

    for (Unit* pet : bot->m_Controlled)
    {
        if (!pet || !pet->IsAlive() || pet->IsTotem())
            continue;

        if (!pet->IsPet() && !pet->IsGuardian())
            continue;

        if (pet->GetVictim() != boss)
            continue;

        if (AbsAngleDelta(BearingFromBoss(boss, pet->GetPositionX(), pet->GetPositionY()), bearing) <=
            ULDUAR_THORIM_PET_SLOT_TOLERANCE)
            continue;

        auto const sent = state->petRecallMs.find(pet->GetGUID());
        if (sent != state->petRecallMs.end() &&
            GetMSTimeDiffToNow(sent->second) < ULDUAR_THORIM_PET_RECALL_INTERVAL_MS)
            continue;

        out.push_back(pet);
    }

    return !out.empty();
}

void ThorimSendPetToRingSlot(PlayerbotAI* botAI, Player* bot, Unit* pet)
{
    if (!botAI || !bot || !pet)
        return;

    Unit* boss = GetThorim(botAI);
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!boss || !state || !state->ringLatched)
        return;

    ThorimNotePetOrder(bot, pet);

    float const relative = Position::NormalizeOrientation(
        state->ringSlots[ThorimPetRingSlot(botAI, bot)].composed - boss->GetOrientation());

    pet->GetMotionMaster()->MoveChase(boss, ChaseRange(0.0f, 0.0f),
                                      ChaseAngle(relative, ULDUAR_THORIM_PET_SLOT_TOLERANCE));
}

void ThorimTickGuardianTaunts(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot)
        return;

    for (Unit* unit : bot->m_Controlled)
    {
        if (!unit || !unit->IsAlive() || unit->IsPet() || unit->IsTotem())
            continue;

        CharmInfo* charmInfo = unit->GetCharmInfo();
        if (!charmInfo)
            continue;

        for (uint8 pos = 0; pos < MAX_SPELL_CHARM; ++pos)
        {
            CharmSpellInfo const* slot = charmInfo->GetCharmSpell(pos);
            if (!slot || slot->GetType() != ACT_ENABLED)
                continue;

            SpellInfo const* info = sSpellMgr->GetSpellInfo(slot->GetAction());
            if (!info || (!info->HasAura(SPELL_AURA_MOD_TAUNT) && !info->HasEffect(SPELL_EFFECT_ATTACK_ME)))
                continue;

            charmInfo->ToggleCreatureAutocast(info, false);
            RaidObs::Note(bot, "thorim.guardiantaunt", info->SpellName[0]);
        }
    }
}
}
