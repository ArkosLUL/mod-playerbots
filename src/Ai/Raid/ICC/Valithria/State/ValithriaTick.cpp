/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaState.h"

#include <list>
#include <string>
#include <unordered_map>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaControl.h"
#include "ValithriaDream.h"
#include "ValithriaHealers.h"
#include "ValithriaKite.h"
#include "ValithriaSides.h"
#include "ValithriaStateWrite.h"
#include "ValithriaTanks.h"

namespace IccValithria
{
namespace
{
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_MS = 500;
constexpr uint32 HEALTH_STEP = 5;

constexpr uint32 ADD_ENTRIES[] = {NPC_BLAZING_SKELETON, NPC_RISEN_ARCHMAGE, NPC_ROT_WORM,
                                  NPC_SUPPRESSER,       NPC_BLISTERING_ZOMBIE, NPC_GLUTTONOUS_ABOMINATION};

void Scan(VdState& st, Creature* valithria, uint32 now)
{
    st.adds.clear();
    st.zombies.clear();
    st.abominations.clear();
    st.suppressers.clear();
    for (uint32 entry : ADD_ENTRIES)
    {
        std::list<Creature*> found;
        valithria->GetCreatureListWithEntryInGrid(found, entry, SCAN_RANGE);
        for (Creature* add : found)
        {
            if (!add->IsAlive() || !add->IsInCombat())
                continue;

            if (entry == NPC_BLISTERING_ZOMBIE)
                st.zombies.push_back(add->GetGUID());
            if (add->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
                continue;

            st.adds.push_back(add->GetGUID());
            if (entry == NPC_GLUTTONOUS_ABOMINATION)
                st.abominations.push_back(add->GetGUID());
            else if (entry == NPC_SUPPRESSER)
                st.suppressers.push_back(add->GetGUID());
        }
    }

    std::unordered_map<ObjectGuid, Column> columns;
    std::list<Creature*> found;
    valithria->GetCreatureListWithEntryInGrid(found, NPC_COLUMN_OF_FROST, SCAN_RANGE);
    for (Creature* column : found)
    {
        if (!column->IsAlive())
            continue;

        auto const seen = st.columns.find(column->GetGUID());
        Column& kept = columns[column->GetGUID()];
        kept.pos = column->GetPosition();
        kept.seenMs = seen != st.columns.end() ? seen->second.seenMs : now;
        if (seen == st.columns.end() && RaidObs::Active())
            RaidObs::NoteHazardCircle(valithria->GetMap(),
                                      sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_COLUMN_OF_FROST, valithria),
                                      kept.pos, COLUMN_RADIUS, COLUMN_LIVE_MS);
    }
    st.columns.swap(columns);

    st.voids.clear();
    found.clear();
    valithria->GetCreatureListWithEntryInGrid(found, NPC_MANA_VOID, SCAN_RANGE);
    for (Creature* manaVoid : found)
        if (manaVoid->IsAlive() && manaVoid->HasAura(SPELL_VD_MANA_VOID_BURN))
            st.voids.push_back(manaVoid->GetPosition());

    st.preEffects.clear();
    st.portals.clear();
    for (uint32 entry : {NPC_DREAM_PORTAL_PRE_EFFECT, NPC_NIGHTMARE_PORTAL_PRE_EFFECT, NPC_DREAM_PORTAL,
                         NPC_NIGHTMARE_PORTAL})
    {
        found.clear();
        valithria->GetCreatureListWithEntryInGrid(found, entry, SCAN_RANGE);
        for (Creature* portal : found)
        {
            if (!portal->IsAlive())
                continue;

            if (entry == NPC_DREAM_PORTAL || entry == NPC_NIGHTMARE_PORTAL)
                st.portals.push_back(portal->GetGUID());
            else if (portal->HasAura(SPELL_VD_DREAM_PORTAL_VISUAL_PRE) ||
                     portal->HasAura(SPELL_VD_NIGHTMARE_PORTAL_VISUAL_PRE))
                st.preEffects.push_back(portal->GetGUID());
        }
    }

    st.clouds.clear();
    InstanceScript* instance = valithria->GetInstanceScript();
    Creature* trigger = instance ? ObjectAccessor::GetCreature(*valithria,
                                                                instance->GetGuidData(VD_DATA_COMBAT_TRIGGER_GUID))
                                 : nullptr;
    if (!trigger)
        return;

    for (uint32 entry : {NPC_DREAM_CLOUD, NPC_NIGHTMARE_CLOUD})
    {
        found.clear();
        trigger->GetCreatureListWithEntryInGrid(found, entry, SCAN_RANGE);
        for (Creature* cloud : found)
            if (cloud->IsAlive())
                st.clouds.push_back(cloud->GetGUID());
    }
}
}

bool IsVdRtiUnchecked(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    std::unordered_set<ObjectGuid> const* checked =
        bot->GetInstanceId() ? vdRtiChecked.Find(bot->GetInstanceId()) : nullptr;
    return !checked || !checked->count(bot->GetGUID());
}

void TickVdEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    if (vdRtiChecked.For(bot->GetInstanceId()).insert(bot->GetGUID()).second)
    {
        Value<std::string>* rti = botAI->GetAiObjectContext()->GetValue<std::string>("rti");
        if (rti->Get() == "cross")
            rti->Set("skull");
    }

    if (!InProgress(bot))
        return;

    Creature* valithria = GetVdValithria(botAI);
    if (!valithria)
        return;

    VdState& st = vdStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!st.scanned || getMSTimeDiff(st.scanMs, now) >= SCAN_MS)
    {
        st.scanned = true;
        st.scanMs = now;
        st.health = static_cast<uint8>(static_cast<uint32>(valithria->GetHealthPct()) / HEALTH_STEP * HEALTH_STEP);
        Scan(st, valithria, now);
        LatchAddSides(st, bot, valithria);
        std::vector<Player*> const members = MembersOnMap(bot);
        LatchPortalSkip(st, valithria);
        WatchAbominations(st, bot, members, now);
        WatchWorms(st, bot, now);
        UpdatePillarTanks(st, valithria, members);
        CoverBursts(st, bot, members);
        AssignSnares(st, bot, valithria, members);
        UpdateKites(st, valithria, members);
        AssignNovas(st, bot, valithria, members);
        AssignTraps(st, bot, valithria, members);
        UpdateDream(st, bot, members, now);
        NoteDreamExits(st, members, now);
        AssignKicks(st, bot, members);
        AssignBurstKicks(st, bot, members);
        AssignFreedom(st, members);
        AssignDistracts(st, bot, members);
        CallHumanTank(st, bot, members, now);

        if (!st.dutiesRan || getMSTimeDiff(st.dutyMs, now) >= DUTY_MS)
        {
            st.dutiesRan = true;
            st.dutyMs = now;
            AssignHealers(st, members);
            AssignSides(st, members);
            AssignAbominations(st, bot, members);
            AssignPortals(st, bot, members);
            AssignPet(st, members);
        }
    }

    UpdateStand(st, bot);
    NoteWave(st, bot);
}

void ResetVdEncounter(PlayerbotAI* botAI)
{
    ReleaseVdPets(botAI->GetBot());
    vdStates.Reset(botAI->GetBot()->GetInstanceId());
}
}
