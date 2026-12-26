/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxDefinitions.h"
#include "NaxxSupport.h"
#include "NaxxTanks.h"
#include "PlayerbotAI.h"
#include "RaidRows.h"
#include "Strategy.h"
#include "ThaddiusCharges.h"
#include "ThaddiusFight.h"
#include "ThaddiusSplit.h"
#include "ThaddiusStands.h"
#include "ThaddiusState.h"
#include "ThaddiusTargets.h"

using namespace NaxxThaddius;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool TauntLooseAdd(Player* bot)
{
    Unit* add = LooseAdd(bot);
    return add && AiOf(bot)->CastSpell(ReadyTaunt(bot, add), add);
}

bool RaidLow(Player* bot) { return InPhase(bot, Phase::Thaddius) && LowRaidCover(bot) != RaidCover::None; }

void DefineThaddius(EncounterBuilder& e)
{
    e.BetweenPulls(Rule<&InRoom>,
                   [](EncounterBuilder& s)
                   {
                       RaidRowBuilder(s).Node("thaddius prepull split", When(&StagePlace), "thaddius prepull split",
                                              MoveTo(&StagePlace), ACTION_RAID, EncounterRow::Mover);
                       s.Block("thaddius prepull", Role::Any, Rule<&Staged>, Family::Follow);
                       s.Tick(TickThaddius);
                   });

    RaidRowBuilder rows(e);
    rows.Node("thaddius phase thaddius", When(&ChargeCamp), "thaddius move polarity", MoveTo(&ChargeCamp),
              ACTION_EMERGENCY + 6, EncounterRow::Mover);
    rows.Node("thaddius phase transition", When(&CrossesOver), "thaddius move to platform", Walk(&CrossOver),
              ACTION_EMERGENCY + 5, EncounterRow::Mover);
    rows.Node("thaddius raid low", When(&RaidLow), "thaddius raid cooldown", Do(&CastLowRaidCover),
              ACTION_EMERGENCY + 4);
    rows.Node("thaddius power surge", WhenReady(&SurgeButton), "thaddius tank cooldown",
              Press(&SurgeButton, "thaddius.defensive"), ACTION_EMERGENCY + 3);

    rows.Node("thaddius off target", WhenOffPick(&ThaddiusTarget), "thaddius choose target",
              AttackPick(&ThaddiusTarget), ACTION_RAID + 7);
    rows.Node("thaddius phase pet lose aggro", When(&LooseAdd), "thaddius taunt add", Do(&TauntLooseAdd),
              ACTION_RAID + 6);
    rows.Node("thaddius off add place", When(&AddPlace), "thaddius add position", MoveTo(&AddPlace), ACTION_RAID + 5,
              EncounterRow::Mover);
    rows.Node("thaddius redirect threat", When(&RedirectDue), "thaddius redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 3);

    e.OwnTargeting("thaddius targeting", Role::Any, Rule<&PicksTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                       Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti);
    e.Block("thaddius taunts", Role::Tank, Rule<&LeavesTaunts>, Family::Taunt);
    e.Block("thaddius redirect owner", Role::Any, Rule<&Fighting>, 0,
            {"tricks of the trade on main tank", "misdirection on main tank"});
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee, "thaddius add hold", &VetoHeldAdd);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "thaddius late cast", &VetoLateCast);
    e.LiveMultiplier<RaidVeto>(Family::AnyAction, "thaddius burst hold", &VetoEarlyBurst);

    e.OwnMovement("thaddius add place", Role::Any, Rule<&HoldsAddPlace>, Family::Attack);
    e.Block("thaddius add movement", Role::Any, Rule<&FightsAdd>,
            Family::Follow | Family::Flee | Family::RunAway | Family::MoveRandom | Family::MoveOutOfCollision |
                Family::MoveOutOfEnemyContact | Family::CombatFormationMove | Family::TankFace,
            {"sprint"});
    e.Exclusive("thaddius crossing", Role::Any, Rule<&CrossesOver>, 0, {"thaddius move to platform"});
    e.OwnMovement("thaddius camp movement", Role::Any, Rule<&HoldsCamp>, Family::Attack);
    e.Block("thaddius camp jumps", Role::Any, Rule<&HoldsCamp>, Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree"});

    e.OnFightEnd(ResetThaddius);
}
}

EncounterDefinition const& NaxxThaddiusDefinition()
{
    static EncounterDefinition const definition(NAXX_BOSS_THADDIUS, BossStateGate, "thaddius", &DefineThaddius);
    return definition;
}
