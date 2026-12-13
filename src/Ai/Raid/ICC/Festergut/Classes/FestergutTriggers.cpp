/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutTriggers.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "FestergutDefensives.h"
#include "FestergutGoo.h"
#include "FestergutStands.h"
#include "FestergutTanks.h"
#include "ICCSeams.h"
#include "Playerbots.h"
#include "Position.h"
#include "RaidDefensive.h"
#include "Spell.h"

using namespace IccFestergut;

bool IccFestergutGooTrigger::IsActive() { return IsFgInGoo(botAI); }

bool IccFestergutPungentDefensiveTrigger::IsActive()
{
    RaidPredictedHit hit;
    return GetFgPungentHit(botAI, hit, true) &&
           static_cast<bool>(GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit));
}

bool IccFestergutPungentCoverTrigger::IsActive() { return GetFgPungentCover(botAI) != RaidCover::None; }

bool IccFestergutTankDefensiveTrigger::IsActive() { return GetFgTankDefensive(botAI, "fg.defensive") != 0; }

bool IccFestergutTankExternalTrigger::IsActive()
{
    std::string spell;
    return GetFgTankExternal(botAI, spell) != nullptr;
}

bool IccFestergutSacrificeHealTrigger::IsActive()
{
    std::string spell;
    return GetFgSacrificeHeal(botAI, spell) != nullptr;
}

bool IccFestergutHolderHealTrigger::IsActive() { return GetFgHolderHeal(botAI) != nullptr; }

bool IccFestergutTankStanceTrigger::IsActive() { return GetFgTankStance(botAI) != nullptr; }

bool IccFestergutPetHoldTrigger::IsActive()
{
    bool const held = IsFgPetHeld(botAI);
    return EncounterHelpers::HasControllableMinion(bot) &&
           (EncounterHelpers::IsMinionStanceWrongForHold(bot, held) || (held && IsFgPetBuffing(bot)));
}

bool IccFestergutBloatSwapTrigger::IsActive() { return IsFgSwapTaunter(botAI); }

bool IccFestergutBloatClearTrigger::IsActive() { return IsFgBloatClear(botAI); }

bool IccFestergutRedirectTrigger::IsActive() { return IsFgRedirectDue(botAI); }

bool IccFestergutBrakeTrigger::IsActive()
{
    Creature* boss = IsFgBraked(botAI) ? GetFgBoss(botAI) : nullptr;
    if (!boss)
        return false;

    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    return bot->GetVictim() == boss || AI_VALUE(Unit*, "current target") == boss ||
           (autoRepeat && autoRepeat->m_targets.GetUnitTarget() == boss);
}

bool IccFestergutStandTrigger::IsActive()
{
    Position spot;
    return GetFgStandWalk(botAI, spot);
}
