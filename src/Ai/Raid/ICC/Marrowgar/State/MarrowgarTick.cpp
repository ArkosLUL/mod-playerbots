/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarState.h"

#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "MarrowgarColdflame.h"
#include "MarrowgarDefensives.h"
#include "MarrowgarStands.h"
#include "MarrowgarStateWrite.h"
#include "MarrowgarTargets.h"
#include "Map.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDifficulty.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "Timer.h"

namespace IccMarrowgar
{
namespace
{
constexpr float BOSS_SEARCH_RADIUS = 200.0f;
constexpr uint32 BOSS_RESCAN_MS = 1000;
constexpr uint32 ROSTER_REFRESH_MS = 1000;
constexpr float BOSS_SETTLE_DRIFT = 0.5f;

bool IsLmTank(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

uint8 BaitRank(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_HUNTER:
            return 0;
        case CLASS_WARLOCK:
            return 1;
        case CLASS_PRIEST:
            return 2;
        case CLASS_DRUID:
            return 3;
        case CLASS_SHAMAN:
            return 4;
        case CLASS_MAGE:
            return 5;
        default:
            return 6;
    }
}

std::vector<Player*> KeepBaitPlaces(std::vector<Player*> const& baits, std::vector<ObjectGuid> const& before)
{
    std::vector<Player*> placed(std::max<size_t>(baits.size(), LM_BAITS), nullptr);
    std::vector<Player*> moving;
    for (Player* bait : baits)
    {
        int32 const slot = IndexOf(before, bait->GetGUID());
        if (slot >= 0 && static_cast<size_t>(slot) < placed.size())
            placed[slot] = bait;
        else
            moving.push_back(bait);
    }

    for (Player* bait : moving)
        *std::find(placed.begin(), placed.end(), nullptr) = bait;

    return placed;
}

void ScanBoss(LmState& state, Player* bot, uint32 now)
{
    Creature* boss = state.boss.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(state.boss);
    if ((boss && boss->IsAlive()) || (state.bossScanned && getMSTimeDiff(state.bossScanMs, now) < BOSS_RESCAN_MS))
        return;

    state.bossScanned = true;
    state.bossScanMs = now;
    boss = bot->FindNearestCreature(NPC_LORD_MARROWGAR, BOSS_SEARCH_RADIUS);
    state.boss = boss ? boss->GetGUID() : ObjectGuid::Empty;
}

void TrackBoss(LmState& state, Creature* boss, uint32 now)
{
    if (!state.bossTracked || boss->isMoving() || state.bossLast.GetExactDist2d(boss) > BOSS_SETTLE_DRIFT)
    {
        state.bossLast = boss->GetPosition();
        state.bossMovedMs = now;
        state.bossTracked = true;
    }
}

void RefreshRoster(LmState& state, Player* bot, uint32 now)
{
    if (state.rosterBuilt && getMSTimeDiff(state.rosterMs, now) < ROSTER_REFRESH_MS)
        return;

    state.rosterBuilt = true;
    state.rosterMs = now;

    LmRoster const roster = ReadLmRoster(bot);
    Player* mainTank = roster.mainTank;
    std::vector<Player*> const& bots = roster.bots;
    std::vector<Player*> const& tanks = roster.tanks;
    std::vector<Player*> const baits = KeepBaitPlaces(roster.baits, state.baits);

    auto const isBait = [&baits](Player* member)
    { return std::find(baits.begin(), baits.end(), member) != baits.end(); };

    std::unordered_map<ObjectGuid, uint8> slots;
    if (mainTank && GET_PLAYERBOT_AI(mainTank))
        slots[mainTank->GetGUID()] = 1;
    for (Player* tank : tanks)
        slots[tank->GetGUID()] = 1;

    if (slots.empty())
        for (Player* member : roster.ranged)
            if (!isBait(member))
            {
                slots[member->GetGUID()] = 1;
                break;
            }
    for (size_t i = 0; i < LM_BAITS; ++i)
        if (baits[i])
            slots[baits[i]->GetGUID()] = static_cast<uint8>(i + 2);

    state.offTanks.clear();
    state.inner.clear();
    state.baits.clear();

    std::unordered_map<ObjectGuid, uint8> duties;
    for (Player* member : bots)
    {
        ObjectGuid const guid = member->GetGUID();
        IccLmDuty duty = IccLmDuty::Inner;
        if (member == mainTank)
            duty = IccLmDuty::MainTank;
        else if (std::find(tanks.begin(), tanks.end(), member) != tanks.end())
            duty = IccLmDuty::OffTank;
        else if (isBait(member))
            duty = IccLmDuty::Bait;
        duties[guid] = static_cast<uint8>(duty);

        if (duty == IccLmDuty::OffTank)
            state.offTanks.push_back(guid);
        else if (duty == IccLmDuty::Inner)
            state.inner.push_back(guid);
    }
    for (Player* member : baits)
        state.baits.push_back(member ? member->GetGUID() : ObjectGuid::Empty);

    std::vector<ObjectGuid> departed;
    for (auto const& [guid, value] : state.duty.Raw())
        if (!duties.count(guid))
            departed.push_back(guid);
    for (ObjectGuid guid : departed)
        state.duty.erase(guid);
    for (auto const& [guid, value] : duties)
        state.duty.Set(guid, value);

    departed.clear();
    for (auto const& [guid, value] : state.anchor.Raw())
        if (!slots.count(guid))
            departed.push_back(guid);
    for (ObjectGuid guid : departed)
        state.anchor.erase(guid);
    for (auto const& [guid, value] : slots)
        state.anchor.Set(guid, value);
}

uint32 StormElapsedMs(Aura const* storm, bool raid25)
{
    uint32 const total = raid25 ? LM_STORM_MS_25 : LM_STORM_MS_10;
    int32 const left = storm->GetDuration();
    return left < 0 || static_cast<uint32>(left) > total ? 0 : total - static_cast<uint32>(left);
}

void ArmWindows(LmState& state, Player* bot, Creature* boss, IccLmPhase phase, uint32 now)
{
    if (phase != IccLmPhase::Normal)
        state.sliceArmed = false;
    else if (!state.sliceArmed)
    {
        state.sliceArmed = true;
        state.sliceOpenMs = now + LM_SLICE_DELAY_MS;
        ++state.sliceWindow;
    }

    if (Spell* cast = phase == IccLmPhase::StormCast ? boss->FindCurrentSpellBySpellId(SPELL_LM_BONE_STORM) : nullptr)
        state.stormLandMs = now + static_cast<uint32>(std::max(cast->GetCastTimeRemaining(), 0));

    Aura const* storm = phase == IccLmPhase::Storm ? boss->GetAura(SPELL_LM_BONE_STORM) : nullptr;
    if (!storm)
        state.stormArmed = false;
    else if (!state.stormArmed)
    {
        state.stormArmed = true;
        state.stormStartMs = now - StormElapsedMs(storm, IsRaid25Man(bot));
    }
}

void CallHumanTank(LmState& state, Player* sender, Creature* boss, uint32 now)
{
    Unit* victim = boss->GetVictim();
    Player* human = victim ? victim->ToPlayer() : nullptr;
    if (!human || GET_PLAYERBOT_AI(human) || !human->IsAlive() || !IsLmTank(human))
        return;

    bool const window = InSliceWindow(state, now) && state.humanCallWindow != state.sliceWindow;
    bool const low = SlicingNow(state, now) && human->GetHealthPct() < LM_TANK_DEFENSIVE_PCT;
    if (!window && !low)
        return;

    uint32 const spellId = ReadyTankDefensiveSpell(human, true, 0, 0);
    if (!spellId)
        return;

    uint32 const hitIn = window ? static_cast<uint32>(std::max(UntilMs(state.sliceOpenMs, now), 0)) : 0;
    if (CallHumanTankDefensive(sender, human, spellId, hitIn, window ? "Bone Slice resumes" : "you are low",
                               "lm.humancall") &&
        window)
        state.humanCallWindow = state.sliceWindow;
}
}

LmRoster ReadLmRoster(Player* bot)
{
    LmRoster roster;
    ForEachMember(bot,
                  [&](Player* member)
                  {
                      if (!member->IsAlive())
                          return;
                      if (!roster.mainTank && PlayerbotAI::IsMainTank(member))
                          roster.mainTank = member;
                      if (GET_PLAYERBOT_AI(member))
                          roster.bots.push_back(member);
                  });
    std::sort(roster.bots.begin(), roster.bots.end(), IccGuidLess());

    std::vector<Player*> healers;
    for (Player* member : roster.bots)
    {
        if (member == roster.mainTank)
            continue;
        if (IsLmTank(member))
            roster.tanks.push_back(member);
        else if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            roster.ranged.push_back(member);
    }
    std::stable_sort(roster.ranged.begin(), roster.ranged.end(),
                     [](Player* a, Player* b) { return BaitRank(a) < BaitRank(b); });

    for (Player* member : roster.ranged)
        if ((member->getClass() == CLASS_HUNTER || roster.baits.size() < LM_BAITS) &&
            roster.baits.size() < LM_BAIT_BEARINGS_DEG.size())
            roster.baits.push_back(member);
    if (roster.baits.empty() && !healers.empty())
        roster.baits.push_back(healers.front());

    return roster;
}

bool IsLmRtiUnchecked(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    std::unordered_set<ObjectGuid> const* checked =
        bot->GetInstanceId() ? lmRtiChecked.Find(bot->GetInstanceId()) : nullptr;
    return !checked || !checked->count(bot->GetGUID());
}

void TickLmEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    if (lmRtiChecked.For(bot->GetInstanceId()).insert(bot->GetGUID()).second)
    {
        Value<std::string>* rti = botAI->GetAiObjectContext()->GetValue<std::string>("rti");
        if (rti->Get() == "cross" || rti->Get() == "star")
            rti->Set("skull");
    }

