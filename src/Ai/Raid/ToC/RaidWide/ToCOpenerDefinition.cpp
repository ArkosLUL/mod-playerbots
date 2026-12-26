#include "ToCDefinitions.h"

#include <functional>

#include "RaidOpener.h"
#include "RaidRows.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"
#include "ToCOpenerHelpers.h"

using namespace RaidRows;
using TrialOfTheCrusaderHelpers::TOC_OPENER;

namespace Family = RaidEncounterRules::Family;

namespace
{
template <class Made>
RowTrigger WhenOpening()
{
    return [](PlayerbotAI* botAI, std::string const& name) { return new Made(botAI, name, TOC_OPENER); };
}

template <class Made>
RowAction Opening()
{
    return MakeRow<Made>(std::cref(TOC_OPENER));
}

void DefineOpener(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("toc opener swing", WhenOpening<RaidOpenerSwingTrigger>(), "toc opener stop swing",
              Opening<RaidOpenerStopSwingAction>(), ACTION_RAID + 2);
    rows.Node("toc opener redirect", WhenOpening<RaidOpenerRedirectTrigger>(), "toc opener redirect",
              Opening<RaidOpenerRedirectAction>(), ACTION_RAID + 1);

    e.Multiplier<RaidOpenerHoldMultiplier>(Family::Spell | Family::Attack, "toc opener hold", std::cref(TOC_OPENER));
}
}

EncounterDefinition const& ToCOpenerDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::None), ToCRaidWideGate, nullptr,
                                                &DefineOpener);
    return definition;
}
