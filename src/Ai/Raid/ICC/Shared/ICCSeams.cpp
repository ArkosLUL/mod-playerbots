/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSeams.h"

#include "BloodPrinces.h"
#include "BloodQueen.h"
#include "Deathwhisper.h"
#include "ICCDefinitions.h"
#include "Festergut.h"
#include "Gunship.h"
#include "LichKing.h"
#include "Marrowgar.h"
#include "Putricide.h"
#include "Saurfang.h"
#include "Sindragosa.h"
#include "Valithria.h"
#include "RaidEncounter.h"

namespace
{
std::vector<IccEncounterHooks> const& HookRows()
{
    static std::vector<IccEncounterHooks> const rows = {
        {&IccMarrowgarDefinition, &IccMarrowgar::GetLmBurstWindow, &IccMarrowgar::GetLmOpenerBosses,
         &IccMarrowgar::GetLmResistSchools, nullptr},
        {&IccDeathwhisperDefinition, &IccDeathwhisperBurstWindow, nullptr, &IccDeathwhisperResistSchools, nullptr,
         &IccDeathwhisperFrostWantsMastery},
        {&IccGunshipDefinition, &IccGunshipBurstWindow},
        {&IccSaurfangDefinition, &IccSaurfangBurstWindow, &GetDbsOpenerBosses, nullptr, nullptr},
        {&IccFestergutDefinition, nullptr, &GetFgOpenerBosses, &IccFestergutResistSchools, nullptr, nullptr,
         &IccFestergutShadowWantsMastery},
        {&IccPutricideDefinition, &IccPutricideBurstWindow, &GetPpOpenerBosses, &IccPutricideResistSchools, nullptr,
         nullptr, &IccPutricideShadowWantsMastery},
        {&IccBloodPrincesDefinition, &IccBloodPrincesBurstWindow, &GetBpcOpenerBosses, &IccBloodPrincesResistSchools,
         &IccBloodPrincesFireWantsMastery},
        {&IccBloodQueenDefinition, &IccBloodQueenBurstWindow, &GetBqlOpenerBosses, &IccBloodQueenResistSchools,
         nullptr},
        {&IccValithriaDefinition, nullptr, nullptr, &IccValithriaResistSchools, nullptr},
        {&IccSindragosaDrakesDefinition, nullptr, nullptr, &IccSindragosaDrakesResistSchools, nullptr},
        {&IccSindragosaDefinition, &IccSindragosaBurstWindow, &GetSgOpenerBosses, &IccSindragosaResistSchools,
         nullptr, &IccSindragosaFrostWantsMastery},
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

bool IccResistFrostWantsMastery(PlayerbotAI* botAI)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->frostWantsMastery && live->frostWantsMastery(botAI);
}

bool IccResistShadowWantsMastery(PlayerbotAI* botAI)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->shadowWantsMastery && live->shadowWantsMastery(botAI);
}

bool IccResistAuraWanted(PlayerbotAI* botAI)
{
    IccEncounterHooks const* live = IccLiveHooks(botAI);
    return live && live->resistSchools;
}
