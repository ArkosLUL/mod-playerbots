/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletState.h"

#include "Creature.h"
#include "ICCData.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidEncounter.h"
#include "SvalnaGauntletStateWrite.h"
#include "Timer.h"

namespace IccSvalna
{
RaidInstanceState<GauntletState> gauntletStates;

Creature* GauntletLiveUnit(PlayerbotAI* botAI)
{
    return UnitGateLiveUnit<NPC_SS_BATTLE_MAIDEN, NPC_SS_DEATHBRINGER, NPC_SS_FROSTBINDER, NPC_SS_HUNTRESS,
                            NPC_SS_WARLORD, NPC_SS_CORRUPTED_YMIRJAR, NPC_SS_WARHAWK>(botAI);
}

GauntletState const* LiveGauntlet(PlayerbotAI* botAI)
{
    if (!IsSsGauntletLive(botAI))
        return nullptr;

    GauntletState const* st = gauntletStates.Find(botAI->GetBot()->GetInstanceId());
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}

bool IsSsGauntletLive(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->IsAlive() && bot->GetMapId() == ICC_MAP_ID && GauntletLiveUnit(botAI);
}
}
