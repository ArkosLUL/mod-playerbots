#include "ToCDefinitions.h"

#include "AiObjectContext.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidRows.h"
#include "Strategy.h"
#include "AnubarakActions.h"
#include "AnubarakBurrowers.h"
#include "AnubarakDodge.h"
#include "AnubarakHands.h"
#include "AnubarakHealing.h"
#include "AnubarakKite.h"
#include "AnubarakMultipliers.h"
#include "AnubarakPhases.h"
#include "AnubarakPredict.h"
#include "AnubarakSideTanks.h"
#include "AnubarakSpheres.h"
#include "AnubarakStands.h"
#include "AnubarakTanks.h"
#include "AnubarakTargets.h"
#include "AnubarakThreat.h"
#include "AnubarakTriggers.h"
#include "AnubarakWalks.h"
#include "ToCEncounterGate.h"

using namespace TrialOfTheCrusaderHelpers;
using namespace ToCAnubarak;
using namespace RaidRows;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool DpsTargetOwned(PlayerbotAI* botAI) { return GetAnubarakDpsTarget(botAI->GetBot()) != nullptr; }

bool WaveDecayDue(Player* bot) { return bot->getClass() == CLASS_DEATH_KNIGHT && AnubarakWaveAreaDue(bot); }
bool WaveAreaDue(Player* bot) { return bot->getClass() != CLASS_DEATH_KNIGHT && AnubarakWaveAreaDue(bot); }

bool CastSideTankDefensive(Player* bot)
{
    return CastAnubarakTankDefensive(bot, PhaseOf(bot) != AnubarakPhase::Swarm);
}
bool CastSwarmTankDefensive(Player* bot) { return CastAnubarakTankDefensive(bot, false); }

