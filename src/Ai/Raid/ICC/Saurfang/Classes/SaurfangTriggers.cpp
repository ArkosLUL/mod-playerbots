/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangTriggers.h"

#include "Creature.h"
#include "ICCSeams.h"
#include "Playerbots.h"
#include "Position.h"
#include "RaidDefensive.h"
#include "SaurfangCommon.h"
#include "SaurfangControl.h"
#include "SaurfangCovers.h"
#include "SaurfangDefensives.h"
#include "SaurfangKite.h"
#include "SaurfangMarks.h"
#include "SaurfangOpening.h"
#include "SaurfangProtect.h"
#include "SaurfangStands.h"
#include "SaurfangTanks.h"
#include "SaurfangTraps.h"

using namespace IccSaurfang;

bool IccDbsRuneSwapTrigger::IsActive() { return IsDbsSwapTaunter(botAI); }

bool IccDbsRuneYieldTrigger::IsActive()
{
    Creature* boss = GetDbsBoss(botAI);
    return boss && IsDbsRuneYielding(botAI) &&
           (bot->GetVictim() == boss || AI_VALUE(Unit*, "current target") == boss);
}

bool IccDbsBeastTauntTrigger::IsActive()
{
    DbsBeastTaunt taunt;
    return GetDbsBeastTaunt(botAI, taunt);
}

bool IccDbsBeastControlTrigger::IsActive()
{
    char const* spell = nullptr;
    return GetDbsControlDuty(botAI, spell) != nullptr;
}

bool IccDbsTricksTrigger::IsActive() { return GetDbsTricksTank(botAI) != nullptr; }

bool IccDbsShadowfuryTrigger::IsActive() { return GetDbsShadowfuryDuty(botAI) != nullptr; }

bool IccDbsRaidCoverTrigger::IsActive() { return GetDbsCover(botAI) != RaidCover::None; }

bool IccDbsRighteousFuryTrigger::IsActive()
{
    return IsDbsBaitPaladin(bot) && !bot->HasAura(SPELL_DBS_RIGHTEOUS_FURY) &&
           botAI->CanCastSpell("righteous fury", bot);
}

bool IccDbsMarkHealTrigger::IsActive()
{
    bool beacon = false;
    return GetDbsMarkWork(botAI, beacon) != nullptr;
}

bool IccDbsProtectTrigger::IsActive() { return GetDbsProtectTarget(botAI) != nullptr; }

bool IccDbsTankDefensiveTrigger::IsActive() { return GetDbsTankDefensive(botAI, "dbs.defensive") != 0; }

bool IccDbsMarkDefensiveTrigger::IsActive()
{
    RaidPredictedHit hit;
    return GetDbsMarkHit(botAI, hit) && static_cast<bool>(GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit));
}

bool IccDbsStandTrigger::IsActive()
{
    Position spot;
    return GetDbsStandWalk(botAI, spot);
}

bool IccDbsKiteEscapeTrigger::IsActive()
{
    Position toward;
    return GetDbsKiteEscape(botAI, toward) != nullptr;
}

bool IccDbsTyphoonTrigger::IsActive() { return GetDbsTyphoonDuty(botAI) != nullptr; }

bool IccDbsFrostTrapTrigger::IsActive() { return IsDbsFrostTrapDue(botAI); }

bool IccDbsOpeningArmyTrigger::IsActive() { return IsDbsArmyDue(botAI); }

bool IccDbsDemonicCircleTrigger::IsActive() { return IsDbsCircleDue(botAI); }
