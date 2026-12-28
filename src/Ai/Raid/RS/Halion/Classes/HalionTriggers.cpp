/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTriggers.h"

#include <string>
#include <vector>

#include "Creature.h"
#include "HalionAdds.h"
#include "HalionArmor.h"
#include "HalionAuras.h"
#include "HalionBuffs.h"
#include "HalionCarriers.h"
#include "HalionCovers.h"
#include "HalionCurse.h"
#include "HalionGrips.h"
#include "HalionHeals.h"
#include "HalionLust.h"
#include "HalionMana.h"
#include "HalionPredict.h"
#include "HalionSnare.h"
#include "HalionTanks.h"
#include "HalionTargets.h"
#include "HalionThreat.h"
#include "HalionWalks.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"

using namespace RsHalion;

bool RsHalionPortalTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Portal, spot);
}

bool RsHalionEscapeTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Escape, spot);
}

bool RsHalionLureTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Lure, spot);
}

bool RsHalionCarryTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Carry, spot);
}

bool RsHalionCrossTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Cross, spot);
}

bool RsHalionBeamTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Beam, spot);
}

bool RsHalionHaltTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Halt, spot) && bot->isMoving();
}

bool RsHalionStandTrigger::IsActive()
{
    Position spot;
    return GetHalionStep(botAI, HalionStep::Stand, spot);
}

bool RsHalionTargetTrigger::IsActive()
{
    Unit* target = GetHalionTarget(botAI);
    if (!target)
        return false;

    Unit* swing = GetHalionSwing(botAI, target);
    return AI_VALUE(Unit*, "current target") != target || (swing && bot->GetVictim() != swing) ||
           RaidPetOffPick(botAI, target);
}

bool RsHalionTauntTrigger::IsActive()
{
    return HalionAreaTauntDue(botAI) || GetHalionTauntTarget(botAI) || GetHalionDefended(botAI);
}

bool RsHalionGripTrigger::IsActive() { return GetHalionGripTarget(botAI) != nullptr; }

bool RsHalionRedirectTrigger::IsActive() { return GetHalionRedirectTank(botAI) != nullptr; }

bool RsHalionPullTrigger::IsActive()
{
    std::vector<char const*> spells;
    return GetHalionPull(botAI, spells) != nullptr;
}

bool RsHalionDispelTrigger::IsActive() { return GetHalionDispelTarget(botAI) != nullptr; }

bool RsHalionLustTrigger::IsActive() { return GetHalionLust(botAI) != nullptr; }

bool RsHalionTankDefensiveTrigger::IsActive() { return GetHalionTankDefensive(botAI, nullptr) != 0; }

bool RsHalionExternalTrigger::IsActive()
{
    std::string spell;
    return GetHalionExternalTarget(botAI, spell) != nullptr;
}

bool RsHalionPreHealTrigger::IsActive()
{
    std::string spell;
    return GetHalionPreHealTarget(botAI, spell) != nullptr;
}

bool RsHalionRaidCoverTrigger::IsActive() { return GetHalionRaidCover(botAI) != RaidCover::None; }

bool RsHalionFreedomTrigger::IsActive() { return GetHalionFreedomTarget(botAI) != nullptr; }

bool RsHalionShiftTrigger::IsActive() { return GetHalionShift(botAI) != 0; }

bool RsHalionAuraTrigger::IsActive() { return GetHalionAura(botAI) != nullptr; }

bool RsHalionHoldTrigger::IsActive()
{
    Creature* dragon = GetHalionHeldDragon(botAI);
    if (!dragon)
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (IsHalionAiming(botAI))
        return target || bot->GetVictim() || bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);

    return bot->GetVictim() == dragon || target == dragon;
}

bool RsHalionSpikeHealTrigger::IsActive()
{
    PredictiveHealing::SpikeAnswer answer;
    return GetHalionSpikeHeal(botAI, answer) != nullptr;
}

bool RsHalionSelfHealTrigger::IsActive()
{
    std::string spell;
    return GetHalionSelfHeal(botAI, spell);
}

bool RsHalionTankBuffTrigger::IsActive()
{
    std::string spell;
    return GetHalionTankBuff(botAI, spell) != nullptr;
}

bool RsHalionExposeTrigger::IsActive() { return GetHalionExposeTarget(botAI) != nullptr; }

bool RsHalionCurseTrigger::IsActive() { return GetHalionCurseTarget(botAI) != nullptr; }

bool RsHalionDemoralizeTrigger::IsActive()
{
    if (bot->getClass() != CLASS_WARRIOR || !PlayerbotAI::IsTank(bot) || !DebuffOnBossTrigger::IsActive())
        return false;

    Unit* dragon = GetTarget();
    return !botAI->HasAura("demoralizing roar", dragon) && !botAI->HasAura("curse of weakness", dragon) &&
           !botAI->HasAura("vindication", dragon);
}

bool RsHalionLightTrigger::IsActive() { return JudgesHalionLight(botAI); }

bool RsHalionPileTrigger::IsActive() { return bot->getClass() == _caster && !HalionPileAt(botAI).empty(); }

bool RsHalionDecayTrigger::IsActive()
{
    uint32 spellId = 0;
    Position spot;
    return GetHalionDecay(botAI, spellId, spot);
}

bool RsHalionHealAheadTrigger::IsActive()
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    return GetHalionHealAhead(botAI, plan, hold) != nullptr;
}

bool RsHalionGroupHealTrigger::IsActive()
{
    std::string spell;
    return GetHalionGroupHeal(botAI, spell) != nullptr;
}

bool RsHalionChainHealTrigger::IsActive()
{
    std::string spell;
    return GetHalionChainHeal(botAI, spell) != nullptr;
}

bool RsHalionInnervateTrigger::IsActive() { return GetHalionInnervateTarget(botAI) != nullptr; }

bool RsHalionRealmHealTrigger::IsActive() { return GetHalionRealmHealTarget(botAI) != nullptr; }