void DefineAnubarak(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);

    rows.Node("anubarak kiter needs immunity", When(&AnubarakKiterNeedsImmunity), "anubarak kiter immunity",
              Do(&CastAnubarakKiterImmunity), ACTION_EMERGENCY + 9);
    rows.Node("anubarak kiter needs freedom", When(&GetAnubarakKiterToFree), "anubarak free kiter",
              Cast("hand of freedom", &GetAnubarakKiterToFree), ACTION_EMERGENCY + 8.5f);
    rows.Node("anubarak pursued by spike", When(&AnubarakPursuedBySpike), "anubarak kite spike to permafrost",
              Walk(&KiteAnubarakSpike), ACTION_EMERGENCY + 8);
    rows.Node("anubarak kiter needs protection", When(&GetAnubarakKiterToProtect), "anubarak protect kiter",
              Cast("hand of protection", &GetAnubarakKiterToProtect), ACTION_EMERGENCY + 7);
    rows.Node("anubarak spike nearby", When(&AnubarakSpikeNearby), "anubarak avoid spike", Walk(&AvoidAnubarakSpike),
              ACTION_EMERGENCY + 6);
    rows.Node("anubarak on permafrost", When(&AnubarakPermafrostStepDue), "anubarak leave permafrost",
              Walk(&LeaveAnubarakPermafrost), ACTION_EMERGENCY + 5);
    rows.Node("anubarak tank needs rescue", When(&AnubarakTankRescueDue), "anubarak tank rescue",
              Do(&CastAnubarakTankRescue), ACTION_EMERGENCY + 4);
    rows.Node("anubarak burrower casting submerge", When(&AnubarakSubmergeStunDue), "anubarak stun burrower submerge",
              Do(&StunAnubarakSubmerge), ACTION_EMERGENCY + 3.1f);
    rows.Node("anubarak burrower casting shadow strike", When(&AnubarakShadowStrikeDue),
              "anubarak interrupt shadow strike", Walk(&InterruptAnubarakShadowStrike), ACTION_EMERGENCY + 3);
    rows.Node("anubarak penetrating cold self save", When(&AnubarakColdSelfSaveDue),
              "anubarak penetrating cold self save", Do(&SaveAnubarakColdCarrier), ACTION_EMERGENCY + 2);
    rows.Node("anubarak lust due", When(&AnubarakLustDue), "anubarak lust", Do(&CastAnubarakLust),
              ACTION_EMERGENCY + 1);

    rows.Node("anubarak chamber trigger due", When(&AnubarakChamberTriggerDue), "anubarak send chamber trigger",
              Do(&SendAnubarakChamberTrigger), ACTION_RAID + 8);
    rows.Node("anubarak kite cat drop", When(&AnubarakKiteCatDropDue), "anubarak kite cat drop",
              Do(&DropAnubarakKiteCat), ACTION_RAID + 7.5f);
    rows.Node("anubarak side tank dead", When(&GetAnubarakBattleResTarget), "anubarak battle res side tank",
              ResSideTank(), ACTION_RAID + 7);
    rows.Node("anubarak main tank bear form", When(&AnubarakMainTankBearDue), "anubarak main tank bear form",
              Do(&CastAnubarakBearForm), ACTION_RAID + 6.8f);
    rows.Node("anubarak side tank needs defensive", When(&AnubarakSideTankDefensiveDue),
              "anubarak side tank defensive", Do(&CastSideTankDefensive), ACTION_RAID + 6.5f);
    rows.Node("anubarak leeching swarm on tank", When(&AnubarakSwarmTankDefensiveDue), "anubarak tank defensive",
              Do(&CastSwarmTankDefensive), ACTION_RAID + 6);
    rows.Node("anubarak grip frost sphere", When(&AnubarakGripOwed), "anubarak grip frost sphere",
              Hold(&DoAnubarakGripDuty), ACTION_RAID + 5.5f);
    rows.Node("anubarak ranged should seed permafrost", When(&GetAnubarakSphereToShoot),
              "anubarak destroy frost sphere", Hold(&ShootAnubarakSphere), ACTION_RAID + 5);
    rows.Node("anubarak hop escort", When(&AnubarakHopEscortDue), "anubarak hop escort", Walk(&WalkAnubarakEscort),
              ACTION_RAID + 4.5f);
    rows.Node("anubarak burrower lead", When(&AnubarakBurrowerLeadDue), "anubarak burrower lead",
              Walk(&LeadAnubarakBurrower), ACTION_RAID + 4.4f);
    rows.Node("anubarak scarab kite", When(&AnubarakScarabKiteDue), "anubarak kite scarab", Walk(&KiteAnubarakScarab),
              ACTION_RAID + 4.3f);
    rows.Node("anubarak cleave buff near burrower", When(&GetAnubarakCleaveBuffToDrop), "anubarak drop cleave buff",
              Do(&DropAnubarakCleaveBuff), ACTION_RAID + 4.2f);
    rows.Node("anubarak dps target", WhenOffPick(&GetAnubarakDpsTarget), "anubarak dps target",
              AttackPick(&GetAnubarakDpsTarget), ACTION_RAID + 4);
    rows.Node("anubarak melee burrower stand", When(&AnubarakMeleeNeedsBurrowerStand), "anubarak melee burrower stand",
              Walk(&WalkToAnubarakMeleeStand), ACTION_RAID + 3.8f);
    rows.Node("anubarak burrower needs assist tank", When(&AnubarakBurrowerPickupDue),
              "anubarak assist tank hold burrower", Hold(&HoldAnubarakBurrowers), ACTION_RAID + 3);
    rows.Node("anubarak scarab on raid", When(&AnubarakScarabPickupDue), "anubarak tank pick up scarab",
              Tank(&PickUpAnubarakScarab), ACTION_RAID + 2);
    rows.Node("anubarak side tank area threat", When(&AnubarakSideTankAoeDue), "anubarak side tank area threat",
              Do(&CastAnubarakSideTankAoe), ACTION_RAID + 2.5f);
    rows.Node("anubarak side tank ready", When(&AnubarakSideTankReadyDue), "anubarak side tank ready",
              Hold(&ReadyAnubarakSideTank), ACTION_RAID + 1.5f);
    rows.Node("anubarak raid gathers", When(&AnubarakGatherDue), "anubarak gather", Walk(&GatherForAnubarak),
              ACTION_RAID + 0.5f);
    rows.Node("anubarak healer stand", When(&AnubarakHealerStandDue), "anubarak healer stand",
              Walk(&WalkToAnubarakHealerStand), ACTION_RAID + 0.45f);
    rows.Node("anubarak ranged stand", When(&AnubarakRangedStandDue), "anubarak ranged stand",
              Walk(&WalkToAnubarakRangedStand), ACTION_RAID + 0.45f);
    rows.Node("anubarak demonic circle due", When(&AnubarakDemonicCircleDue), "anubarak demonic circle",
              Walk(&PlaceAnubarakCircle), ACTION_RAID + 0.4f);

    e.Node<AnubarakHealingStreamDueTrigger>("healing stream totem", ACTION_RAID - 0.5f);
    rows.Node("anubarak mana top up", When(&AnubarakManaTopUpDue), "anubarak top up mana", Do(&CastAnubarakManaTopUp),
              ACTION_RAID - 1);
    rows.Node("anubarak wave decay", When(&WaveDecayDue), "anubarak wave area", Do(&CastAnubarakWaveArea),
              ACTION_HIGH + 9.5f);
    rows.Node("anubarak wave area", When(&WaveAreaDue), "anubarak wave area", Do(&CastAnubarakWaveArea),
              ACTION_HIGH + 4.5f);
    rows.Node("anubarak light judge due", When(&AnubarakLightJudgeDue), "anubarak judge light",
              Do(&JudgeAnubarakLight), ACTION_HIGH + 5);
    rows.Node("anubarak engaged by main tank", When(&AnubarakMainTankHoldsBoss), "anubarak main tank hold boss",
              Hold(&HoldAnubarak), ACTION_RAID + 1);
    rows.Node("anubarak redirect threat", When(&AnubarakRedirectDue), "anubarak redirect threat",
              Redirect(&AnubarakRedirectTank, &AnubarakRedirectDump), ACTION_RAID + 1.2f);
    rows.Node("anubarak penetrating cold on raid", When(&AnubarakColdHealDue), "anubarak heal penetrating cold",
              Do(&HealAnubarakPenetratingCold), ACTION_MEDIUM_HEAL + 5);
    rows.Node("anubarak aura mastery due", When(&AnubarakAuraMasteryDue), "anubarak aura mastery",
              Do(&CastAnubarakAuraMastery), ACTION_CRITICAL_HEAL + 13);
    rows.Node("anubarak spike heal due", When(&AnubarakSpikeHealDue), "anubarak spike heal",
              Do(&CastAnubarakSpikeHeal), ACTION_CRITICAL_HEAL + 12.8f);
    rows.Node("anubarak heal ahead due", When(&AnubarakHealAheadDue), "anubarak heal ahead",
              Do(&CastAnubarakHealAhead), ACTION_CRITICAL_HEAL + 12.6f);
    rows.Node("anubarak swarm heal urgent", When(&AnubarakSwarmHealUrgent), "anubarak swarm heal",
              Do(&HealAnubarakSwarm), ACTION_CRITICAL_HEAL + 12);
    rows.Node("anubarak swarm heal", When(&AnubarakSwarmHealDue), "anubarak swarm heal", Do(&HealAnubarakSwarm),
              ACTION_MEDIUM_HEAL + 0.75f);

    e.Node<AnubarakDivinePleaTrigger>("divine plea", ACTION_MEDIUM_HEAL + 6);
    e.Node<AnubarakShadowfiendDueTrigger>("shadowfiend", ACTION_MEDIUM_HEAL + 6);
    e.Node<AnubarakManaTideDueTrigger>("mana tide totem", ACTION_MEDIUM_HEAL + 6);
    rows.Node("anubarak innervate healer", When(&GetAnubarakInnervateTarget), "anubarak innervate healer",
              InnervateHealer(), ACTION_MEDIUM_HEAL + 8.5f);
    rows.Node("anubarak demoralize due", When(&GetAnubarakDemoralizeTarget), "anubarak demoralize",
              Cast("demoralizing shout", &GetAnubarakDemoralizeTarget), ACTION_HIGH + 5.5f);

    e.LiveMultiplier<RaidVeto>(Family::AnyMovement, "anubarak control tank movement multiplier", &VetoTankMovement);
    e.LiveMultiplier<RaidVeto>(Family::AnyMovement | Family::Spell, "anubarak protect spike kite multiplier",
                               &VetoMarkedWalk);

    e.OwnTargeting("anubarak dps target guard", Role::Any, DpsTargetOwned, Family::DpsAssist);
    e.OwnTargeting("anubarak pickup tank target guard", Role::Any, Rule<&AnubarakMainTankHoldsBoss>,
                   Family::DpsAssist | Family::TankAssist);
    e.OwnTargeting("anubarak side tank target guard", Role::Any, Rule<&AnubarakSideTankHolds>,
                   Family::DpsAssist | Family::TankAssist);
    e.OwnTargeting("anubarak sphere shooter target guard", Role::Any, Rule<&AnubarakSphereShooterHolds>,
                   Family::DpsAssist);
    e.OwnTargeting("anubarak main tank scarab guard", Role::Any, Rule<&AnubarakMainTankLeavesScarabs>,
                   Family::TankAssist);

    e.Block("anubarak spike dodge hold", Role::Any, Rule<&IsAnubarakDodgeHeld>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow | Family::Flee |
                Family::RunAway | Family::MoveRandom | Family::Charge | Family::Blink | Family::Disengage,
            {"reach melee", "reach spell"});
    e.Block("anubarak boss drag hold", Role::Any, Rule<&IsAnubarakDragInFlight>,
            Family::SetBehind | Family::TankFace | Family::CombatFormationMove | Family::Follow | Family::Charge,
            {"reach melee"});
    e.Block("anubarak grip spot hold", Role::Any, Rule<&AnubarakGripHolds>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow | Family::Charge,
            {"reach melee"});
    e.Block("anubarak pickup tank stand guard", Role::Any, Rule<&AnubarakPickupTankStands>, Family::TankFace);
    e.Block("anubarak melee burrower stand hold", Role::Any, Rule<&AnubarakMeleeBurrowerStandApplies>,
            Family::SetBehind | Family::RearFlank, {"reach melee"});
    e.Block("anubarak step behind ice hold", Role::NonTank, Rule<&AnubarakStepBehindOnIce>, Family::SetBehind);
    e.Block("anubarak gather hold", Role::Any, Rule<&AnubarakGathers>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow | Family::Charge |
                Family::Flee,
            {"reach melee", "reach spell", "reach party member to heal", "anubarak melee burrower stand"});
    e.Block("anubarak healer stand hold", Role::Heal, Rule<&AnubarakHealerStandApplies>,
            Family::CombatFormationMove | Family::Follow | Family::Flee);
    e.Block("anubarak ranged stand hold", Role::Ranged, Rule<&AnubarakRangedStandApplies>,
            Family::CombatFormationMove | Family::Follow | Family::Flee);
    e.Block("anubarak side tank follow hold", Role::Any, Rule<&AnubarakSideTankHolds>, Family::Follow);
    e.Block("anubarak side tank swarm leash", Role::Any, Rule<&AnubarakSideTankSwarmLeash>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Charge,
            {"reach melee", "reach spell"});
    e.Block("anubarak hop escort hold", Role::Any, Rule<&IsAnubarakEscort>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow | Family::Charge,
            {"reach melee", "reach spell", "reach party member to heal", "anubarak melee burrower stand"});
    e.Block("anubarak hand reserve", Role::Any, Rule<&AnubarakHandReserved>, Family::Spell,
            {"anubarak heal penetrating cold", "anubarak interrupt shadow strike", "anubarak stun burrower submerge"});
    e.Block("anubarak main tank scarab taunt guard", Role::Any, Rule<&AnubarakMainTankLeavesScarabs>, Family::Taunt);
    e.Block("anubarak redirect guard", Role::Any, Rule<&AnubarakEngaged>, 0,
            {"misdirection on main tank", "tricks of the trade", "tricks of the trade on main tank"});
    e.Block("anubarak taunt guard", Role::Any, Rule<&AnubarakTauntWouldSteal>, Family::Taunt);
    e.Block("anubarak tank snare taunt guard", Role::Any, Rule<&AnubarakTankHasJob>, 0,
            {"taunt on snare target", "heroic throw on snare target"});
    std::vector<std::string> const longDefensives = {"last stand", "shield wall", "divine protection",
                                                     "frenzied regeneration", "survival instincts",
                                                     "icebound fortitude"};
    e.Block("anubarak main tank defensive keep", Role::Any, Rule<&AnubarakMainTankKeepsLongDefensives>, 0,
            longDefensives);
    e.Block("anubarak side tank defensive keep", Role::Any, Rule<&AnubarakSideTankKeepsLongDefensives>, 0,
            longDefensives);
    e.Block("anubarak swarm tank defensive chain", Role::Any, Rule<&AnubarakSwarmTankDefensiveRunning>, 0,
            longDefensives);
    e.Block("anubarak sphere shooter drop guard", Role::Any, Rule<&AnubarakShooterOnDutySphere>, Family::DropTarget);
    e.Block("anubarak grip reserve", Role::Any, Rule<&AnubarakGripOwed>, 0, {"death grip"});
    e.Block("anubarak side tank grip reserve", Role::Any, Rule<&AnubarakSideTankHolds>, 0, {"death grip"});
    e.Block("anubarak side tank righteous defense reserve", Role::Any, Rule<&AnubarakSideTankHolds>, 0,
            {"righteous defense"});
    e.Block("anubarak side tank shockwave reserve", Role::Any, Rule<&AnubarakSideTankKeepsShockwave>, 0,
            {"shockwave", "shockwave on snare target"});
    e.Block("anubarak no ghouls", Role::Any, Rule<&AnubarakEngaged>, 0, {"army of the dead"});
    e.Block("anubarak tank sacrifice hold", Role::Tank, Rule<&AnubarakEngaged>, 0, {"hand of sacrifice on party"});
    e.Block("anubarak swarm sacrifice hold", Role::Any, Rule<&AnubarakLeechingSwarmActive>, 0,
            {"hand of sacrifice on party"});
    e.Block("anubarak hand of protection reserve", Role::Any, Rule<&AnubarakEngaged>, 0,
            {"hand of protection on party"});
    e.Block("anubarak swarm save hold", Role::Any, AnubarakSwarmHealing, 0,
            {"lay on hands", "lay on hands on party", "pain suppression", "pain suppression on party",
             "guardian spirit on party"});
    e.Block("anubarak swarm self save hold", Role::Any, Rule<&AnubarakSwarmSavesHeld>, 0,
            {"cloak of shadows", "evasion", "feint", "ice block", "divine shield", "divine protection",
             "dispersion", "barkskin", "shamanistic rage", "icebound fortitude", "anti magic shell",
             "deterrence", "enraged regeneration", "mana shield", "power word: shield", "healthstone",
             "healing potion", "lifeblood", "gift of the naaru", "death pact"});
    e.Block("anubarak swarm deterrence hold", Role::Any, Rule<&AnubarakSwarmDeterrenceHeld>, 0, {"deterrence"});
    e.Block("anubarak swarm water shield hold", Role::Any, Rule<&AnubarakSwarmWaterShieldHeld>, 0, {"water shield"});
    e.Block("anubarak swarm freedom hold", Role::Any, Rule<&AnubarakSwarmFreedomHeld>, 0, {"hand of freedom on party"});
    e.Block("anubarak swarm light hold", Role::Any, Rule<&AnubarakSwarmLightHeld>, 0, {"judgement of light"});
    e.Block("anubarak swarm judgement hold", Role::Any, Rule<&AnubarakSwarmJudgementHeld>, 0,
            {"judgement", "judgement of wisdom", "judgement of justice"});
    e.Block("anubarak swarm mana spring hold", Role::Any, Rule<&AnubarakLeechingSwarmActive>, 0, {"mana spring totem"});
    e.Block("anubarak kite immunity reserve", Role::Any, Rule<&AnubarakKiteImmunitiesKept>, 0,
            {"divine shield", "ice block", "vanish", "feign death"});
    e.Block("anubarak kite sprint reserve", Role::Any, Rule<&AnubarakKiteSprintKept>, 0, {"sprint", "dash"});
    e.Block("anubarak kite cat hold", Role::Any, Rule<&AnubarakKiteCatHeld>, 0,
            {"caster form", "bear form", "dire bear form", "tree of life", "moonkin form", "rebirth"});
    e.Block("anubarak main tank bear hold", Role::Any, Rule<&AnubarakMainTankKeepsBear>, 0, {"caster form"});
    e.Block("anubarak main tank shout guard", Role::Any, Rule<&AnubarakMainTankEngaged>, 0,
            {"challenging roar", "challenging shout"});
    e.Block("anubarak swarm group heal guard", Role::Any, AnubarakSwarmHealing, 0,
            {"chain heal on party", "prayer of healing on party", "circle of healing on party",
             "wild growth on party", "wild growth blanket", "divine hymn", "tranquility"});
    e.Block("anubarak aura mastery reserve", Role::Any, Rule<&AnubarakAuraMasteryReserved>, 0, {"aura mastery"});
    e.Block("anubarak self innervate guard", Role::Any, Rule<&AnubarakSelfInnervateHeld>, 0, {"innervate"});

    e.Multiplier<RaidVeto>(Family::Spell | Family::Melee, "anubarak threat cap", &VetoThreatOnAnubarak);
    e.Multiplier<RaidVeto>(Family::Spell | Family::Melee, "anubarak burrower threat cap", &VetoThreatOnBurrowers);
    e.Multiplier<RaidVeto>(Family::Spell | Family::Attack, "anubarak sphere guard", &VetoOnSpheres);
    e.Multiplier<RaidVeto>(Family::Spell | Family::Attack, "anubarak burrower guard", &VetoOnBurrowers);
    e.Multiplier<RaidVeto>(Family::Spell, "anubarak side tank area guard", &VetoSideTankArea);
    e.Multiplier<RaidVeto>(Family::Spell | Family::ReachHeal, "anubarak swarm heal", &VetoSwarmHeal);
    e.Multiplier<RaidVeto>(Family::Spell, "anubarak mana hold", &VetoHeldMana);

    e.Tick(&TickAnubarak);
}
}

EncounterDefinition const& ToCAnubarakDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::Anubarak), ToCGate,
                                                "anub-arak", &DefineAnubarak);
    return definition;
}
