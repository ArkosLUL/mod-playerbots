/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "NaxxInterrupts.h"
#include "NaxxSupport.h"
#include "NothBlink.h"
#include "NothFight.h"
#include "NothStands.h"
#include "NothState.h"
#include "NothSupport.h"
#include "NothTargets.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxNoth;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool CureCursed(Player* bot) { return CureCurse(bot, CursePatient(bot)); }

void DefineNoth(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("noth tank cooldown due", WhenReady(&TankButton), "noth tank cooldown",
              Press(&TankButton, "noth.defensive"), ACTION_EMERGENCY + 6);
    rows.Node("noth guardian casts", When(&GuardianToKick), "noth kick guardian", Do(&KickGuardian),
              ACTION_EMERGENCY + 5);
    rows.Node("noth blink", When(&BlinkTaunt), "noth taunt back", Do(&TauntBack), ACTION_EMERGENCY + 4);
    rows.Node("noth raid crippled", When(&MassDispelCenter), "noth mass dispel",
              Cast(SPELL_MASS_DISPEL, &MassDispelCenter), ACTION_EMERGENCY + 3);
    rows.Node("noth tank crippled", When(&TankToCleanse), "noth cleanse tank", Cast(SPELL_CLEANSE, &TankToCleanse),
              ACTION_EMERGENCY + 2);

    rows.Node("noth curse", When(&CursePatient), "noth dispel curse", Do(&CureCursed), ACTION_RAID + 5);
    rows.Node("noth redirect due", When(&RedirectDue), "noth redirect threat", Redirect(&BossTank, &RedirectDump),
              ACTION_RAID + 3);
    rows.Node("noth", When(&Place), "noth position", MoveTo(&Place), ACTION_RAID + 2, EncounterRow::Mover);
    rows.Node("noth off target", WhenOffPick(&NothTarget), "noth choose target", AttackPick(&NothTarget),
              ACTION_RAID + 1);

    e.OwnTargeting("noth targeting", Role::Any, Rule<&PicksTarget>);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee, "noth blink hold", &VetoBossHit);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "noth burst hold", &VetoBurst);

    e.Block("noth taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("noth redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.Block("noth curse owner", Role::Any, Rule<&Fighting>, 0, CLASS_CURSE_CURES);
    e.Block("noth kick owner", Role::Any, Rule<&Fighting>, 0, CLASS_INTERRUPTS);

    e.OwnMovement("noth place movement", Role::Any, Rule<&HasPlace>, Family::Attack);
    e.Block("noth formation", Role::Any, Rule<&Fighting>, Family::CombatFormationMove);

    e.Tick(TickNoth);
    e.OnFightEnd(ResetNoth);
}
}

EncounterDefinition const& NaxxNothDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_NOTH, BossStateGate, "noth the plaguebringer", &DefineNoth);
    return definition;
}
