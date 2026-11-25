/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaGauntletState.h"

#include <list>
#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "ICCSindragosaGauntletStateWrite.h"
#include "ICCSindragosaGauntletTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
void ScanGauntlet(GauntletState& st, Creature* controller, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    for (std::vector<ObjectGuid>& tier : st.adds)
        tier.clear();
    st.blades.clear();

    static std::vector<uint32> const entries = {
        NPC_SG_GAUNTLET_SORCERESS, NPC_SG_GAUNTLET_WEBWEAVER, NPC_SG_GAUNTLET_CHAMPION,
        NPC_SG_GAUNTLET_WARRIOR,   NPC_SG_GAUNTLET_BROODLING, NPC_SG_GAUNTLET_FROSTBLADE};
    std::list<Creature*> found;
    controller->GetCreatureListWithEntryInGrid(found, entries, SCAN_RANGE);
    for (Creature* creature : found)
    {
        if (!creature->IsAlive())
            continue;

        if (creature->GetEntry() == NPC_SG_GAUNTLET_FROSTBLADE)
        {
            st.blades.push_back(creature->GetPosition());
            continue;
        }

        int const tier = GauntletTier(creature);
        if (tier >= 0)
            st.adds[tier].push_back(creature->GetGUID());
    }
}
}

void TickSgGauntletEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    if (!GauntletInProgress(bot))
    {
        if (gauntletStates.Find(bot->GetInstanceId()))
            gauntletStates.Reset(bot->GetInstanceId());
        return;
    }

    Creature* controller = GauntletController(bot);
    if (!controller || bot->GetExactDist2d(controller) > GAUNTLET_RANGE)
        return;

    ScanGauntlet(gauntletStates.For(bot->GetInstanceId()), controller, getMSTime());
}
}
