/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "GluthDecimate.h"
#include "GluthFight.h"
#include "GluthKiter.h"
#include "GluthSlows.h"
#include "GluthStands.h"
#include "GluthState.h"
#include "GluthTanks.h"
#include "GluthTargets.h"
#include "RaidRows.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace NaxxGluth;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
constexpr uint32 SPELL_TRANQUILIZING_SHOT = 19801;

void DefineGluth(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("gluth decimate button due", When(&DecimateButton), "gluth decimate button", Do(&PressDecimateButton),
              ACTION_EMERGENCY + 6);
    rows.Node("gluth decimate shield due", When(&TankToShield), "gluth decimate shield",
              Cast("power word: shield", &TankToShield), ACTION_EMERGENCY + 5);
    rows.Node("gluth decimated tank", When(&DecimatedTank), "gluth heal tank", Do(&HealDecimatedTank),
              ACTION_EMERGENCY + 4);
    rows.Node("gluth wounds high", When(&SwapDue), "gluth take boss", Do(&TakeBoss), ACTION_EMERGENCY + 3);
    rows.Node("gluth frenzy", When(&EnragedBoss), "gluth tranquilizing shot",
              Cast(SPELL_TRANQUILIZING_SHOT, &EnragedBoss), ACTION_EMERGENCY + 2);
    rows.Node("gluth frenzy stays", WhenReady(&EnrageButton), "gluth tank cooldown",
              Press(&EnrageButton, "gluth.defensive"), ACTION_EMERGENCY + 1);

    rows.Node("gluth tank form due", When(&TankFormDue), "gluth tank form", Do(&TakeTankForm), ACTION_RAID + 7);
    rows.Node("gluth zombie loose", When(&ZombieToCatch), "gluth catch zombie", Do(&CatchZombie), ACTION_RAID + 6);
    rows.Node("gluth slow due", When(&SlowDue), "gluth slowdown", Do(&LaySlow), ACTION_RAID + 5);
    rows.Node("gluth off place", When(&Place), "gluth position", MoveTo(&Place), ACTION_RAID + 4, EncounterRow::Mover);
    rows.Node("gluth redirect threat", When(&RedirectDue), "gluth redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 3);
    rows.Node("gluth zombie crowd", When(&CrowdedZombie), "gluth crowd spell", Do(&CastOnCrowd), ACTION_RAID + 2);
    rows.Node("gluth off target", WhenOffPick(&GluthTarget), "gluth choose target", AttackPick(&GluthTarget),
              ACTION_RAID + 1);

    e.OwnTargeting("gluth targeting", Role::Any, Rule<&PicksTarget>);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "gluth burst hold", &VetoBurst);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee | Family::DebuffOnAttacker, "gluth threat hold",
                               &VetoThreat);
    e.Block("gluth zombie debuffs", Role::Any, Rule<&SparesZombies>, Family::DebuffOnAttacker, {"starfall"});
    e.Block("gluth taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("gluth redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.Block("gluth tank defensive hold", Role::Tank, Rule<&SavesButtons>, 0, HeldTankDefensiveNames());
    e.Block("gluth healthstone hold", Role::Dps, Rule<&LeavesHealthstone>, 0, {"healthstone"});
    e.Block("gluth earthbind keep", Role::Any, Rule<&KeepsEarthbind>, 0, EARTHBIND_REPLACERS);

    e.OwnMovement("gluth place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.Block("gluth leaps", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage);
    e.Block("gluth flee", Role::Any, Rule<&Fighting>, Family::Flee);

    e.Tick(TickGluth);
    e.OnFightEnd(ResetGluth);
}
}

EncounterDefinition const& NaxxGluthDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_GLUTH, BossStateGate, "gluth", &DefineGluth);
    return definition;
}
