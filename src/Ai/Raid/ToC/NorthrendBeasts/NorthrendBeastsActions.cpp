#include "NorthrendBeastsActions.h"

#include "NorthrendBeastsTargets.h"

using namespace TrialOfTheCrusaderHelpers;
using namespace ToCNorthrendBeasts;

bool NorthrendBeastsDpsTargetAction::Execute(Event /*event*/)
{
    return AttackDirect(GetBeastsDpsTarget(botAI).unit);
}
