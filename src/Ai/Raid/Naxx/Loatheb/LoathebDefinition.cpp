/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "LoathebAura.h"
#include "LoathebDoom.h"
#include "LoathebFight.h"
#include "LoathebSpores.h"
#include "LoathebStands.h"
#include "LoathebState.h"
#include "LoathebTargets.h"
#include "RaidRows.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace NaxxLoatheb;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineLoatheb(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("loatheb tank cooldown due", WhenReady(&TankButton), "loatheb tank cooldown",
              Press(&TankButton, "loatheb.defensive"), ACTION_EMERGENCY + 6);
    rows.Node("loatheb tank save due", When(&TankSaveDue), "loatheb tank save", Do(&SaveTank), ACTION_EMERGENCY + 5);
    rows.Node("loatheb doom", WhenReady(&DoomEscape), "loatheb doom escape", Press(&DoomEscape, "loatheb.escape"),
              ACTION_EMERGENCY + 4);
    rows.Node("loatheb doom lands", When(&DoomSaveDue), "loatheb doom save", Do(&CastDoomSave), ACTION_EMERGENCY + 3);
    rows.Node("loatheb spore loose", When(&SporeToCatch), "loatheb catch spore", Do(&CatchSpore),
              ACTION_EMERGENCY + 2);
    rows.Node("loatheb tank bare", When(&TankToShield), "loatheb shield tank",
              Cast("power word: shield", &TankToShield), ACTION_EMERGENCY + 1);

    rows.Node("loatheb window", When(&WindowPatient), "loatheb heal tank", Do(&HealInWindow), ACTION_RAID + 5);
    rows.Node("loatheb shadow aura due", When(&ShadowAuraDue), "loatheb shadow aura", Do(&RaiseShadowAura),
              ACTION_RAID + 4);
    rows.Node("loatheb off place", When(&Place), "loatheb position", MoveTo(&Place), ACTION_RAID + 3,
              EncounterRow::Mover);
    rows.Node("loatheb redirect due", When(&RedirectDue), "loatheb redirect threat",
              Redirect(&BossTank, &RedirectDump), ACTION_RAID + 2);
    rows.Node("loatheb off target", WhenOffPick(&LoathebTarget), "loatheb choose target", AttackPick(&LoathebTarget),
              ACTION_RAID + 1);
    rows.Node("loatheb heals nothing", When(&HealerHit), "loatheb healer damage", Do(&HitAsHealer), ACTION_NORMAL);

    e.OwnTargeting("loatheb targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("loatheb attacker debuffs", Role::Any, Rule<&Fighting>, Family::DebuffOnAttacker);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "loatheb spore hold", &VetoSporeHit);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "loatheb burst hold", &VetoBurst);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "loatheb heal hold", &VetoLostHeal);
    e.Block("loatheb window only", Role::Any, Rule<&HealsNothing>, 0, WINDOW_ONLY);
    e.Block("loatheb ghouls", Role::Any, Rule<&Fighting>, 0, {"army of the dead"});

    e.Block("loatheb tank defensive hold", Role::Tank, Rule<&SavesTankButtons>, 0, HeldTankDefensiveNames());
    e.Block("loatheb taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("loatheb redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.Block("loatheb doom save keep", Role::Any, Rule<&Fighting>, 0, DOOM_COVERS);
    e.Block("loatheb shadow aura hold", Role::Any, Rule<&HoldsShadowAura>, 0, OTHER_PALADIN_AURAS);

    e.OwnMovement("loatheb place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.Block("loatheb leaps", Role::Any, Rule<&HoldsPlace>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree"});
    e.Block("loatheb flee", Role::Any, Rule<&Fighting>, Family::Flee);

    e.Tick(TickLoatheb);
    e.OnFightEnd(ResetLoatheb);
}
}

EncounterDefinition const& NaxxLoathebDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_LOATHEB, BossStateGate, "loatheb", &DefineLoatheb);
    return definition;
}
