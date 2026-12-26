#include "ToCDefinitions.h"

#include <algorithm>
#include <string_view>

#include "EncounterHelpers.h"
#include "HunterActions.h"
#include "RaidOpener.h"
#include "RogueActions.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"
#include "ToCSharedMultipliers.h"
#include "TwinValkyrCamp.h"
#include "TwinValkyrCasts.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrLust.h"
#include "TwinValkyrOrbs.h"
#include "TwinValkyrSoak.h"
#include "TwinValkyrState.h"
#include "TwinValkyrTanks.h"
#include "TwinValkyrTargets.h"
#include "TwinValkyrVortex.h"

using namespace ToCTwinValkyr;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
constexpr std::array<std::string_view, 7> SHIELD_BLOCKED_INTERRUPTS = {
    "kick", "pummel", "shield bash", "counterspell", "wind shear", "mind freeze", "spell lock"};
constexpr std::array<std::string_view, 5> REFUSED_INTERRUPTS = {"silencing shot", "strangulate", "silence",
                                                                "hammer of justice", "bash"};

enum class InterruptKind : uint8
{
    None,
    Kick,
    Refused
};

InterruptKind InterruptKindOf(Action* action)
{
    std::string const name = action->getName();
    auto const named = [&name](std::string_view spell)
    { return name.starts_with(spell) && (name.size() == spell.size() || name.compare(spell.size(), 4, " on ") == 0); };
    if (std::ranges::any_of(SHIELD_BLOCKED_INTERRUPTS, named))
        return InterruptKind::Kick;

    return std::ranges::any_of(REFUSED_INTERRUPTS, named) ? InterruptKind::Refused : InterruptKind::None;
}

Unit* TwinTargetOf(Player* bot, Action* action)
{
    for (Unit* target : {action->GetTarget(), CurrentTargetOf(bot)})
        if (TwinColourOf(target) != TwinColour::None)
            return target;

    return nullptr;
}

bool LeavesTwin(Player* bot, Action* action, RaidSplashCache&)
{
    Unit* victim = bot->GetVictim();
    return dynamic_cast<CombatFormationMoveAction*>(action) && victim && IsTwinTank(bot, victim);
}

bool TauntsOffOwner(Player* bot, Action* action, RaidSplashCache&)
{
    if (!action || !EncounterHelpers::IsTauntAction(bot, action))
        return false;

    Player* owner = GetTwinTank(bot, TwinTargetOf(bot, action));
    return owner && owner != bot;
}

bool WastesInterrupt(Player* bot, Action* action, InterruptKind kind)
{
    if (kind == InterruptKind::Kick)
        return TwinOf(bot, FightOf(bot).shield);

    return kind == InterruptKind::Refused && TwinTargetOf(bot, action);
}

bool RedirectsByClass(Player* bot, Action* action, RaidSplashCache&)
{
    uint8 const playerClass = bot->getClass();
    return (playerClass == CLASS_HUNTER || playerClass == CLASS_ROGUE) &&
           (dynamic_cast<CastMisdirectionOnMainTankAction*>(action) ||
            dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action) ||
            dynamic_cast<CastTricksOfTheTradeAction*>(action) || dynamic_cast<RaidOpenerRedirectAction*>(action));
}

template <bool Vortex>
bool Take(RaidWalkAction& walk, Player* bot)
{
    return TakeEssence(walk, bot, Vortex);
}

bool HasDpsPick(Player* bot) { return DpsPick(bot); }

