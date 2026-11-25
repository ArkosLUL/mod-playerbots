/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSeams.h"

#include "ICCBloodPrinces.h"
#include "ICCBloodQueen.h"
#include "ICCDeathwhisper.h"
#include "ICCDefinitions.h"
#include "ICCFestergut.h"
#include "ICCLichKing.h"
#include "ICCMarrowgar.h"
#include "ICCPutricide.h"
#include "ICCSaurfang.h"
#include "ICCSindragosa.h"
#include "ICCValithria.h"
#include "RaidEncounter.h"

namespace
{
std::vector<IccEncounterHooks> const& HookRows()
{
    static std::vector<IccEncounterHooks> const rows = {
        {&IccMarrowgarDefinition, nullptr, &IccMarrowgar::GetLmOpenerBosses, nullptr, nullptr},
        {&IccDeathwhisperDefinition, &IccDeathwhisperBurstWindow},
        {&IccSaurfangDefinition, &IccSaurfangBurstWindow, &GetDbsOpenerBosses, nullptr, nullptr},
        {&IccFestergutDefinition, nullptr, nullptr, &IccFestergutResistSchools, nullptr},
        {&IccPutricideDefinition, &IccPutricideBurstWindow, &GetPpOpenerBosses, &IccPutricideResistSchools, nullptr},
        {&IccBloodPrincesDefinition, &IccBloodPrincesBurstWindow, &GetBpcOpenerBosses, &IccBloodPrincesResistSchools,
         nullptr},
        {&IccBloodQueenDefinition, &IccBloodQueenBurstWindow, &GetBqlOpenerBosses, &IccBloodQueenResistSchools,
         nullptr},
        {&IccValithriaDefinition, nullptr, nullptr, &IccValithriaResistSchools, nullptr},
        {&IccSindragosaDrakesDefinition, nullptr, nullptr, &IccSindragosaDrakesResistSchools, nullptr},
        {&IccSindragosaDefinition, &IccSindragosaBurstWindow, &GetSgOpenerBosses, &IccSindragosaResistSchools,
         nullptr},
        {&IccLichKingDefinition, &IccLichKingBurstWindow, &GetLkOpenerBosses, &IccLichKingResistSchools, nullptr},
    };
    return rows;
}
}

IccEncounterHooks const* IccLiveHooks(PlayerbotAI* botAI)
{
    for (IccEncounterHooks const& row : HookRows())
        if (row.definition().Live(botAI))
            return &row;

    return nullptr;
}

RaidBurstWindow IccLiveBurstWindow(PlayerbotAI* botAI)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->burstWindow ? live->burstWindow(botAI) : RaidBurstWindow();
}

std::vector<uint32> const& IccOpenerBosses(PlayerbotAI* botAI)
{
    static std::vector<uint32> const none;
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->openerBosses ? live->openerBosses(botAI) : none;
}

uint8 IccResistWantedSchools(PlayerbotAI* botAI, uint8 previous)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->resistSchools ? live->resistSchools(botAI, previous) : 0;
}

bool IccResistFireWantsMastery(PlayerbotAI* botAI)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->fireWantsMastery && live->fireWantsMastery(botAI);
}

bool IccResistAuraWanted(PlayerbotAI* botAI)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->resistSchools;
}
