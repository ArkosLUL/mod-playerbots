#include "ToCStagingTriggers.h"

#include "Playerbots.h"
#include "ToCStagingHelpers.h"

using namespace TrialOfTheCrusaderHelpers;

bool ToCStagingStandTrigger::IsActive()
{
    ToCStagingRead const read = GetToCStagingRead(botAI);
    return read.held && read.walk;
}
