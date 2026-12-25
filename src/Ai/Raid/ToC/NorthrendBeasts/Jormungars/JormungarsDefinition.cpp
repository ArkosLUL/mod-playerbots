#include "ToCDefinitions.h"

#include "JormungarsMoves.h"
#include "JormungarsPools.h"
#include "JormungarsTanks.h"
#include "JormungarsThreat.h"
#include "JormungarsToxin.h"
#include "NorthrendBeastsMultipliers.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"
#include "NorthrendBeastsTargets.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"

using namespace ToCNorthrendBeasts;

namespace Family = RaidEncounterRules::Family;

namespace
{
bool FightsWorms(Player* bot) { return GetBeastsStageMask(AiOf(bot)) & BEASTS_STAGE_WORMS; }

bool WormsRedirectHere(Player* bot)
{
    return (bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE) && FightsWorms(bot);
}

void DefineJormungars(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("northrend worms mobile tank duty", When(&HasDuty<HOLD_MOBILE_WORM>),
              "northrend worms tank hold mobile worm", BeastsTank(&HoldMobileWorm), ACTION_RAID + 1);
    rows.Node("northrend worms stationary tank duty", When(&HasDuty<HOLD_STATIONARY_WORM>),
              "northrend worms tank hold stationary worm", BeastsTank(&HoldStationaryWorm), ACTION_RAID + 1);
    rows.Node("northrend worms redirect threat", When(&RedirectTank), "northrend worms redirect threat",
              Redirect(&RedirectTank, &RedirectDump), ACTION_RAID + 1);
    rows.Node("northrend worms dps target", WhenOffPick(&DpsPickIn<BEASTS_STAGE_WORMS>), "northrend worms dps target",
              AttackPick(&DpsPick), ACTION_RAID + 2);
    rows.Node("northrend worms misplaced", When(&IsWormMisplaced), "northrend worms reposition",
              Walk(&RepositionForWorms), ACTION_EMERGENCY + 6);
    rows.Node("northrend worms pool after worms", When(&InSlimePoolWithoutWorms), "northrend worms leave pool",
              Walk(&LeaveSlimePool), ACTION_EMERGENCY + 6);
    rows.Node("northrend worms toxin stuck", When(&ToxinPurgeDue), "northrend worms purge toxin", Do(&PurgeToxin),
              ACTION_EMERGENCY + 5);
    rows.Node("northrend worms toxin carrier hurt", When(&ToxinCarrierHurt), "northrend worms heal toxin carrier",
              Do(&HealToxinCarrier), ACTION_RAID + 3);

    e.LiveMultiplier<NorthrendBeastsVeto>(Family::AnyMovement | Family::Spell, "northrend worms move guard",
                                          &LeavesWormWalk, &IsWormWalkInFlight);
    e.LiveMultiplier<NorthrendBeastsVeto>(Family::AnyMovement | Family::Spell, "northrend worms bile reach guard",
                                          &RunsIntoMelee, &IsBileCarrierHeldOut);
    e.LiveMultiplier<NorthrendBeastsVeto>(Family::Spell, "northrend worms redirect guard", &RedirectsByClass,
                                          &WormsRedirectHere);
    e.LiveMultiplier<RaidVeto>(Family::Spell | Family::Melee, "northrend worms threat brake", &BrakesWormThreat);
}
}

EncounterDefinition const& ToCJormungarsDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::NorthrendBeasts), ToCGate,
                                                "northrend-beasts", &DefineJormungars);
    return definition;
}
