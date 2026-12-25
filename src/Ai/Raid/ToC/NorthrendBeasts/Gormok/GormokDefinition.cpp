#include "ToCDefinitions.h"

#include "GormokBombs.h"
#include "GormokSnobolds.h"
#include "GormokTanks.h"
#include "NorthrendBeastsMultipliers.h"
#include "NorthrendBeastsTanks.h"
#include "NorthrendBeastsTargets.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"

using namespace ToCNorthrendBeasts;

namespace Family = RaidEncounterRules::Family;

namespace
{
bool CarriesSnoboldIn(Player* bot) { return GormokForCarrier(bot) != nullptr; }

void DefineGormok(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("gormok tank duty", When(&HasDuty<HOLD_GORMOK>), "gormok tank hold boss", BeastsTank(&HoldGormok),
              ACTION_RAID + 1);
    rows.Node("gormok swap tank duty", WhenOffPick(&GormokToSwapOnto), "gormok swap tank hold",
              AttackPick(&GormokToSwapOnto), ACTION_RAID + 1);
    rows.Node("gormok dps target", WhenOffPick(&DpsPickIn<BEASTS_STAGE_GORMOK>), "gormok dps target",
              AttackPick(&DpsPick), ACTION_RAID + 2);
    rows.Node("gormok snobolled", When(&CarriesSnoboldIn), "gormok bring snobold to melee",
              BeastsWalk(&BringSnoboldToMelee), ACTION_RAID + 3);
    rows.Node("gormok stomp range", When(&StompThreat), "gormok leave stomp range", BeastsWalk(&LeaveStompRange),
              ACTION_RAID + 3);
    rows.Node("gormok tank swap needed", When(&GormokToTaunt), "gormok tank swap taunt", BeastsTank(&TauntForSwap),
              ACTION_RAID + 5);
    rows.Node("gormok tank defensive", When(&NeedsImpaleDefensive), "gormok tank defensive",
              Press(&TankDefensive, "nb.defensive"), ACTION_RAID + 6);
    rows.Node("gormok impale reset", When(&ImpaleResetTarget), "gormok hand of protection", Do(&ResetImpale),
              ACTION_RAID + 5);
    rows.Node("gormok cancel hand of protection", When(&ProtectionToCancel), "gormok cancel hand of protection",
              Do(&CancelProtection), ACTION_EMERGENCY + 1);
    rows.Node("gormok fire bomb incoming", When(&BombDodgeDue), "gormok dodge fire bomb", BeastsWalk(&DodgeFireBomb),
              ACTION_EMERGENCY + 2);

    e.LiveMultiplier<NorthrendBeastsVeto>(Family::AnyMovement | Family::Spell, "gormok snobold carrier",
                                          &LeavesCarrierWalk, &CarriesSnoboldIn);
}
}

EncounterDefinition const& ToCGormokDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::NorthrendBeasts), ToCGate,
                                                "northrend-beasts", &DefineGormok);
    return definition;
}
