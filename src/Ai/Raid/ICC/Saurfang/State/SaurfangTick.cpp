/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangState.h"

#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include "SaurfangControl.h"
#include "SaurfangCovers.h"
#include "SaurfangDefensives.h"
#include "SaurfangKite.h"
#include "SaurfangMarks.h"
#include "SaurfangOpening.h"
#include "SaurfangProtect.h"
#include "SaurfangStands.h"
#include "SaurfangStateWrite.h"
#include "SaurfangTanks.h"
#include "SaurfangTargets.h"
#include "SaurfangTraps.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr float BEAST_SCAN_RANGE = 100.0f;
constexpr uint32 BEAST_SCAN_MS = 200;
constexpr uint32 ROSTER_REFRESH_MS = 1000;
constexpr uint32 DUTY_REFRESH_MS = 200;

constexpr uint32 WAVE_SPLIT_MS = 5000;
constexpr uint32 INTRO_CAP_MS = 120000;
constexpr float FIRST_STEP_REACH = 0.5f;

constexpr uint8 BAIT_SLOTS[] = {7, 6};
constexpr uint8 HEALER_SLOTS[] = {1, 3, 2, 10};
constexpr uint8 HUNTER_SLOTS[] = {4, 5};
constexpr uint8 RANGED_SLOTS[] = {7, 6, 5, 4, 9, 8, 1, 3, 2, 10};
constexpr uint8 FILL_SLOTS[] = {1, 3, 2, 4, 5, 7, 6, 9, 8, 10};
constexpr size_t NOVA_MIN_TARGETS_10 = 4;
constexpr size_t NOVA_MIN_TARGETS_25 = 10;

void ScanBeasts(DbsState& state, Creature* boss, uint32 now)
{
    if (state.scanned && getMSTimeDiff(state.scanMs, now) < BEAST_SCAN_MS)
        return;

    state.scanned = true;
    state.scanMs = now;
    state.beasts.clear();

    std::unordered_set<ObjectGuid> seen;
    for (Creature* beast : IccGetCreaturesByEntries(boss, {NPC_DBS_BLOOD_BEAST}, BEAST_SCAN_RANGE))
    {
        if (!beast->IsInCombat())
            continue;

        ObjectGuid const guid = beast->GetGUID();
        state.beasts.push_back(guid);
        seen.insert(guid);
        if (!state.beastsSeen.count(guid))
        {
            if (!state.wave || getMSTimeDiff(state.waveStartMs, now) > WAVE_SPLIT_MS)
            {
                ++state.wave;
                state.waveStartMs = now;
            }

            state.waveMs = now;
            state.waveSeen = true;
        }
    }
    state.beastsSeen = std::move(seen);
}

void TrackNova(DbsState& state, Creature* boss, uint32 now)
{
    Spell const* spell = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    uint32 const id = spell && spell->GetSpellInfo() ? spell->GetSpellInfo()->Id : 0;
    bool const casting = id == SPELL_DBS_BLOOD_NOVA_10 || id == SPELL_DBS_BLOOD_NOVA_25;
    if (state.novaCasting && !casting)
    {
        state.novaLanded = true;
        state.novaMs = now;
    }

    state.novaCasting = casting;
}

