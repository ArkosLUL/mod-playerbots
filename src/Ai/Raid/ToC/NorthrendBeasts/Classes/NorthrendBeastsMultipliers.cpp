#include "NorthrendBeastsMultipliers.h"

#include "AttackAction.h"
#include "HunterActions.h"
#include "IcehowlCommon.h"
#include "MovementActions.h"
#include "RaidEncounter.h"
#include "ReachTargetActions.h"
#include "RogueActions.h"
#include "ToCEncounterGate.h"

using namespace ToCNorthrendBeasts;

namespace Family = RaidEncounterRules::Family;

namespace
{
constexpr float ICEHOWL_LUST_HEALTH_PCT = 50.0f;
constexpr float ICEHOWL_BURST_HEALTH_PCT = 30.0f;

bool IsLooseMove(Player* bot, Action* action, RaidEncounterRules::FamilyMask spells,
                 bool (*spared)(std::string const&))
{
    RaidEncounterRules::FamilyMask const family = ClassifyAction(bot, action);
    return (family & spells) ||
           ((family & Family::AnyMovement) && !dynamic_cast<AttackAction*>(action) && !spared(action->getName()));
}

bool IsBeastsOrAoeMove(std::string const& name)
{
    ToCEncounter encounter = ToCEncounter::None;
    return name == "avoid aoe" || (ToCEncounterOfName(name, encounter) && encounter == ToCEncounter::NorthrendBeasts);
}

bool IsRunForLife(std::string const& name)
{
    return name == "icehowl clear charge path" || name == "northrend worms leave pool" ||
           name == "northrend worms reposition";
}
}

namespace ToCNorthrendBeasts
{
bool LeavesCarrierWalk(Player* bot, Action* action)
{
    return IsLooseMove(bot, action, Family::Blink | Family::Disengage, &IsBeastsOrAoeMove);
}

bool LeavesWormWalk(Player* bot, Action* action)
{
    return IsLooseMove(bot, action, Family::Charge | Family::Blink | Family::Disengage, &IsBeastsOrAoeMove);
}

bool LeavesChargeDodge(Player* bot, Action* action)
{
    return IsLooseMove(bot, action, Family::Charge | Family::Blink | Family::Disengage, &IsRunForLife);
}

bool MovesInFormation(Player* /*bot*/, Action* action)
{
    return dynamic_cast<CombatFormationMoveAction*>(action);
}

bool RunsIntoMelee(Player* /*bot*/, Action* action)
{
    return dynamic_cast<ReachMeleeAction*>(action) || dynamic_cast<CastReachTargetSpellAction*>(action);
}

bool RedirectsByClass(Player* /*bot*/, Action* action)
{
    return dynamic_cast<CastMisdirectionOnMainTankAction*>(action) ||
           dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action) ||
           dynamic_cast<CastTricksOfTheTradeAction*>(action);
}
}

RaidBurstWindow ToCNorthrendBeastsBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* icehowl = EngagedBeast(botAI->GetBot(), ICEHOWL);
    bool const staggered = IsIcehowlStaggered(icehowl);
    window.allowLust = icehowl && (staggered || icehowl->GetHealthPct() <= ICEHOWL_LUST_HEALTH_PCT);
    if (icehowl)
        window.allowAll = staggered || icehowl->GetHealthPct() <= ICEHOWL_BURST_HEALTH_PCT;
    return window;
}
