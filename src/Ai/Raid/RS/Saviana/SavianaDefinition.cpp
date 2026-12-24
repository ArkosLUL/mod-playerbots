/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSDefinitions.h"

#include "RSEncounterGate.h"
#include "RaidBurstWindow.h"
#include "RaidTankDefensive.h"
#include "SavianaActions.h"
#include "SavianaCommon.h"
#include "SavianaMultipliers.h"
#include "SavianaState.h"
#include "SavianaTriggers.h"
#include "Strategy.h"

using namespace RsSaviana;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void DefineSaviana(EncounterBuilder& e)
{
    e.LiveMultiplier<RaidTankHoldMultiplier>(Family::AnyAction);
    e.LiveMultiplier<RaidBurstWindowMultiplier>(Family::AnyAction, "rs saviana burst", &SavianaBurst);

    e.Node<RsSavianaRunTrigger, RsSavianaRunAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<RsSavianaSideStepTrigger, RsSavianaSideStepAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<RsSavianaTauntTrigger, RsSavianaTauntAction>(ACTION_RAID + 9);
    e.Node<RsSavianaTranquilizeTrigger, RsSavianaTranquilizeAction>(ACTION_RAID + 9);
    e.Node<RsSavianaDefensiveTrigger, RsSavianaDefensiveAction>(ACTION_RAID + 8);
    e.Node<RsSavianaCoverTrigger, RsSavianaCoverAction>(ACTION_RAID + 7);
    e.Node<RsSavianaStandTrigger, RsSavianaStandAction>(ACTION_RAID + 6, EncounterRow::Mover);
    e.Node<RsSavianaYieldTrigger, RsSavianaYieldAction>(ACTION_RAID + 5);
    e.Node<RsSavianaResistAuraTrigger, RsSavianaResistAuraAction>(ACTION_RAID + 4);
    e.Node<RsSavianaTargetTrigger, RsSavianaTargetAction>(ACTION_RAID + 3);
    e.Node<RsSavianaMeleeFlankTrigger>("rear flank", ACTION_RAID + 2);

    e.LiveMultiplier<RsSavianaYieldMultiplier>(Family::Spell | Family::Melee);

    e.OwnMovement("rs saviana places", Role::Any, &HoldsSavianaStand, Family::Attack);
    e.Block("rs saviana leaps", Role::Any, &HoldsSavianaStand, Family::Charge | Family::Blink | Family::Disengage);
    e.OwnTargeting("rs saviana targeting", Role::Any, &RsResolverPicks<&GetSavianaTarget>, RS_TARGET_PICKERS);
    e.Block("rs saviana taunts", Role::Tank, &IsSavianaLive, Family::Taunt);
    e.Block("rs saviana tank defensive hold", Role::Tank, &IsSavianaDefensiveHeld, 0, HeldTankDefensiveNames());
    e.Block("rs saviana tranquilizing hold", Role::Ranged, &IsSavianaLive, 0, {"tranquilizing shot"});
    e.Block("rs saviana resistance aura hold", Role::Any, &HoldsSavianaResistAura, 0,
            {"devotion aura", "retribution aura", "concentration aura", "crusader aura", "sanctity aura",
             "fire resistance aura", "frost resistance aura", "shadow resistance aura"});

    e.Tick(&TickSaviana);
    e.OnFightEnd(&ResetSaviana);
}
}

EncounterDefinition const& RsSavianaDefinition()
{
    static EncounterDefinition const definition(RS_BOSS_SAVIANA_RAGEFIRE, BossStateGate, "saviana-ragefire",
                                                &DefineSaviana);
    return definition;
}
