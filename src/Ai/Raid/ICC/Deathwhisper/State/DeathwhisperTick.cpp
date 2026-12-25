/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperState.h"

#include <algorithm>
#include <list>

#include "CellImpl.h"
#include "DeathwhisperBrake.h"
#include "DeathwhisperCleave.h"
#include "DeathwhisperDefensives.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperHealers.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperPurge.h"
#include "DeathwhisperSalvation.h"
#include "DeathwhisperShadeEscape.h"
#include "DeathwhisperStateWrite.h"
#include "DeathwhisperStuns.h"
#include "DeathwhisperTanks.h"
#include "DeathwhisperWaves.h"
#include "DynamicObject.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ICCSharedHelpers.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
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

void CountWave(LdwState& state, Creature* add, uint32 now)
{
    if (!state.addsSeen.emplace(add->GetGUID(), now).second)
        return;

    if (!state.waveMs || getMSTimeDiff(state.waveMs, now) > LDW_WAVE_GAP_MS)
        ++state.waves;

    state.waveMs = now;
}

bool AnyAddUp(LdwState const& state, Player* bot)
{
    return std::any_of(state.adds.begin(), state.adds.end(),
                       [bot](ObjectGuid guid)
                       {
                           Creature* add = ObjectAccessor::GetCreature(*bot, guid);
                           return add && add->IsAlive() && add->IsInCombat();
                       });
}

bool DominateDue(LdwState const& state, Player* bot, uint32 now)
{
    if (!state.pullMs || (!IsHeroic(bot) && !IsRaid25Man(bot)))
        return false;

    uint32 const earliest = state.dominateMs ? state.dominateMs + LDW_DOMINATE_MIN_MS : state.pullMs + LDW_DOMINATE_FIRST_MS;
    uint32 const latest = state.dominateMs ? state.dominateMs + LDW_DOMINATE_MAX_MS : state.pullMs + LDW_DOMINATE_FIRST_MS;
    return static_cast<int32>(now - earliest) >= -LDW_DOMINATE_LEAD_MS &&
           static_cast<int32>(now - latest) <= LDW_DOMINATE_LATE_MS;
}

bool PushBeatsNextWave(LdwState const& state, float manaPct, uint32 waveMs, uint32 now)
{
    if (!state.waveMs || state.pushDrain <= 0.0f)
        return false;

    int32 const due = static_cast<int32>(state.waveMs + waveMs - now);
    int32 const need =
        static_cast<int32>(LDW_PUSH_REACT_MS + manaPct / (state.pushDrain * LDW_PUSH_DRAIN_SHARE) * IN_MILLISECONDS);
    return due >= need && due <= need + static_cast<int32>(LDW_PUSH_LEAD_MS);
}