void RefreshRoster(DbsState& state, Player* bot, uint32 now, bool opening)
{
    if (state.rosterBuilt && getMSTimeDiff(state.rosterMs, now) < ROSTER_REFRESH_MS)
        return;

    state.rosterBuilt = true;
    state.rosterMs = now;

    std::vector<Player*> tanks;
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    std::vector<Player*> melee;
    for (Player* member : MembersOnMap(bot))
    {
        if (!IsDutyBot(member))
            continue;

        if (IsTankPlayer(member))
            tanks.push_back(member);
        else if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            ranged.push_back(member);
        else
            melee.push_back(member);
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());
    std::sort(melee.begin(), melee.end(), IccGuidLess());
    state.rangedDps.clear();
    for (Player* member : ranged)
        state.rangedDps.push_back(member->GetGUID());

    std::sort(tanks.begin(), tanks.end(),
              [](Player* a, Player* b)
              {
                  bool const mainA = PlayerbotAI::IsMainTank(a);
                  bool const mainB = PlayerbotAI::IsMainTank(b);
                  return mainA != mainB ? mainA : a->GetGUID() < b->GetGUID();
              });
    std::stable_sort(ranged.begin(), ranged.end(),
                     [](Player* a, Player* b)
                     { return (a->getClass() == CLASS_HUNTER) > (b->getClass() == CLASS_HUNTER); });

    std::unordered_map<ObjectGuid, uint8> wanted;
    for (size_t i = 0; i < tanks.size() && i < DBS_TANK_SPOTS; ++i)
        wanted[tanks[i]->GetGUID()] = static_cast<uint8>(DBS_STAND_TANK + i);

    bool taken[DBS_SLOT_COUNT + 1] = {};
    auto const keep = [&](Player* member)
    {
        auto const held = state.slot.find(member->GetGUID());
        if (held == state.slot.end())
            return false;

        uint8 const id = held->second;
        if (id < 1 || id > DBS_SLOT_COUNT || taken[id])
            return false;

        taken[id] = true;
        wanted[member->GetGUID()] = id;
        return true;
    };
    auto const take = [&](uint8 const* order, size_t count, Player* member)
    {
        for (size_t i = 0; i < count; ++i)
        {
            if (taken[order[i]])
                continue;

            taken[order[i]] = true;
            wanted[member->GetGUID()] = order[i];
            return true;
        }

        return false;
    };

    std::vector<Player*> openHealers;
    std::vector<Player*> openRanged;
    for (Player* member : healers)
        if (!keep(member))
            openHealers.push_back(member);
    for (Player* member : ranged)
        if (!keep(member))
            openRanged.push_back(member);

    std::vector<Player*> spareHealers;
    for (Player* member : openHealers)
        if (!(IsDbsBaitPaladin(member) && take(BAIT_SLOTS, std::size(BAIT_SLOTS), member)) &&
            !take(HEALER_SLOTS, std::size(HEALER_SLOTS), member))
            spareHealers.push_back(member);
    for (Player* member : openRanged)
        if (!(member->getClass() == CLASS_HUNTER && take(HUNTER_SLOTS, std::size(HUNTER_SLOTS), member)) &&
            !take(RANGED_SLOTS, std::size(RANGED_SLOTS), member))
            wanted[member->GetGUID()] = DBS_STAND_STACK;
    for (Player* member : spareHealers)
        if (!take(RANGED_SLOTS, std::size(RANGED_SLOTS), member))
            wanted[member->GetGUID()] = DBS_STAND_STACK;

    size_t slotted = 0;
    for (uint8 id = 1; id <= DBS_SLOT_COUNT; ++id)
        slotted += taken[id] ? 1 : 0;
    size_t const novaNeeds = IsRaid25Man(bot) ? NOVA_MIN_TARGETS_25 : NOVA_MIN_TARGETS_10;
    if (slotted < novaNeeds)
    {
        size_t fill = novaNeeds - slotted;
        for (Player* member : melee)
            if (fill && keep(member))
                --fill;
        for (Player* member : melee)
            if (fill && !wanted.count(member->GetGUID()) && take(FILL_SLOTS, std::size(FILL_SLOTS), member))
                --fill;
    }
    if (opening)
        for (Player* member : melee)
            if (!wanted.count(member->GetGUID()))
                wanted[member->GetGUID()] = DBS_STAND_STACK;

    std::vector<ObjectGuid> departed;
    for (auto const& [guid, id] : state.slot.Raw())
        if (!wanted.count(guid))
            departed.push_back(guid);
    for (ObjectGuid const& guid : departed)
        state.slot.erase(guid);
    for (auto const& [guid, id] : wanted)
        state.slot.Set(guid, id);
}

void NoteBait(std::vector<Player*> const& members)
{
    for (Player* member : members)
        if (IsDbsBaitPaladin(member))
            NoteDerived(member, "dbs.rf", member->HasAura(SPELL_DBS_RIGHTEOUS_FURY) ? "1" : "0");
}

