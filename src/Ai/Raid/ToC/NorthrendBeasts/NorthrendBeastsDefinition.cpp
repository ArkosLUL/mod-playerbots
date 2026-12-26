#include "ToCDefinitions.h"

#include "JormungarsMoves.h"
#include "JormungarsTanks.h"
#include "NorthrendBeastsMultipliers.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"
#include "NorthrendBeastsTargets.h"
#include "ToCEncounterGate.h"

using namespace ToCNorthrendBeasts;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
template <uint32 Stage>
bool Fights(Player* bot)
{
    return GetBeastsStageMask(AiOf(bot)) & Stage;
}

bool HasDpsPick(Player* bot) { return DpsPick(bot); }

bool HasBeastToHold(Player* bot) { return DutyOf(bot) != NO_DUTY && BeastOf(bot, DutyOf(bot)); }

bool HoldsDutyBeast(Player* bot) { return ViewOf(bot).tank && DutyOfBeast(bot, bot->GetVictim()) != NO_DUTY; }

bool TauntsOutOfTurn(Player* bot, Action* action, RaidSplashCache&)
{
    if (!action || !EncounterHelpers::IsTauntAction(bot, action))
        return false;

    Unit* target = CurrentTargetOf(bot);
    BeastsTankDuty const duty = DutyOfBeast(bot, target);
    return duty != NO_DUTY && (HolderOf(bot, duty) != bot || IsWormSpewingAtOtherTank(bot, target));
}

void DefineNorthrendBeasts(EncounterBuilder& e)
{
    e.LiveMultiplier<NorthrendBeastsVeto>(Family::AnyMovement, "northrend beasts control tank movement multiplier",
                                          &MovesInFormation, &HoldsDutyBeast);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "northrend beasts taunt guard", &TauntsOutOfTurn);

    e.OwnTargeting("northrend beasts dps target guard", Role::Any, &Rule<&HasDpsPick>, Family::DpsAssist);
    e.OwnTargeting("northrend beasts tank target guard", Role::Any, &Rule<&HasBeastToHold>, Family::TankAssist);

    e.Block("northrend worms spot hold", Role::Any, &Rule<&IsWormSpotHeld>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow | Family::Flee |
                Family::RunAway | Family::MoveRandom | Family::Charge | Family::Blink | Family::Disengage,
            {"reach melee", "reach spell"});
    e.Block("northrend worms pool reach guard", Role::Any, &Rule<&WormReachCrossesPool>, 0,
            {"reach melee", "reach spell"});
    e.Block("northrend worms spew reach guard", Role::Any, &Rule<&WormReachIntoSpew>, Family::Charge,
            {"reach melee", "reach spell"});
    e.Block("northrend worms follow guard", Role::Any, &Rule<&Fights<BEASTS_STAGE_WORMS>>, Family::Follow);
    e.Block("northrend gormok hand of protection reserve", Role::Any, &Rule<&Fights<BEASTS_STAGE_GORMOK>>, 0,
            {"hand of protection on party"});

    e.Tick(&TickNorthrendBeasts);
}
}

EncounterDefinition const& ToCNorthrendBeastsDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::NorthrendBeasts), ToCGate,
                                                "northrend-beasts", &DefineNorthrendBeasts);
    return definition;
}
