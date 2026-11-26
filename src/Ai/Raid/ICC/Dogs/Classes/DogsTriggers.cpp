/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsTriggers.h"

#include "Creature.h"
#include "DogsCommon.h"
#include "DogsDefensives.h"
#include "DogsGuard.h"
#include "DogsTanks.h"
#include "Playerbots.h"
#include "RaidDefensive.h"

using namespace IccDogs;

bool IccDogsTankDefensiveTrigger::IsActive() { return GetDogsTankDefensive(botAI, "dogs.defensive") != 0; }

bool IccDogsDecimateCoverTrigger::IsActive() { return GetDogsDecimateCover(botAI) != RaidCover::None; }

bool IccDogsSwapTrigger::IsActive() { return IsDogsSwapTaunter(botAI); }

bool IccDogsZombieTauntTrigger::IsActive() { return GetDogsZombieTaunt(botAI) != nullptr; }

bool IccDogsYieldTrigger::IsActive()
{
    Creature* dog = GetDogsBoss(botAI);
    return dog && IsDogsYielding(botAI) && (bot->GetVictim() == dog || AI_VALUE(Unit*, "current target") == dog);
}