Creature* IntroNpc(Player* bot, InstanceScript* instance)
{
    uint32 const bossState = instance->GetBossState(ICC_BOSS_DEATHBRINGER_SAURFANG);
    if (bossState == DONE || bossState == IN_PROGRESS)
        return nullptr;

    Creature* npc = ObjectAccessor::GetCreature(*bot, instance->GetGuidData(DBS_DATA_EVENT_NPC));
    return npc && npc->IsAlive() && !npc->HasNpcFlag(UNIT_NPC_FLAG_GOSSIP) ? npc : nullptr;
}

void TickIntro(Player* bot)
{
    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance || instance->GetBossState(ICC_BOSS_DEATHBRINGER_SAURFANG) == IN_PROGRESS)
        return;

    uint32 const instanceId = bot->GetInstanceId();
    Creature* npc = IntroNpc(bot, instance);
    DbsState const* held = dbsStates.Find(instanceId);
    if (held && (npc ? held->pulled : held->introSeen && !held->pulled))
        dbsStates.Reset(instanceId);
    if (!npc)
        return;

    DbsState& state = dbsStates.For(instanceId);
    uint32 const now = getMSTime();
    if (!state.introSeen)
    {
        state.introSeen = true;
        state.introMs = now;
        state.horde = npc->GetEntry() == NPC_DBS_HIGH_OVERLORD;
    }

    if (!state.stepSeen && npc->GetExactDist2d(ICC_DBS_FIRST_STEP) <= FIRST_STEP_REACH)
    {
        state.stepSeen = true;
        state.stepMs = now;
    }

    state.introRunning = getMSTimeDiff(state.introMs, now) <= INTRO_CAP_MS;
    if (!state.introRunning)
        return;

    state.introTickMs = now;
    RefreshRoster(state, bot, now, true);
    UpdateStand(state, bot);
}

void StartPull(DbsState& state, Player* bot, uint32 now)
{
    state.pulled = true;
    state.pullMs = now;
    state.introRunning = false;
    state.rosterBuilt = false;
    CaptureOpening(state, MembersOnMap(bot), now);
}
}

void TickDbsEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = GetDbsBoss(botAI);
    if (!boss)
    {
        TickIntro(bot);
        return;
    }

    NoteDerived(bot, "dbs.phase", boss->HasAura(SPELL_DBS_FRENZY) ? "2" : "1");

    DbsState& state = dbsStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.pulled)
        StartPull(state, bot, now);

    UpdatePower(state, boss);
    TrackNova(state, boss, now);
    ScanBeasts(state, boss, now);
    RefreshRoster(state, bot, now, false);

    if (!state.dutiesRan || getMSTimeDiff(state.dutyMs, now) >= DUTY_REFRESH_MS)
    {
        state.dutiesRan = true;
        state.dutyMs = now;
        std::vector<Player*> const members = MembersOnMap(bot);
        std::vector<Creature*> const beasts = LiveBeasts(bot, state);
        UpdateMeleeBeast(state, members, beasts, now);
        UpdateKill(state, bot, beasts);
        UpdateShadowfury(state, boss, members, beasts, now);
        UpdateKites(state, members, beasts);
        UpdateTyphoons(state, members, beasts, now);
        UpdateControl(state, boss, members, beasts, now);
        UpdateStun(state, members, beasts);
        UpdateTricks(state, boss, members, now);
        UpdateTraps(state, boss, members, now);
        UpdateMarks(state, members);
        UpdateProtect(state, boss, members);
        UpdateCovers(state, boss, members, now);
        NoteBait(members);
        NoteOpening(state, members, now);
    }

    CallHumanTank(state, bot, boss, now);
    UpdateStand(state, bot);
}

void ResetDbsEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    for (Player* member : MembersOnMap(bot))
        if (IsDbsBaitPaladin(member))
            member->RemoveAurasDueToSpell(SPELL_DBS_RIGHTEOUS_FURY);

    dbsStates.Reset(bot->GetInstanceId());
}
}
