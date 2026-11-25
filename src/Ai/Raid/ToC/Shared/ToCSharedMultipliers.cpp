#include "ToCSharedMultipliers.h"
#include "ToCEncounterGate.h"
#include "AnubarakMultipliers.h"
#include "FactionChampionsMultipliers.h"
#include "JaraxxusMultipliers.h"
#include "NorthrendBeastsMultipliers.h"
#include "TwinValkyrMultipliers.h"

RaidBurstWindow ToCLiveBurstWindow(PlayerbotAI* botAI)
{
    switch (ToCLiveEncounter(botAI))
    {
        case ToCEncounter::NorthrendBeasts:
            return ToCNorthrendBeastsBurstWindow(botAI);
        case ToCEncounter::Jaraxxus:
            return ToCJaraxxusBurstWindow(botAI);
        case ToCEncounter::FactionChampions:
            return ToCFactionChampionsBurstWindow(botAI);
        case ToCEncounter::TwinValkyr:
            return ToCTwinValkyrBurstWindow(botAI);
        case ToCEncounter::Anubarak:
            return ToCAnubarakBurstWindow(botAI);
        case ToCEncounter::None:
            break;
    }

    return {};
}
