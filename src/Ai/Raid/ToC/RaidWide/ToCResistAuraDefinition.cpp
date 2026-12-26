#include "ToCDefinitions.h"

#include <functional>

#include "PlayerbotAI.h"
#include "RaidResistAura.h"
#include "RaidRows.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"
#include "ToCResistAuraHelpers.h"

using namespace RaidRows;
using namespace TrialOfTheCrusaderHelpers;

namespace Role = RaidEncounterRules::Role;

namespace
{
bool PaladinHolds(PlayerbotAI* botAI) { return IsRaidResistPaladinHolding(botAI, TOC_RESIST_AURA); }
bool HunterHolds(PlayerbotAI* botAI) { return IsRaidResistHunterHolding(botAI, TOC_RESIST_AURA); }

RowTrigger AuraDue()
{
    return [](PlayerbotAI* botAI, std::string const& name)
    { return new RaidResistAuraTrigger(botAI, name, TOC_RESIST_AURA); };
}

RowAction RaiseAura() { return MakeRow<RaidRaiseResistAuraAction>(std::cref(TOC_RESIST_AURA)); }

void DefineResistAura(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("toc resistance aura", AuraDue(), "toc raise resistance aura", RaiseAura(), ACTION_RAID + 1);

    e.Block("toc resistance aura hold", Role::Any, PaladinHolds, 0,
            {"devotion aura", "retribution aura", "concentration aura", "crusader aura", "sanctity aura",
             "fire resistance aura", "frost resistance aura", "shadow resistance aura"});

    e.Block("toc nature aspect hold", Role::Any, HunterHolds, 0,
            {"aspect of the viper", "aspect of the dragonhawk", "aspect of the hawk", "aspect of the monkey",
             "aspect of the cheetah", "aspect of the pack"});
}
}

EncounterDefinition const& ToCResistAuraDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::None), ToCRaidWideGate, nullptr,
                                                &DefineResistAura);
    return definition;
}
