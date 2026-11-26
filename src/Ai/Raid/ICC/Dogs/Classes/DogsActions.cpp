/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsActions.h"

#include "Creature.h"
#include "DogsCommon.h"
#include "DogsDefensives.h"
#include "DogsGuard.h"
#include "DogsTanks.h"
#include "ICCSharedHelpers.h"
#include "Playerbots.h"
#include "RaidDefensive.h"

using namespace IccDogs;

bool IccDogsCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetDogsTankDefensive(botAI, "dogs.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccDogsCastDecimateCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetDogsDecimateCover(botAI);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (IsRaidCoverChannel(cover) && bot->isMoving())
        bot->StopMoving();

    if (!botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, cover);
    return true;
}

bool IccDogsSwapAction::Execute(Event /*event*/)
{
    Creature* dog = GetDogsBoss(botAI);
    if (!dog || !IsDogsSwapTaunter(botAI) || !IccCastClassTaunt(bot, botAI, dog))
        return false;

    AttackDirect(dog);
    return true;
}

bool IccDogsZombieTauntAction::Execute(Event /*event*/)
{
    Unit* zombie = GetDogsZombieTaunt(botAI);
    if (!zombie || !IccCastClassTaunt(bot, botAI, zombie))
        return false;

    AttackDirect(zombie);
    return true;
}

bool IccDogsYieldAction::Execute(Event /*event*/)
{
    Creature* dog = GetDogsBoss(botAI);
    if (!dog)
        return false;

    if (bot->GetVictim() == dog)
        bot->AttackStop();

    if (AI_VALUE(Unit*, "current target") == dog)
        context->GetValue<Unit*>("current target")->Set(nullptr);

    return true;
}