void DefineTwinValkyr(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("twin valkyr pact interrupt duty", When(&InterruptsPact), "twin valkyr interrupt pact",
              Do(&InterruptPact), ACTION_EMERGENCY + 8);
    rows.Node("twin valkyr vortex requires essence", When(&NeedsEssence<true>), "twin valkyr swap essence for vortex",
              Walk(&Take<true>), ACTION_EMERGENCY + 7);
    rows.Node("twin valkyr orb cover due", When(&OrbCoverSpell), "twin valkyr cast orb cover", Do(&CastOrbCover),
              ACTION_EMERGENCY + 5);
    rows.Node("twin valkyr vortex defensive", When(&VortexDefensive), "twin valkyr cast vortex defensive",
              Do(&CastVortexDefensive), ACTION_EMERGENCY + 4);
    rows.Node("twin valkyr orb incoming", When(&OrbIncoming), "twin valkyr dodge orb", Walk(&DodgeOrb),
              ACTION_EMERGENCY + 3);
    rows.Node("twin valkyr soak orb due", When(&SoakWalk), "twin valkyr soak orb", Walk(&SoakOrb),
              ACTION_EMERGENCY + 2);
    rows.Node("twin valkyr next portal due", When(&NextPortalDue), "twin valkyr walk to next portal",
              Walk(&WalkToNextPortal), ACTION_EMERGENCY + 1);
    rows.Node("twin valkyr needs camp essence", When(&NeedsEssence<false>), "twin valkyr take camp essence",
              Walk(&Take<false>), ACTION_RAID + 5);
    rows.Node("twin valkyr engaged by main tank", When(&HoldsFjola), "twin valkyr main tank hold light twin",
              TwinTank(&HoldFjola), ACTION_RAID + 4);
    rows.Node("twin valkyr darkbane needs assist tank", When(&HoldsEydis), "twin valkyr assist tank hold dark twin",
              TwinTank(&HoldEydis), ACTION_RAID + 3);
    rows.Node("twin valkyr redirect threat", When(&RedirectsThreat), "twin valkyr redirect threat",
              Redirect(&RedirectTank, &DpsTargetOf), ACTION_RAID + 2);
    rows.Node("twin valkyr camp stand", When(&StandWalkDue), "twin valkyr move to camp stand", Walk(&WalkToStand),
              ACTION_RAID + 1);
    rows.Node("twin valkyr dps target", WhenOffPick(&DpsPick), "twin valkyr focus twin", AttackPick(&DpsPick),
              ACTION_RAID);

    e.LiveMultiplier<RaidVeto>(Family::AnyMovement, "twin valkyr control tank movement multiplier", &LeavesTwin);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "twin valkyr taunt guard multiplier", &TauntsOffOwner);
    e.LiveMultiplier<ToCFactVeto<InterruptKind>>(Family::AnyAction, "twin valkyr interrupt hold multiplier",
                                                 &InterruptKindOf, &WastesInterrupt);
    e.LiveMultiplier<RaidVeto>(Family::AnyMovement | Family::Spell, "twin valkyr redirect guard multiplier",
                               &RedirectsByClass);

    e.OwnTargeting("twin valkyr dps target guard", Role::Any, &Rule<&HasDpsPick>, Family::DpsAssist);
    e.OwnTargeting("twin valkyr tank target guard", Role::Any, &Rule<&HoldsEitherTwin>, Family::TankAssist);

    e.Block("twin valkyr camp hold", Role::Any, &Rule<&HoldsCamp>,
            Family::Reach | Family::ReachHeal | Family::SetBehind | Family::RearFlank | Family::CombatFormationMove |
                Family::Follow | Family::Flee | Family::RunAway | Family::MoveRandom | Family::Charge | Family::Blink |
                Family::Disengage);

    e.Block("twin valkyr power infusion hold", Role::Heal, &Rule<&HoldsBurst>, 0,
            {"power infusion", "power infusion on party"});

    e.Block("twin valkyr orb cover hold", Role::Any, &Rule<&SavesOrbCover>, 0, {"aura mastery", "divine sacrifice"});

    e.Tick(&TickTwinValkyr);
}
}

EncounterDefinition const& ToCTwinValkyrDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::TwinValkyr), ToCGate,
                                                "val-kyr-twins", &DefineTwinValkyr);
    return definition;
}
