/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OSDefinitions.h"

#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "SartharionActions.h"
#include "SartharionCommon.h"
#include "SartharionDodges.h"
#include "SartharionMultipliers.h"
#include "SartharionRealm.h"
#include "SartharionState.h"
#include "SartharionTanks.h"
#include "SartharionTriggers.h"
#include "Strategy.h"

using namespace OsSartharion;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
constexpr RaidEncounterRules::FamilyMask FORMATION_MOVERS =
    Family::CombatFormationMove | Family::TankFace | Family::SetBehind | Family::Follow;
constexpr RaidEncounterRules::FamilyMask GENERIC_MOVERS =
    FORMATION_MOVERS | Family::Reach | Family::ReachHeal | Family::Charge | Family::RearFlank;
constexpr RaidEncounterRules::FamilyMask WANDER_MOVERS = Family::MoveRandom | Family::RunAway | Family::Flee;

bool EncounterActive(PlayerbotAI* botAI) { return SartharionSnapshotFor(botAI).encounterActive; }
bool DodgeLive(PlayerbotAI* botAI) { return SartharionSnapshotFor(botAI).dodgeLive; }
bool OffTankInFight(PlayerbotAI* botAI) { return EncounterActive(botAI) && IsOffTank(botAI->GetBot()); }
bool InRealmWaitingOutWave(PlayerbotAI* botAI) { return TwilightRealmWaveWait(botAI->GetBot()); }

bool MainTankOnBoss(PlayerbotAI* botAI)
{
    SartharionSnapshot const& state = SartharionSnapshotFor(botAI);
    return state.encounterActive && state.boss &&
           (botAI->GetBot()->IsWithinMeleeRange(state.boss) || !MainTankDragDone(botAI->GetBot()));
}

bool OffPlatformLive(PlayerbotAI* botAI) { return LiveMechanic(botAI) == SartharionMechanic::OffPlatform; }
bool TsunamiLive(PlayerbotAI* botAI) { return LiveMechanic(botAI) == SartharionMechanic::Tsunami; }
bool FissureLive(PlayerbotAI* botAI) { return LiveMechanic(botAI) == SartharionMechanic::Fissure; }

void DefineSartharion(EncounterBuilder& e)
{
    e.Node<SartharionOffPlatformTrigger, SartharionReturnToPlatformAction>(ACTION_EMERGENCY + 2);
    e.Node<SartharionTwilightFissureTrigger, SartharionAvoidTwilightFissureAction>(ACTION_EMERGENCY + 1);
    e.Node<SartharionTsunamiCorridorTrigger, SartharionTsunamiCorridorAction>(ACTION_EMERGENCY);

    e.Node<SartharionMainTankCooldownTrigger, SartharionMainTankCooldownAction>(ACTION_RAID + 7);
    e.Node<SartharionTankShapeshiftTrigger, SartharionTankShapeshiftAction>(ACTION_RAID + 6);
    e.Node<SartharionDrakeLandingTrigger, SartharionDrakeLandingPositionAction>(ACTION_RAID + 5);
    e.Node<SartharionOffTankHoldTrigger, SartharionOffTankHoldAction>(ACTION_RAID + 4);
    e.Node<SartharionTranquilizeTrigger, SartharionTranquilizeEnrageAction>(ACTION_RAID + 3);
    e.Node<SartharionRedirectThreatTrigger, SartharionRedirectThreatAction>(ACTION_RAID + 2);
    e.Node<SartharionMainTankHoldTrigger, SartharionMainTankHoldAction>(ACTION_RAID + 1);
    e.Node<SartharionRaidHoldTrigger, SartharionRaidHoldAction>(ACTION_RAID + 1);
    e.Node<SartharionPortalEnterTrigger, SartharionEnterTwilightPortalAction>(ACTION_RAID + 1);
    e.Node<SartharionDrakeRearTrigger, SartharionDrakeRearAction>(ACTION_MOVE + 6);
    e.Node<SartharionFlankTrigger, SartharionFlankAction>(ACTION_MOVE + 5);
    e.Node<SartharionMeleePositioningTrigger>("rear flank", ACTION_MOVE + 4);

    e.Block("sartharion realm wave wait", Role::Any, InRealmWaitingOutWave,
            GENERIC_MOVERS | WANDER_MOVERS | Family::MoveOutOfCollision | Family::MoveOutOfEnemyContact);

    e.Block("sartharion wander hold", Role::Any, EncounterActive, WANDER_MOVERS);

    e.OwnTargeting("sartharion targeting", Role::Dps, EncounterActive, Family::DpsAssist);
    e.LiveMultiplier<SartharionMainTankTargetMultiplier>(Family::TankAssist | Family::Taunt);
    e.LiveMultiplier<SartharionOffTankBossMultiplier>(Family::Taunt | Family::TankAssist |
                                                      Family::AggressiveTarget | Family::AttackAnything);

    e.Block("sartharion redirect owner", Role::Any, EncounterActive, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});

    e.Block("sartharion main tank defensives hold", Role::MainTank, EncounterActive, 0, HeldTankDefensiveNames());

    e.Block("sartharion dodge movers hold", Role::Any, DodgeLive, GENERIC_MOVERS);

    e.Block("sartharion off-tank movers hold", Role::Any, OffTankInFight, GENERIC_MOVERS);

    e.Block("sartharion main tank movers hold", Role::MainTank, MainTankOnBoss, GENERIC_MOVERS);

    e.Block("sartharion raid formation hold", Role::Ranged | Role::Heal, EncounterActive, FORMATION_MOVERS);

    e.LiveMultiplier<SartharionRearFlankMultiplier>(Family::RearFlank);

    e.Block("sartharion tank caster form hold", Role::Tank, EncounterActive, 0, {"caster form"});

    e.Block("sartharion mount hold", Role::Any, EncounterActive, 0, {"check mount state"});

    e.Block("sartharion blink hold", Role::Any, EncounterActive, Family::Blink | Family::Disengage);

    e.Block("sartharion unclamped movers hold", Role::Any, EncounterActive,
            Family::AvoidAoe | Family::MoveOutOfCollision | Family::MoveOutOfEnemyContact);

    e.LiveMultiplier<SartharionBossReachMultiplier>(GENERIC_MOVERS);

    e.Exclusive("sartharion off platform first", Role::Any, OffPlatformLive, 0,
                {SartharionReturnToPlatformAction::Name});
    e.Exclusive("sartharion tsunami first", Role::Any, TsunamiLive, 0, {SartharionTsunamiCorridorAction::Name});
    e.Exclusive("sartharion fissure first", Role::Any, FissureLive, 0, {SartharionAvoidTwilightFissureAction::Name});

    e.LiveMultiplier<SartharionBurstWindowMultiplier>(Family::AnyAction);

    e.Tick(TickSartharion);
    e.OnFightEnd(ResetSartharionEncounter);
}
}

EncounterDefinition const& OsSartharionDefinition()
{
    static EncounterDefinition const definition(OS_BOSS_SARTHARION, BossStateGate, "sartharion", &DefineSartharion);
    return definition;
}
