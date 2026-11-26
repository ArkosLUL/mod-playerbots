#include "TwinValkyrTriggers.h"
#include "ToCData.h"
#include "ToCEncounterGate.h"
#include "TwinValkyrDoor.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrInterrupts.h"
#include "TwinValkyrOrbs.h"
#include "TwinValkyrTanks.h"
#include "TwinValkyrTargets.h"
#include "TwinValkyrVortex.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "RaidDirectTargeting.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

using namespace TrialOfTheCrusaderHelpers;
using namespace ToCTwinValkyr;

namespace
{
constexpr uint32 SPELL_AUTO_SHOT = 75;

bool WantsEssenceFor(PlayerbotAI* botAI, Player* bot, TwinEssenceReason reason)
{
    TwinEssenceWant const want = GetWantedEssence(botAI);
    return want.reason == reason && TwinEssenceGossipDue(bot, want);
}

bool InAutoShotRange(Player* bot, Unit* target)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_AUTO_SHOT);
    if (!info)
        return false;

    float range = bot->GetSpellMaxRangeForTarget(target, info);
    bot->ApplySpellMod(info->Id, SPELLMOD_RANGE, range);
    return bot->IsWithinCombatRange(target, range);
}
}

bool TwinValkyrPactInterruptDutyTrigger::IsActive()
{
    Unit* twin = GetTwinCastingPact(botAI);
    return twin && IsTwinPactInterrupter(botAI, twin);
}

bool TwinValkyrTouchedRequiresEssenceTrigger::IsActive()
{
    return WantsEssenceFor(botAI, bot, TwinEssenceReason::Touch);
}

bool TwinValkyrVortexRequiresEssenceTrigger::IsActive()
{
    return WantsEssenceFor(botAI, bot, TwinEssenceReason::Vortex);
}

bool TwinValkyrOrbIncomingTrigger::IsActive()
{
    return !TwinValkyrDodgeYields(botAI) && TwinOrbThreatens(botAI, TWIN_ORB_DODGE_CLEARANCE);
}

bool TwinValkyrVortexRaidCoverTrigger::IsActive()
{
    RaidPredictedHit hit;
    return GetRaidCover(botAI, TOC_DEFENSIVE_SCOPE, GetTwinVortexRaidHit(botAI, hit) ? &hit : nullptr) !=
           RaidCover::None;
}

bool TwinValkyrVortexDefensiveTrigger::IsActive()
{
    RaidPredictedHit hit;
    return static_cast<bool>(
        GetRaidPersonalDefensive(botAI, TOC_DEFENSIVE_SCOPE, GetTwinVortexHit(botAI, hit) ? &hit : nullptr));
}

bool TwinValkyrNextPortalDueTrigger::IsActive()
{
    Position spot;
    Creature* portal = nullptr;
    TwinEssenceReason reason = TwinEssenceReason::None;
    return TwinValkyrNextPortalDue(botAI, spot, portal, reason);
}

bool TwinValkyrNeedsBaseEssenceTrigger::IsActive()
{
    return WantsEssenceFor(botAI, bot, TwinEssenceReason::Base);
}

bool TwinValkyrEngagedByMainTankTrigger::IsActive()
{
    Unit* fjola = GetFjola(botAI);
    return IsTwinAttackable(fjola) && IsTwinTank(bot, fjola);
}

bool TwinValkyrDarkbaneNeedsAssistTankTrigger::IsActive()
{
    Unit* eydis = GetEydis(botAI);
    if (!IsTwinAttackable(eydis) || !IsTwinTank(bot, eydis))
        return false;

    Unit* fjola = GetFjola(botAI);
    return !fjola || !IsTwinTank(bot, fjola);
}

bool TwinValkyrRedirectThreatTrigger::IsActive()
{
    if (bot->getClass() != CLASS_HUNTER && bot->getClass() != CLASS_ROGUE)
        return false;

    if (!ToCEncounterIsLive(botAI, ToCEncounter::TwinValkyr))
        return false;

    Unit* twin = GetTwinDpsTarget(botAI);
    if (!twin)
        return false;

    Player* tank = GetTwinTank(bot, twin);
    if (!tank || tank == bot || !tank->IsAlive())
        return false;

    return bot->getClass() != CLASS_HUNTER || InAutoShotRange(bot, twin);
}

bool TwinValkyrDoorStandTrigger::IsActive() { return TwinValkyrDoorWalkDue(botAI); }

bool TwinValkyrDpsTargetTrigger::IsActive()
{
    if (!IsRaidDpsBot(bot) || !ToCEncounterIsLive(botAI, ToCEncounter::TwinValkyr))
        return false;

    Unit* twin = GetTwinDpsTarget(botAI);
    return twin && (AI_VALUE(Unit*, "current target") != twin || RaidPetOffPick(botAI, twin));
}
