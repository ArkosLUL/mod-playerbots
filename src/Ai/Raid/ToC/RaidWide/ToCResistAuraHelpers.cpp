#include "ToCResistAuraHelpers.h"

#include <array>

#include "Anubarak.h"
#include "NorthrendBeasts.h"
#include "ToCEncounterGate.h"
#include "ToCStagingHelpers.h"

namespace TrialOfTheCrusaderHelpers
{
namespace
{
uint8 SchoolsOf(ToCStagingBoss arrival)
{
    constexpr std::array<uint8, 8> SCHOOLS = {0,
                                              RAID_RESIST_FIRE,
                                              RAID_RESIST_FIRE | RAID_RESIST_NATURE,
                                              RAID_RESIST_FROST,
                                              RAID_RESIST_FIRE | RAID_RESIST_NATURE,
                                              RAID_RESIST_FIRE,
                                              RAID_RESIST_FIRE | RAID_RESIST_SHADOW,
                                              RAID_RESIST_FROST};
    return SCHOOLS[static_cast<std::size_t>(arrival)];
}
}

bool ToCResistFireWantsMastery(PlayerbotAI* botAI)
{
    ToCEncounter const live = ToCLiveEncounter(botAI);
    if (live != ToCEncounter::None)
        return live == ToCEncounter::Jaraxxus || live == ToCEncounter::TwinValkyr;

    ToCStagingBoss const staged = GetToCStagedArrival(botAI);
    return staged == ToCStagingBoss::Jaraxxus || staged == ToCStagingBoss::Twins;
}

bool ToCResistFrostWantsMastery(PlayerbotAI* botAI)
{
    return ToCLiveEncounter(botAI) == ToCEncounter::Anubarak && AnubarakSwarmHealing(botAI);
}

uint8 ToCResistWantedSchools(PlayerbotAI* botAI, uint8 previous)
{
    switch (ToCLiveEncounter(botAI))
    {
        case ToCEncounter::NorthrendBeasts:
        {
            uint32 const stages = GetBeastsStageMask(botAI);
            uint8 schools = 0;
            if (stages & BEASTS_STAGE_GORMOK)
                schools |= SchoolsOf(ToCStagingBoss::Gormok);
            if (stages & BEASTS_STAGE_WORMS)
                schools |= SchoolsOf(ToCStagingBoss::Worms);
            if (stages & BEASTS_STAGE_ICEHOWL)
                schools |= SchoolsOf(ToCStagingBoss::Icehowl);

            return schools ? schools : previous;
        }
        case ToCEncounter::Jaraxxus:
            return SchoolsOf(ToCStagingBoss::Jaraxxus);
        case ToCEncounter::FactionChampions:
            return SchoolsOf(ToCStagingBoss::Champions);
        case ToCEncounter::TwinValkyr:
            return SchoolsOf(ToCStagingBoss::Twins);
        case ToCEncounter::Anubarak:
        {
            AnubarakPhase const phase = GetAnubarakPhase(botAI);
            bool const nature = phase == AnubarakPhase::Submerged || phase == AnubarakPhase::Swarm;
            return static_cast<uint8>(SchoolsOf(ToCStagingBoss::Anubarak) | (nature ? RAID_RESIST_NATURE : 0));
        }
        default:
            return SchoolsOf(GetToCStagedArrival(botAI));
    }
}

}
