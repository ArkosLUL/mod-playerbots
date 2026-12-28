/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "HalionActions.h"
#include "HalionArmor.h"
#include "HalionAuras.h"
#include "HalionBuffs.h"
#include "HalionClump.h"
#include "HalionCovers.h"
#include "HalionCurse.h"
#include "HalionLust.h"
#include "HalionMana.h"
#include "HalionMultipliers.h"
#include "HalionState.h"
#include "HalionTanks.h"
#include "HalionTargets.h"
#include "HalionThreat.h"
#include "HalionTriggers.h"
#include "HalionWalks.h"
#include "RSEncounterGate.h"
#include "RaidBurstWindow.h"
#include "RaidDefensive.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace RsHalion;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineHalion(EncounterBuilder& e)
{
    e.LiveMultiplier<RaidTankHoldMultiplier>(Family::AnyAction);
    e.LiveMultiplier<RsHalionBurstMultiplier>(Family::AnyAction);

    e.Node<RsHalionBeamTrigger, RsHalionBeamAction>(ACTION_EMERGENCY + 7, EncounterRow::Mover);
    e.Node<RsHalionEscapeTrigger, RsHalionEscapeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<RsHalionLureTrigger, RsHalionLureAction>(ACTION_EMERGENCY + 5.5f, EncounterRow::Mover);
    e.Node<RsHalionCarryTrigger, RsHalionCarryAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<RsHalionCrossTrigger, RsHalionCrossAction>(ACTION_EMERGENCY + 4, EncounterRow::Mover);
    e.Node<RsHalionPortalTrigger, RsHalionPortalAction>(ACTION_EMERGENCY + 3, EncounterRow::Mover);
    e.Node<RsHalionHaltTrigger, RsHalionHaltAction>(ACTION_EMERGENCY + 2, EncounterRow::Mover);
    e.Node<RsHalionLustTrigger, RsHalionLustAction>(ACTION_RAID + 12);
    e.Node<RsHalionExternalTrigger, RsHalionExternalAction>(ACTION_RAID + 11);
    e.Node<RsHalionRaidCoverTrigger, RsHalionRaidCoverAction>(ACTION_RAID + 10.5f);
    e.Node<RsHalionTankDefensiveTrigger, RsHalionTankDefensiveAction>(ACTION_RAID + 10);
    e.Node<RsHalionGripTrigger, RsHalionGripAction>(ACTION_RAID + 9.5f);
    e.Node<RsHalionTauntTrigger, RsHalionTauntAction>(ACTION_RAID + 9);
    e.Node<RsHalionDispelTrigger, RsHalionDispelAction>(ACTION_RAID + 8);
    e.Node<RsHalionShiftTrigger, RsHalionShiftAction>(ACTION_RAID + 7.8f);
    e.Node<RsHalionFreedomTrigger, RsHalionFreedomAction>(ACTION_RAID + 7.5f);
    e.Node<RsHalionRedirectTrigger, RsHalionRedirectAction>(ACTION_RAID + 7);
    e.Node<RsHalionPullTrigger, RsHalionPullAction>(ACTION_RAID + 6.9f);
    e.Node<RsHalionSelfHealTrigger, RsHalionSelfHealAction>(ACTION_RAID + 6.8f);
    e.Node<RsHalionSpikeHealTrigger, RsHalionSpikeHealAction>(ACTION_RAID + 6.5f);
    e.Node<RsHalionPreHealTrigger, RsHalionPreHealAction>(ACTION_RAID + 6);
    e.Node<RsHalionAuraTrigger, RsHalionAuraAction>(ACTION_RAID + 5);
    e.Node<RsHalionTankBuffTrigger, RsHalionTankBuffAction>(ACTION_RAID + 4.75f);
    e.Node<RsHalionInnervateTrigger, RsHalionInnervateAction>(ACTION_RAID + 4.7f);
    e.Node<RsHalionGroupHealTrigger, RsHalionGroupHealAction>(ACTION_RAID + 4.6f);
    e.Node<RsHalionHealAheadTrigger, RsHalionHealAheadAction>(ACTION_RAID + 4.5f);
    e.Node<RsHalionHoldTrigger, RsHalionHoldAction>(ACTION_RAID + 4);
    e.Node<RsHalionTargetTrigger, RsHalionTargetAction>(ACTION_RAID + 3);
    e.Node<RsHalionStandTrigger, RsHalionStandAction>(ACTION_RAID + 2, EncounterRow::Mover);
    e.Node<RsHalionChainHealTrigger, RsHalionChainHealAction>(ACTION_RAID + 1.5f);
    e.Node<RsHalionRealmHealTrigger, RsHalionRealmHealAction>(ACTION_MEDIUM_HEAL + 7.5f);
    e.Node<RsHalionCurseTrigger, RsHalionCurseAction>(ACTION_HIGH + 9.6f);
    e.Node<RsHalionDecayTrigger, RsHalionDecayAction>(ACTION_HIGH + 9.5f);
    e.Node<RsHalionPileWarriorTrigger>("whirlwind", ACTION_HIGH + 6.5f);
    e.Node<RsHalionPileCatTrigger>("swipe (cat)", ACTION_HIGH + 5);
    e.Node<RsHalionExposeTrigger, RsHalionExposeAction>(ACTION_HIGH + 4.6f);
    e.Node<RsHalionPilePaladinTrigger>("divine storm", ACTION_HIGH + 4);
    e.Node<RsHalionPilePaladinTrigger>("consecration", ACTION_HIGH + 3);
    e.Node<RsHalionDemoralizeTrigger>("demoralizing shout", ACTION_HIGH + 3);
    e.Node<RsHalionPileRogueTrigger>("fan of knives", ACTION_NORMAL + 5);
    e.Node<RsHalionLightTrigger>("judgement of light", ACTION_DEFAULT + 0.5f);

    e.LiveMultiplier<RsHalionHoldMultiplier>(Family::Spell | Family::Melee | Family::Attack);
    e.LiveMultiplier<RsHalionCollectMultiplier>(Family::Spell);
    e.LiveMultiplier<RsHalionEmberMultiplier>(Family::Spell);
    e.LiveMultiplier<RsHalionShotMultiplier>(Family::Spell);
    e.LiveMultiplier<RsHalionHelpMultiplier>(Family::Spell);

    e.OwnTargeting("rs halion targeting", Role::Any, &IsHalionTargetOwned,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                       Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti);
    e.Block("rs halion swing", Role::Any, &IsHalionSwingApart, Family::Melee);
    e.OwnMovement("rs halion movement", Role::Any, &IsHalionMovementOwned, Family::Attack);
    e.Block("rs halion spell movers", Role::Any, &IsHalionMovementOwned,
            Family::Charge | Family::Blink | Family::Disengage);
    e.Block("rs halion spree hold", Role::Any, &IsHalionSpreeHeld, 0, {"killing spree"});
    e.Block("rs halion taunts", Role::Any, &IsHalionTargetOwned, Family::Taunt,
            {"misdirection on main tank", "tricks of the trade on main tank"});
    e.Block("rs halion pull saving", Role::Tank, &SavesHalionPull, 0, {"avenger's shield", "heroic throw"});
    e.Block("rs halion tricks hold", Role::Any, &IsHalionTricksOwned, 0, {"tricks of the trade"});
    e.Block("rs halion expose saving", Role::Melee, &SavesPointsForExpose, 0, {"rupture", "eviscerate", "envenom"});
    e.Block("rs halion expose before dice", Role::Melee, &SavesPointsOverSliceAndDice, 0, {"slice and dice"});
    e.Block("rs halion curse hold", Role::Ranged, &KeepsHalionWeak, 0,
            {"curse of agony", "curse of agony on attacker", "curse of doom"});
    e.Block("rs halion aura hold", Role::Any, &IsHalionAuraHolder, 0,
            {"devotion aura", "retribution aura", "concentration aura", "crusader aura", "frost resistance aura"});
    e.Block("rs halion light judge", Role::Any, &JudgesHalionLight, 0, {"judgement of wisdom"});
    e.Block("rs halion lust hold", Role::Any, &IsHalionLustHeld, 0, {"heroism", "bloodlust"});
    e.Block("rs halion cover hold", Role::Any, &IsHalionCoverHeld, 0, RaidCoverClassNodes());
    e.Block("rs halion tank buffs", Role::Heal, &IsHalionTankBuffOwned, 0,
            {"beacon of light on tank", "beacon of light on main tank", "sacred shield on tank",
             "sacred shield on main tank", "earth shield on main tank"});
    e.Block("rs halion innervate hold", Role::Heal, &IsHalionInnervateOwned, 0, {"innervate"});
    e.Block("rs halion tank form", Role::Tank, &IsHalionMovementOwned, 0, {"caster form"});
    e.Block("rs halion tank wrath hold", Role::Tank, &IsHalionMovementOwned, 0, {"avenging wrath"});
    e.Block("rs halion tank defensive hold", Role::Tank, &IsHalionTankDefensiveHeld, 0, HeldTankDefensiveNames());

    e.Tick(&TickHalion);
    e.OnFightEnd(&ResetHalion);
}
}

EncounterDefinition const& RsHalionDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_HALION, BossStateGate, "halion", &DefineHalion);
    return definition;
}
