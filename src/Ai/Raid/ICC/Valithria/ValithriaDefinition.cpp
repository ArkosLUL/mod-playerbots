/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "ValithriaActions.h"
#include "ICCEncounterGate.h"
#include "ValithriaCommon.h"
#include "ValithriaControl.h"
#include "ValithriaDream.h"
#include "ValithriaHealers.h"
#include "ValithriaKite.h"
#include "ValithriaMultipliers.h"
#include "ICCSeams.h"
#include "ValithriaState.h"
#include "ValithriaTanks.h"
#include "ValithriaTargets.h"
#include "ValithriaTriggers.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccValithria;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool VdLandingPending(PlayerbotAI* botAI) { return LandingPending(botAI->GetBot()); }

void DefineValithria(EncounterBuilder& e)
{
    e.Node<IccValithriaBurstKickTrigger, IccValithriaBurstKickAction>(ACTION_EMERGENCY + 6.5f);
    e.Node<IccValithriaDodgeTrigger, IccValithriaDodgeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccValithriaFreedomTrigger, IccValithriaFreedomAction>(ACTION_EMERGENCY + 5.5f);
    e.Node<IccValithriaKiteSlowTrigger, IccValithriaKiteSlowAction>(ACTION_EMERGENCY + 5.2f);
    e.Node<IccValithriaKiteTrigger, IccValithriaKiteAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<IccValithriaInterruptTrigger, IccValithriaInterruptAction>(ACTION_RAID + 15);
    e.Node<IccValithriaDistractTrigger, IccValithriaDistractAction>(ACTION_RAID + 14);
    e.Node<IccValithriaTankDefensiveTrigger, IccValithriaCastTankDefensiveAction>(ACTION_RAID + 13);
    e.Node<IccValithriaLustTrigger, IccValithriaLustAction>(ACTION_RAID + 12);
    e.Node<IccValithriaGuardianSpiritTrigger, IccValithriaGuardianSpiritAction>(ACTION_RAID + 11);
    e.Node<IccValithriaAmplifyTrigger, IccValithriaAmplifyAction>(ACTION_RAID + 10.5f);
    e.Node<IccValithriaBeaconTrigger, IccValithriaBeaconAction>(ACTION_RAID + 10);
    e.Node<IccValithriaDreamAuraTrigger, IccValithriaDreamAuraAction>(ACTION_RAID + 9.5f);
    e.Node<IccValithriaDreamMasteryTrigger, IccValithriaDreamMasteryAction>(ACTION_RAID + 9.4f);
    e.Node<IccValithriaPetTrigger, IccValithriaPetAction>(ACTION_RAID + 9.3f);
    e.Node<IccValithriaDreamHealTrigger, IccValithriaDreamHealAction>(ACTION_RAID + 9.2f);
    e.BetweenPulls(&VdLandingPending,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccValithriaDreamTrigger, IccValithriaDreamAction>(ACTION_RAID + 9, EncounterRow::Mover);
                   });
    e.Node<IccValithriaPortalTrigger, IccValithriaPortalAction>(ACTION_RAID + 8, EncounterRow::Mover);
    e.Node<IccValithriaTauntTrigger, IccValithriaTauntAction>(ACTION_RAID + 7);
    e.Node<IccValithriaTankStandTrigger, IccValithriaTankStandAction>(ACTION_RAID + 6.5f, EncounterRow::Mover);
    e.Node<IccValithriaRaidStandTrigger, IccValithriaRaidStandAction>(ACTION_RAID + 6.4f, EncounterRow::Mover);
    e.Node<IccValithriaNovaTrigger, IccValithriaNovaAction>(ACTION_RAID + 6.3f, EncounterRow::Mover);
    e.Node<IccValithriaTrapTrigger, IccValithriaTrapAction>(ACTION_RAID + 6.2f, EncounterRow::Mover);
    e.Node<IccValithriaSnareTrigger, IccValithriaSnareAction>(ACTION_RAID + 6);
    e.Node<IccValithriaVoidTrigger, IccValithriaVoidAction>(ACTION_RAID + 5, EncounterRow::Mover);
    e.Node<IccValithriaRangedStandTrigger, IccValithriaRangedStandAction>(ACTION_RAID + 4.5f, EncounterRow::Mover);
    e.Node<IccValithriaTargetTrigger, IccValithriaTargetAction>(ACTION_RAID + 4);
    e.Node<IccValithriaInnervateTrigger, IccValithriaInnervateAction>(ACTION_RAID + 3.5f);
    e.Node<IccValithriaHealTrigger, IccValithriaHealAction>(ACTION_RAID + 3, EncounterRow::Mover);

    e.LiveMultiplier<IccValithriaSplashMultiplier>(Family::Spell);
    e.LiveMultiplier<IccValithriaDreamTotemMultiplier>(Family::Spell);
    e.LiveMultiplier<IccValithriaWormDotMultiplier>(Family::Spell);

    e.OwnTargeting("icc valithria targeting", Role::Any, &IccResolverPicks<&GetVdTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Exclusive("icc valithria dream hold", Role::Any, &IsVdDreaming, 0, {IccValithriaDreamAction::Name});
    e.Exclusive("icc valithria kite hold", Role::Any, &IsVdKiteHeld, 0,
                {IccValithriaKiteAction::Name, IccValithriaDodgeAction::Name});
    e.Exclusive("icc valithria nova hold", Role::Ranged, &IsVdNovaHeld, 0,
                {IccValithriaNovaAction::Name, IccValithriaKiteAction::Name, IccValithriaDodgeAction::Name,
                 IccValithriaVoidAction::Name});
    e.Exclusive("icc valithria trap hold", Role::Ranged, &IsVdTrapHeld, 0,
                {IccValithriaTrapAction::Name, IccValithriaKiteAction::Name, IccValithriaDodgeAction::Name,
                 IccValithriaVoidAction::Name});
    e.OwnMovement("icc valithria portal hold", Role::Heal, &IsVdHoldingPortal, Family::Attack,
                  {IccValithriaPortalAction::Name, IccValithriaKiteAction::Name, IccValithriaDodgeAction::Name,
                   IccValithriaVoidAction::Name, IccValithriaHealAction::Name});
    e.Block("icc valithria spell movers", Role::Any, &IsVdMovementOwned,
            Family::Charge | Family::Blink | Family::Disengage);
    e.Block("icc valithria avoid aoe", Role::Any, &IsVdLive, Family::AvoidAoe);
    e.Block("icc valithria taunts", Role::Tank, &IsVdLive, Family::Taunt);
    e.Block("icc valithria tank face", Role::Tank, &IsVdLive, Family::TankFace);
    e.Block("icc valithria tank reach hold", Role::Tank, &IsVdTankAnchored, Family::Reach | Family::Charge);
    e.Block("icc valithria healer reach hold", Role::Heal, &IsVdLive, 0, {"reach spell", "reach melee"});
    e.Block("icc valithria follow", Role::Any, &IsVdLive, Family::Follow);
    e.Block("icc valithria tank defensive hold", Role::Tank, &IsVdTankDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("icc valithria beacon hold", Role::Heal, &IsVdBeaconOnHer, 0,
            {"beacon of light on main tank", "beacon of light on tank"});
    e.Block("icc valithria innervate hold", Role::Any, &IsVdLive, 0, {"innervate", "innervate on healer"});
    e.Block("icc valithria frost nova hold", Role::Ranged, &IsVdFrostNovaSaved, 0, {"frost nova"});
    e.Block("icc valithria freezing trap hold", Role::Ranged, &IsVdLive, 0, {"freezing trap"});
    e.Block("icc valithria nova evocation hold", Role::Ranged, &IsVdNovaDue, 0, {"evocation"});
    e.Block("icc valithria aura mastery hold", Role::Heal, &IsVdDreamMasteryHeld, 0, {"aura mastery"});
    e.Block("icc valithria raid healer reach hold", Role::Heal, &IsVdRaidHealer, Family::ReachHeal);
    e.Block("icc valithria dream aura hold", Role::Any, &IsVdDreamAuraHeld, 0,
            {"devotion aura", "retribution aura", "concentration aura", "sanctity aura", "fire resistance aura",
             "frost resistance aura", "shadow resistance aura", IccRaiseResistAuraAction::Name});

    e.BetweenPulls(&IsVdRtiUnchecked, [](EncounterBuilder& s) { s.Tick(&TickVdEncounter); });
    e.OnFightEnd(&ResetVdEncounter);
}
}

EncounterDefinition const& IccValithriaDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_VALITHRIA_DREAMWALKER, VdGate, "valithria-dreamwalker",
                                                &DefineValithria);
    return definition;
}