void TrackFight(LdwState& state, Player* bot, Creature* boss, uint32 now)
{
    std::vector<Player*> const members = MembersOnMap(bot);
    if (std::any_of(members.begin(), members.end(), [](Player* member) { return IsDominated(member); }) &&
        (!state.dominateMs || getMSTimeDiff(state.dominateMs, now) > LDW_DOMINATE_SAME_MS))
        state.dominateMs = now;

    state.dominateDue = DominateDue(state, bot, now);

    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    if (!barrier && !state.breakMs)
    {
        state.breakMs = now;
        state.herTankMs = now;
    }

    Unit* victim = boss->GetVictim();
    ObjectGuid const herTank = !barrier && victim && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer())
                                   ? victim->GetGUID()
                                   : ObjectGuid::Empty;
    if (herTank != state.herTank)
    {
        state.settling = !herTank.IsEmpty() && state.herTank.IsEmpty();
        state.herTank = herTank;
        state.herTankMs = now;
    }

    state.tankUp = std::any_of(members.begin(), members.end(), [](Player* member)
                               { return IsTankPlayer(member) && member->IsAlive() && !IsDominated(member); });
    state.addTankUp = std::any_of(members.begin(), members.end(),
                                  [&herTank](Player* member)
                                  {
                                      return IsTankPlayer(member) && member->IsAlive() && !IsDominated(member) &&
                                             member->GetGUID() != herTank;
                                  });
    uint32 const onTankMs = getMSTimeDiff(state.herTankMs, now);
    state.open = !barrier && state.tankUp &&
                 (herTank.IsEmpty() ? onTankMs < LDW_OPEN_HOLD_MS : state.settling && onTankMs < LDW_OPEN_SETTLE_MS);

    uint32 const volleyId = sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT_VOLLEY, boss);
    bool const volleyUp = !barrier && std::any_of(members.begin(), members.end(),
                                                  [volleyId](Player* member) { return member->HasAura(volleyId); });
    if (volleyUp && !state.volleyUp)
        state.volleyMs = now;
    state.volleyUp = volleyUp;

    Player* pickup = barrier ? LdwPickupCandidate(bot, boss, state) : nullptr;
    bool const pending = AnyAddUp(state, bot) || (pickup && pickup->GetExactDist2d(boss) > LDW_PICKUP_REACH);
    float const manaPct = boss->GetPowerPct(POWER_MANA);
    bool hold = false;
    if (barrier && pending && !state.pushDone && manaPct <= LDW_PUSH_MANA_PCT)
    {
        if (!state.pushSince)
        {
            state.pushSince = now;
            uint32 const fightMs = std::max<uint32>(getMSTimeDiff(state.pullMs, now), 1);
            state.pushDrain = (100.0f - manaPct) * IN_MILLISECONDS / fightMs;
        }

        uint32 const waveMs = IsHeroic(bot) ? LDW_WAVE_MS_HEROIC : LDW_WAVE_MS_NORMAL;
        if (PushBeatsNextWave(state, manaPct, waveMs, now))
        {
            state.pushDone = true;
            state.rush = true;
        }
        else
            hold = getMSTimeDiff(state.pushSince, now) < waveMs;
    }
    else if (!pending && state.pushSince)
        state.pushDone = true;

    if (!barrier)
        state.rush = false;
    state.push = hold;
}

char const* JobName(LdwTankJob job)
{
    switch (job)
    {
        case LdwTankJob::Low:
            return "low";
        case LdwTankJob::High:
            return "high";
        case LdwTankJob::Spare:
            return "spare";
        case LdwTankJob::Boss:
            return "boss";
        case LdwTankJob::Adds:
            return "adds";
        default:
            return "any";
    }
}

void NoteJob(Player* bot, Creature* boss)
{
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || IsDominated(bot))
        return;

    RaidObs::NoteDerived(bot, "ldw.role", JobName(LdwJobOf(bot, boss, BotTanks(bot))));
}

void Scan(LdwState& state, Player* bot, Creature* boss)
{
    uint32 const now = getMSTime();
    if (state.scanMs && getMSTimeDiff(state.scanMs, now) < LDW_SCAN_MS)
        return;

    if (!state.pullMs)
        state.pullMs = now;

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
    {
        state.adds.push_back(add->GetGUID());
        CountWave(state, add, now);
        if (HeldByTank(add))
            state.addsHeld.insert(add->GetGUID());
    }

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

    TrackFight(state, bot, boss, now);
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
    NoteJob(bot, boss);

    LdwState& state = sLdwState.For(bot->GetInstanceId());
    LdwUpdateCcDuties(botAI, state);
    Scan(state, bot, boss);
    LdwBreakShadeCasts(bot, state);
    LdwUpdatePickup(bot, boss, state);
    LdwUpdateWaves(bot, boss, state);
    LdwUpdateFanaticShare(bot, boss, state);
    LdwUpdateCleaveStand(botAI, state);
    LdwUpdateHealerStand(botAI, state);
    LdwUpdateMisdirect(botAI, boss, state);
    LdwUpdateKickPlan(botAI, state);
    LdwUpdateBoltKicks(botAI, boss, state);
    LdwUpdatePurges(botAI, state);
    LdwUpdateShadeFrees(botAI, boss, state);
    LdwEndIceBlock(bot, state);
    LdwUpdateStuns(botAI, state);
    LdwUpdateSnares(botAI, state);
    LdwUpdateSalvations(botAI, boss, state);
    UpdateBrake(bot, boss, state);
    CallHumanTanks(botAI, boss, state);
}

void LdwReset(PlayerbotAI* botAI) { sLdwState.Reset(botAI->GetBot()->GetInstanceId()); }
}