    if (!IsLmLive(botAI))
        return;

    LmState& state = lmStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!state.engaged)
    {
        state.engaged = true;
        state.engageMs = now;
    }

    ScanBoss(state, bot, now);
    Creature* boss = GetLmBoss(botAI);
    if (!boss)
    {
        if (auto const held = state.stands.find(bot->GetGUID()); held != state.stands.end() && held->second.held)
            ReleaseStand(bot, held->second);
        return;
    }

    TrackBoss(state, boss, now);
    ScanColdflame(state, boss, now);
    if (IsRaidDpsBot(bot) && !bot->HasAura(SPELL_LM_IMPALED))
        ReadSpikes(state, bot, now);
    UpdateBrake(state, bot, boss);

    IccLmPhase const phase = GetLmPhase(bot, boss);
    if (phase != IccLmPhase::Normal)
    {
        state.pulling = false;
        state.recentreDue = true;
        state.pulls = 0;
    }

    ArmWindows(state, bot, boss, phase, now);
    DealLmStormCover(state, bot, phase, now);
    RefreshRoster(state, bot, now);
    CallHumanTank(state, bot, boss, now);
    UpdateStand(state, botAI, boss, phase, now);
}

void ResetLmEncounter(PlayerbotAI* botAI) { lmStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
