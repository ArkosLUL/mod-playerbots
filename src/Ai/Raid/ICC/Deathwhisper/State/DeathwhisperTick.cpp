/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperState.h"

#include <list>

#include "CellImpl.h"
#include "DeathwhisperBrake.h"
#include "DeathwhisperCleave.h"
#include "DeathwhisperDefensives.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHealers.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperStateWrite.h"
#include "DeathwhisperTanks.h"
#include "DynamicObject.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ICCSharedHelpers.h"
#include "Playerbots.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_SCAN_RANGE = 120.0f;
constexpr uint32 LDW_SCAN_MS = 200;

void HeroicBuffs(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (!sPlayerbotAIConfig.EnableICCBuffs || !IsHeroic(bot) || !boss->IsInCombat())
        return;

    if (!bot->HasAura(SPELL_NO_THREAT) && !PlayerbotAI::IsTank(bot) && botAI->HasAggro(boss))
    {
        bot->AddAura(SPELL_NO_THREAT, bot);
        IccNoteCheat(bot, "ldw.nothreat");
    }

    if (PlayerbotAI::IsMainTank(bot) && !bot->HasAura(SPELL_SPITEFULL_FURY) && boss->GetVictim() != bot)
    {
        bot->AddAura(SPELL_SPITEFULL_FURY, bot);
        IccNoteCheat(bot, "ldw.spitefulfury");
    }
}

void Scan(LdwState& state, Player* bot, Creature* boss)
{
    uint32 const now = getMSTime();
    if (state.scanMs && getMSTimeDiff(state.scanMs, now) < LDW_SCAN_MS)
        return;

    state.scanMs = now;
    state.adds.clear();
    state.shades.clear();
    state.deathAndDecay.clear();
    state.tanks.clear();

    for (Player* member : MembersOnMap(bot))
        if (IsTankPlayer(member))
            state.tanks.push_back(member->GetGUID());

    for (Creature* add : IccGetCreaturesByEntries(boss,
                                                  {NPC_LDW_CULT_FANATIC, NPC_LDW_DEFORMED_FANATIC,
                                                   NPC_LDW_REANIMATED_FANATIC, NPC_LDW_CULT_ADHERENT,
                                                   NPC_LDW_EMPOWERED_ADHERENT, NPC_LDW_REANIMATED_ADHERENT},
                                                  LDW_SCAN_RANGE))
        state.adds.push_back(add->GetGUID());

    for (Creature* shade : IccGetCreaturesByEntries(boss, {NPC_SHADE}, LDW_SCAN_RANGE))
        state.shades.push_back(shade->GetGUID());

    uint32 const dndId = sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_DEATH_AND_DECAY, boss);
    std::list<WorldObject*> objects;
    Acore::AllWorldObjectsInRange check(boss, LDW_SCAN_RANGE);
    Acore::WorldObjectListSearcher<Acore::AllWorldObjectsInRange> searcher(boss, objects, check,
                                                                           GRID_MAP_TYPE_MASK_DYNAMICOBJECT);
    Cell::VisitObjects(boss, searcher, LDW_SCAN_RANGE);
    for (WorldObject* object : objects)
        if (object->GetTypeId() == TYPEID_DYNAMICOBJECT && static_cast<DynamicObject*>(object)->GetSpellId() == dndId)
            state.deathAndDecay.emplace_back(object->GetPositionX(), object->GetPositionY(), object->GetPositionZ());
}
}

void LdwTick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = LdwBoss(botAI);
    if (!boss)
        return;

    LdwBarrierUp(bot, boss);
    HeroicBuffs(botAI, boss);

    LdwState& state = sLdwState.For(bot->GetInstanceId());
    LdwUpdateCcDuties(botAI, state);
    Scan(state, bot, boss);
    LdwUpdatePickup(bot, boss, state);
    LdwUpdateCleaveStand(botAI, state);
    LdwUpdateHealerStand(botAI, state);
    LdwUpdateMisdirect(botAI, boss, state);
    LdwUpdateBoltKicks(botAI, boss, state);
    UpdateBrake(bot, boss, state);
    CallHumanTanks(botAI, boss, state);
}

void LdwReset(PlayerbotAI* botAI) { sLdwState.Reset(botAI->GetBot()->GetInstanceId()); }
}
