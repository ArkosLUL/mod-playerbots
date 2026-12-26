#include "ToCOpenerHelpers.h"

#include <array>

#include "ToCEncounterGate.h"

namespace TrialOfTheCrusaderHelpers
{

std::vector<uint32> const& ToCOpenerBosses(PlayerbotAI* botAI)
{
    static std::array<std::vector<uint32>, 6> const bosses = {{
        {},
        {static_cast<uint32>(ToCNpcs::NPC_GORMOK), static_cast<uint32>(ToCNpcs::NPC_ACIDMAW),
         static_cast<uint32>(ToCNpcs::NPC_DREADSCALE), static_cast<uint32>(ToCNpcs::NPC_ICEHOWL)},
        {static_cast<uint32>(ToCNpcs::NPC_JARAXXUS)},
        {},
        {static_cast<uint32>(ToCNpcs::NPC_FJOLA_LIGHTBANE), static_cast<uint32>(ToCNpcs::NPC_EYDIS_DARKBANE)},
        {static_cast<uint32>(ToCNpcs::NPC_ANUBARAK)},
    }};
    static_assert(static_cast<std::size_t>(ToCEncounter::Anubarak) == 5, "the list is by encounter");
    return bosses[static_cast<std::size_t>(ToCLiveEncounter(botAI))];
}

}
