#include "FactionChampionsDefenceMultipliers.h"

#include "FactionChampionsDefenceDispels.h"
#include "FactionChampionsDefenceGrip.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsDefenceTargets.h"
#include "FactionChampionsTargets.h"
#include "GenericSpellActions.h"
#include "MageActions.h"
#include "MovementActions.h"
#include "PaladinActions.h"
#include "PetsAction.h"
#include "ReachTargetActions.h"
#include "ShamanActions.h"
#include "SpellInfo.h"

namespace ToCFactionChampionsFight
{
namespace
{
enum HoldingSpellKinds : uint8
{
    PET_TOGGLE = 1,
    ANY_CAST
};
}

uint8 HoldingSpellKind(Action* action)
{
    if (dynamic_cast<TogglePetSpellAutoCastAction*>(action))
        return PET_TOGGLE;

    return dynamic_cast<CastSpellAction*>(action) ? ANY_CAST : 0;
}

bool BreaksTheGrip(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash)
{
    FactionChampionsDefenceState const* state = DefenceOf(bot);
    if (!state || state->guarded.empty() || kind == PET_TOGGLE)
        return state && !state->guarded.empty();

    SpellInfo const* info = SpellOf(bot, action, splash);
    if (!info || !SpellHolds(info->Id))
        return false;

    if (info->IsAffectingArea() || info->IsTargetingArea() || info->IsPositive())
        return true;

    Unit* target = action->GetTarget();
    return target && Guarded(*state, target);
}

uint8 MeleeStepKind(Action* action)
{
    return dynamic_cast<ReachMeleeAction*>(action) || dynamic_cast<SetBehindTargetAction*>(action);
}

bool StepsIntoAoe(Player* bot, Action* /*action*/, uint8 /*kind*/, RaidSplashCache& /*splash*/)
{
    return ReachesIntoAoe(bot);
}

uint8 FocusSwitchKind(Action* action) { return action->getName() == "faction champions focus priority"; }

bool LeavesPhysicalPick(Player* bot, Action* /*action*/, uint8 /*kind*/, RaidSplashCache& /*splash*/)
{
    return PhysicalPick(bot);
}

uint8 MagicDispelKind(Action* action)
{
    if (!dynamic_cast<CastCureSpellAction*>(action) && !dynamic_cast<CurePartyMemberAction*>(action))
        return 0;

    std::string const spell = dynamic_cast<CastSpellAction*>(action)->getSpell();
    return spell == "dispel magic" || spell == "cleanse";
}

bool DispelBackfires(Player* /*bot*/, Action* action, uint8 /*kind*/, RaidSplashCache& /*splash*/)
{
    return CarriesUnstableAffliction(action->GetTarget());
}

uint8 ClassPurgeKind(Action* action)
{
    return dynamic_cast<CastPurgeAction*>(action) || dynamic_cast<CastSpellstealAction*>(action);
}

bool PurgesChampion(Player* /*bot*/, Action* action, uint8 /*kind*/, RaidSplashCache& /*splash*/)
{
    return IsChampion(action->GetTarget());
}

uint8 ClassHammerKind(Action* action) { return dynamic_cast<CastHammerOfJusticeSnareAction*>(action) != nullptr; }

bool HammersIced(Player* bot, Action* action, uint8 /*kind*/, RaidSplashCache& /*splash*/)
{
    return ChampionIs(bot, action->GetTarget(), &Champion::iced);
}
}
