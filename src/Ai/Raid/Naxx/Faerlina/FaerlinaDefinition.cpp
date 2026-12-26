/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"

#include "FaerlinaEmbrace.h"
#include "FaerlinaFight.h"
#include "FaerlinaRain.h"
#include "FaerlinaStands.h"
#include "FaerlinaState.h"
#include "FaerlinaTargets.h"
#include "NaxxSupport.h"
#include "RaidRows.h"
#include "Strategy.h"

using namespace NaxxFaerlina;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
Player* PoisonedPatient(Player* bot)
{
    return Fighting(bot) && !IsControlPriest(bot) ? PoisonedFor(bot, {28796, 54098}, true) : nullptr;
}

bool TotemDue(Player* bot) { return Fighting(bot) && CleansingTotemDue(bot, bot); }

void DefineFaerlina(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("faerlina worshipper controlled", When(&ControlsWorshipper), "faerlina widow's embrace",
              Do(&GiveEmbrace), ACTION_EMERGENCY + 8);
    rows.Node("faerlina control due", When(&ControlTarget), "faerlina mind control",
              Cast("mind control", &ControlTarget), ACTION_EMERGENCY + 7);
    rows.Node("faerlina priest off place", When(&ControlStand), "faerlina priest position", MoveTo(&ControlStand),
              ACTION_EMERGENCY + 6, EncounterRow::Mover);
    rows.Node("faerlina tank cooldown", WhenReady(&TankButton), "faerlina tank cooldown",
              Press(&TankButton, "faerlina.defensive"), ACTION_EMERGENCY + 5);
    rows.Node("faerlina tank save due", When(&TankSaveDue), "faerlina tank save", Do(&SaveTank),
              ACTION_EMERGENCY + 5);

    rows.Node("faerlina rain", When(&RainStep), "faerlina avoid rain", MoveTo(&RainStep), ACTION_RAID + 6,
              EncounterRow::Mover);
    rows.Node("faerlina cleansing totem due", When(&TotemDue), "faerlina cleansing totem", Do(&DropCleansingTotem),
              ACTION_RAID + 5);
    rows.Node("faerlina poisoned", When(&PoisonedPatient), "faerlina cure poison",
              Do([](Player* bot) { return CurePoison(bot, PoisonedPatient(bot)); }), ACTION_RAID + 4);
    rows.Node("faerlina redirect due", When(&RedirectDue), "faerlina redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 3);
    rows.Node("faerlina off place", When(&Place), "faerlina position", MoveTo(&Place), ACTION_RAID + 2,
              EncounterRow::Mover);
    rows.Node("faerlina off target", WhenOffPick(&FaerlinaTarget), "faerlina choose target",
              AttackPick(&FaerlinaTarget), ACTION_RAID + 1);

    e.OwnTargeting("faerlina targeting", Role::Any, Rule<&PicksTarget>);
    e.Block("faerlina redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "faerlina worshipper splash hold", &VetoWorshipperSplash);
    e.LiveMultiplier<RaidVeto>(Family::DebuffOnAttacker, "faerlina worshipper dot hold", &VetoWorshipperDot);

    e.Block("faerlina poison owner", Role::Any, Rule<&Fighting>, 0, CLASS_POISON_CURES);
    e.Block("faerlina water totem keep", Role::Any, Rule<&Fighting>, 0, OTHER_WATER_TOTEMS);
    e.Block("faerlina control keep", Role::Any, Rule<&ControlsWorshipper>, Family::Spell);

    e.Exclusive("faerlina priest first", Role::Any, Rule<&IsControlPriest>, 0, {"faerlina priest position"});
    e.Block("faerlina avoid aoe", Role::Any, Rule<&Fighting>, Family::AvoidAoe);
    e.OwnMovement("faerlina place movement", Role::Any, Rule<&HoldsPlace>, Family::Attack);
    e.OwnMovement("faerlina rain wait", Role::Melee, Rule<&WaitsForRain>, Family::Attack);

    e.Tick(TickFaerlina);
    e.OnFightEnd(ResetFaerlina);
}
}

EncounterDefinition const& NaxxFaerlinaDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_FAERLINA, BossStateGate, "grand widow faerlina",
                                                &DefineFaerlina);
    return definition;
}
