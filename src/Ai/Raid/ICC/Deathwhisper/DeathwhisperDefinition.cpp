/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "DeathwhisperActions.h"
#include "ICCEncounterGate.h"
#include "DeathwhisperBrake.h"
#include "DeathwhisperCleave.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperDefensives.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperMultipliers.h"
#include "DeathwhisperPlatform.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTanks.h"
#include "DeathwhisperTargets.h"
#include "ICCSeams.h"
#include "DeathwhisperTriggers.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccDeathwhisper;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool LdwFightLive(PlayerbotAI* botAI) { return LdwBoss(botAI) != nullptr; }

bool LdwDodging(PlayerbotAI* botAI) { return LdwDodgeKind(botAI) != LdwHazardKind::None; }

bool LdwOwnsTargeting(PlayerbotAI* botAI)
{
    return IccResolverPicks<&LdwTarget>(botAI) || LdwPushHeld(botAI) || LdwOpenHeld(botAI);
}

bool InLdwRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(ICC_LDW_HOME) <= LDW_ROOM_RADIUS;
}

void DefineDeathwhisper(EncounterBuilder& e)
{
    e.Node<IccLadyDeathwhisperShadeEscapeTrigger, IccLadyDeathwhisperShadeEscapeAction>(ACTION_EMERGENCY + 7);
    e.Node<IccLadyDeathwhisperShadeFreeTrigger, IccLadyDeathwhisperShadeFreeAction>(ACTION_EMERGENCY + 6.5f);
    e.Node<IccLadyDeathwhisperDodgeTrigger, IccLadyDeathwhisperDodgeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.BetweenPulls(&InLdwRoom,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccDarkReckoningTrigger, IccDarkReckoningAction>(ACTION_EMERGENCY + 5,
                                                                               EncounterRow::Mover);
                   });
    e.Node<IccLadyDeathwhisperBlastCoverTrigger, IccLadyDeathwhisperBlastCoverAction>(ACTION_RAID + 8.6f);
    e.Node<IccLadyDeathwhisperVolleyCoverTrigger, IccLadyDeathwhisperVolleyCoverAction>(ACTION_RAID + 8.5f);
    e.Node<IccLadyDeathwhisperDefensiveTrigger, IccLadyDeathwhisperDefensiveAction>(ACTION_RAID + 8);
    e.Node<IccLadyDeathwhisperBoltKickTrigger, IccLadyDeathwhisperBoltKickAction>(ACTION_RAID + 7.5f);
    e.Node<IccLadyDeathwhisperThreatDropTrigger, IccLadyDeathwhisperThreatDropAction>(ACTION_RAID + 7.3f);
    e.Node<IccLadyDeathwhisperCapSwapTrigger, IccLadyDeathwhisperCapSwapAction>(ACTION_RAID + 7.2f);
    e.Node<IccLadyDeathwhisperSplashStopTrigger, IccLadyDeathwhisperSplashStopAction>(ACTION_RAID + 7.15f);
    e.Node<IccLadyDeathwhisperPushStopTrigger, IccLadyDeathwhisperPushStopAction>(ACTION_RAID + 7.1f);
    e.Node<IccLadyDeathwhisperCleaveTrigger, IccLadyDeathwhisperCleaveAction>(ACTION_RAID + 7, EncounterRow::Mover);
    e.Node<IccLadyDeathwhisperKiteTrigger, IccLadyDeathwhisperKiteAction>(ACTION_RAID + 6.8f, EncounterRow::Mover);
    e.Node<IccLadyDeathwhisperFrostboltTrigger, IccLadyDeathwhisperFrostboltAction>(ACTION_RAID + 6);
    e.Node<IccLadyDeathwhisperDominateMindTrigger, IccLadyDeathwhisperDominateMindAction>(ACTION_RAID + 5);
    e.Node<IccLadyDeathwhisperPurgeTrigger, IccLadyDeathwhisperPurgeAction>(ACTION_RAID + 4.5f);
    e.Node<IccLadyDeathwhisperSalvationTrigger, IccLadyDeathwhisperSalvationAction>(ACTION_RAID + 4.4f);
    e.Node<IccLadyDeathwhisperTauntTrigger, IccLadyDeathwhisperTauntAction>(ACTION_RAID + 4);
    e.Node<IccLadyDeathwhisperSecondTauntTrigger, IccLadyDeathwhisperSecondTauntAction>(ACTION_RAID + 3.95f);
    e.Node<IccLadyDeathwhisperStunTrigger, IccLadyDeathwhisperStunAction>(ACTION_RAID + 3.9f);
    e.Node<IccLadyDeathwhisperSnareTrigger, IccLadyDeathwhisperSnareAction>(ACTION_RAID + 3.8f);
    e.Node<IccLadyDeathwhisperPickupNitroTrigger, IccLadyDeathwhisperPickupNitroAction>(ACTION_RAID + 3.6f);
    e.Node<IccLadyDeathwhisperTakeoverTrigger, IccLadyDeathwhisperTakeoverAction>(ACTION_RAID + 3.5f);
    e.Node<IccLadyDeathwhisperHealFirstTrigger, IccLadyDeathwhisperHealFirstAction>(ACTION_RAID + 3.2f);
    e.Node<IccLadyDeathwhisperRedirectTrigger, IccLadyDeathwhisperRedirectAction>(ACTION_RAID + 3);
    e.Node<IccLadyDeathwhisperTargetTrigger, IccLadyDeathwhisperTargetAction>(ACTION_RAID + 2);
    e.Node<IccLadyDeathwhisperFrostTrapTrigger, IccLadyDeathwhisperFrostTrapAction>(ACTION_RAID + 1.5f,
                                                                                    EncounterRow::Mover);
    e.Node<IccLadyDeathwhisperDoorTrigger, IccLadyDeathwhisperDoorAction>(ACTION_RAID + 1, EncounterRow::Mover);
    e.Node<IccLadyDeathwhisperCenterTrigger, IccLadyDeathwhisperCenterAction>(ACTION_RAID + 0.5f,
                                                                              EncounterRow::Mover);
    e.Node<IccLadyDeathwhisperHealerTrigger, IccLadyDeathwhisperHealerAction>(ACTION_MOVE + 7, EncounterRow::Mover);
    e.Node<IccLadyDeathwhisperPlatformTrigger, IccLadyDeathwhisperPlatformAction>(ACTION_MOVE + 6,
                                                                                  EncounterRow::Mover);

    e.LiveMultiplier<IccLadyDeathwhisperMultiplier>(Family::Spell);
    e.LiveMultiplier<IccLadyDeathwhisperBrakeMultiplier>(Family::Spell | Family::Melee | Family::PetAttack);
    e.LiveMultiplier<IccLadyDeathwhisperShadeCastMultiplier>(Family::Spell);
    e.LiveMultiplier<IccLadyDeathwhisperKiteCastMultiplier>(Family::Spell);
    e.LiveMultiplier<IccLadyDeathwhisperKickHoldMultiplier>(Family::Spell);

    e.Exclusive("lady deathwhisper dodge", Role::Any, &LdwDodging, 0, {IccLadyDeathwhisperDodgeAction::Name});
    e.BetweenPulls(&InLdwRoom,
                   [](EncounterBuilder& s)
                   {
                       s.Exclusive("lady deathwhisper dark reckoning", Role::Any, &LdwDarkReckoningDodging, 0,
                                   {IccDarkReckoningAction::Name});
                   });
    e.OwnMovement("lady deathwhisper deformed kite", Role::Tank, &LdwKitesDeformed, Family::Attack,
                  {IccLadyDeathwhisperKiteAction::Name, IccLadyDeathwhisperDodgeAction::Name,
                   IccDarkReckoningAction::Name, "reach party member to resurrect"});
    e.OwnMovement("lady deathwhisper door hold", Role::Tank, &LdwHoldsDoor, Family::Attack,
                  {IccLadyDeathwhisperDoorAction::Name, IccLadyDeathwhisperKiteAction::Name,
                   IccLadyDeathwhisperDodgeAction::Name, IccDarkReckoningAction::Name,
                   "reach party member to resurrect"});
    e.OwnMovement("lady deathwhisper center hold", Role::Tank, &LdwDragsToCenter, Family::Attack,
                  {IccLadyDeathwhisperCenterAction::Name, IccLadyDeathwhisperDodgeAction::Name,
                   IccDarkReckoningAction::Name, "reach party member to resurrect"});
    e.OwnMovement("lady deathwhisper cleave hold", Role::NonTank, &LdwHoldsCleaveStand,
                  Family::Attack | Family::Reach | Family::ReachHeal,
                  {IccLadyDeathwhisperCleaveAction::Name, IccLadyDeathwhisperDodgeAction::Name,
                   IccDarkReckoningAction::Name, IccLadyDeathwhisperDominateMindAction::Name,
                   "reach party member to resurrect"});
    e.OwnMovement("lady deathwhisper platform hold", Role::Ranged | Role::Heal, &LdwHoldsPlatform,
                  Family::Attack | Family::ReachHeal,
                  {IccLadyDeathwhisperPlatformAction::Name, IccLadyDeathwhisperDodgeAction::Name,
                   IccLadyDeathwhisperCleaveAction::Name, IccLadyDeathwhisperHealerAction::Name,
                   IccLadyDeathwhisperFrostTrapAction::Name, IccLadyDeathwhisperDominateMindAction::Name,
                   IccDarkReckoningAction::Name, "reach party member to resurrect"});
    e.Block("lady deathwhisper kite charges", Role::Tank, &LdwKitesDeformed, Family::Charge);
    e.Block("lady deathwhisper platform escapes", Role::Ranged | Role::Heal, &LdwHoldsPlatform,
            Family::Blink | Family::Disengage);
    e.Block("lady deathwhisper hazard band", Role::Any, &LdwNearHazard,
            Family::Reach | Family::ReachHeal | Family::Follow | Family::CombatFormationMove | Family::Charge |
                Family::Blink | Family::Disengage);
    e.Block("lady deathwhisper avoid aoe", Role::Any, &LdwFightLive, Family::AvoidAoe);
    e.Block("lady deathwhisper dominated players", Role::Any, &LdwFightLive, 0, {"attack enemy player"});
    e.Block("lady deathwhisper add polymorph", Role::Any, &LdwFightLive, 0, {"polymorph"});
    e.Block("lady deathwhisper taunts", Role::Tank, &LdwFightLive, Family::Taunt);
    e.Block("lady deathwhisper tank defensives", Role::Tank, &LdwFightLive, 0, HeldTankDefensiveNames());
    e.Block("lady deathwhisper tank cooldowns", Role::Tank, &LdwHoldsTankCooldowns, 0, LdwTankDamageCooldowns());
    e.Block("lady deathwhisper cover reserve", Role::Any, &LdwFightLive, 0, {"aura mastery", "divine sacrifice"});
    e.Block("lady deathwhisper misdirection reserve", Role::Any, &LdwKeepsMisdirection, 0,
            {"misdirection on main tank"});
    e.Block("lady deathwhisper volley cover hold", Role::Any, &IsLdwVolleyCoverHeld, 0, RaidCoverClassNodes());
    e.OwnTargeting("lady deathwhisper targeting", Role::Any, &LdwOwnsTargeting);

    e.Tick(&LdwTick);
    e.OnFightEnd(&LdwReset);
}
}

EncounterDefinition const& IccDeathwhisperDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_LADY_DEATHWHISPER, BossStateGate, "lady-deathwhisper",
                                                &DefineDeathwhisper);
    return definition;
}
