/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganDance.h"
#include "HeiganFight.h"
#include "HeiganState.h"
#include "HeiganSupport.h"
#include "NaxxDefinitions.h"
#include "NaxxSupport.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxHeigan;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
std::vector<std::string> const ASPECTS = {"aspect of the viper", "aspect of the dragonhawk", "aspect of the hawk",
                                          "aspect of the monkey", "aspect of the wild"};

bool CureFever(Player* bot) { return CureDisease(bot, FeverPatient(bot)); }

void DefineHeigan(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("heigan tank fevered", WhenReady(&TankButton), "heigan tank cooldown",
              Press(&TankButton, "heigan.defensive"), ACTION_EMERGENCY + 6);
    rows.Node("heigan late", When(&HurryDue), "heigan hurry", Do(&Hurry), ACTION_EMERGENCY + 5);
    rows.Node("heigan loose", When(&TauntDue), "heigan taunt back", Do(&TauntBack), ACTION_EMERGENCY + 4);

    rows.Node("heigan pack over", When(&PackOver), "heigan drop the pack", Do(&DropPack), ACTION_RAID + 7);
    rows.Node("heigan pack due", When(&PackDue), "heigan aspect of the pack", Cast("aspect of the pack", &Self),
              ACTION_RAID + 6);
    rows.Node("heigan decrepit fever", When(&FeverPatient), "heigan dispel decrepit fever", Do(&CureFever),
              ACTION_RAID + 5);
    rows.Node("heigan melee", When(&MeleeOffPlace), "heigan dance melee", Walk(&Dance), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("heigan ranged", When(&RangedOffPlace), "heigan dance ranged", Walk(&Dance), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("heigan off target", WhenOffPick(&HeiganTarget), "heigan choose target", AttackPick(&HeiganTarget),
              ACTION_RAID + 1);

    e.OwnTargeting("heigan targeting", Role::Any, Rule<&PicksTarget>);
    e.OwnMovement("heigan dance movement", Role::Any, Rule<&HasPlace>, Family::Attack);
    e.Block("heigan leaps", Role::Any, Rule<&Fighting>,
            Family::CombatFormationMove | Family::Disengage | Family::Blink);
    e.Block("heigan charges", Role::Any, Rule<&HasPlace>, Family::Charge, {"killing spree"});
    e.LiveMultiplier<RaidVeto>(Family::Spell, "heigan dance", &VetoUnfinished);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "heigan burst hold", &VetoBurst);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee | Family::DebuffOnAttacker, "heigan threat hold",
                               &VetoThreat);
    e.Block("heigan taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("heigan redirect hold", Role::Any, Rule<&HoldsRedirect>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.Block("heigan fever owner", Role::Any, Rule<&Fighting>, 0, CLASS_DISEASE_CURES);
    e.Block("heigan sprint keep", Role::Any, Rule<&Fighting>, 0, {"sprint", "dash"});
    e.Block("heigan daze guard", Role::Any, Rule<&Fighting>, 0, {"aspect of the pack", "aspect of the cheetah"});
    e.Block("heigan pack keep", Role::Any, Rule<&CarriesPack>, 0, ASPECTS);

    e.Tick(TickHeigan);
    e.OnFightEnd(ResetHeigan);
}
}

EncounterDefinition const& NaxxHeiganDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_HEIGAN, BossStateGate, "heigan the unclean", &DefineHeigan);
    return definition;
}
