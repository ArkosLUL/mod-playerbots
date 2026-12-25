#include "ToCDefinitions.h"

#include "IcehowlBreath.h"
#include "IcehowlCharge.h"
#include "IcehowlDaze.h"
#include "NorthrendBeastsMultipliers.h"
#include "NorthrendBeastsTanks.h"
#include "NorthrendBeastsTargets.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"

using namespace ToCNorthrendBeasts;

namespace Family = RaidEncounterRules::Family;

namespace
{
void DefineIcehowl(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("icehowl tank duty", When(&HasDuty<HOLD_ICEHOWL>), "icehowl tank hold boss", BeastsTank(&HoldIcehowl),
              ACTION_RAID + 1);
    rows.Node("icehowl charge incoming", When(&ChargeDodgeDue), "icehowl clear charge path", Walk(&ClearChargePath),
              ACTION_EMERGENCY + 8);
    rows.Node("icehowl frothing rage", When(&HoldsRagingIcehowl), "icehowl tank defensive",
              Press(&TankDefensive, "nb.defensive"), ACTION_RAID + 6);
    rows.Node("icehowl daze nitro", When(&DazeNitroDue), "icehowl daze nitro", Do(&RunDazeNitro), ACTION_RAID + 3);
    rows.Node("icehowl daze burst", When(&DazeBurstOpen), "icehowl daze burst", Do(&PressDazeBurst), ACTION_RAID + 4);
    rows.Node("icehowl daze lust", When(&DazeLust), "icehowl daze lust", Do(&CastDazeLust), ACTION_EMERGENCY + 1);
    rows.Node("icehowl dps target", WhenOffPick(&DpsPickIn<BEASTS_STAGE_ICEHOWL>), "icehowl dps target",
              AttackPick(&DpsPick), ACTION_RAID + 2);
    rows.Node("icehowl breath spread", When(&BreathWalkDue), "icehowl move to breath stand",
              BeastsWalk(&MoveToBreathStand), ACTION_RAID + 2);

    e.LiveMultiplier<NorthrendBeastsVeto>(Family::AnyMovement | Family::Spell, "icehowl charge guard",
                                          &LeavesChargeDodge, &ChargeCycleActive);
    e.LiveMultiplier<NorthrendBeastsVeto>(Family::AnyMovement, "icehowl breath spread guard", &MovesInFormation,
                                          &HasBreathSlot);
}
}

EncounterDefinition const& ToCIcehowlDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::NorthrendBeasts), ToCGate,
                                                "northrend-beasts", &DefineIcehowl);
    return definition;
}
