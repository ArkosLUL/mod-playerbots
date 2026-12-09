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
constexpr uint32 BAITS_10 = 3;
constexpr uint32 BAITS_25 = 8;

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

std::vector<size_t> BaitSlotOrder(size_t count)
{
    std::vector<size_t> order;
    auto const taken = [&order](size_t slot) { return std::find(order.begin(), order.end(), slot) != order.end(); };
    for (Position const* anchor : {&ICC_LM_STORM_ANCHOR_60, &ICC_LM_STORM_ANCHOR_300})
    {
        size_t best = count;
        for (size_t slot = 0; slot < count; ++slot)
            if (!taken(slot) && (best == count || BaitSlot(ICC_LM_BOSS_SPOT, slot).GetExactDist2d(anchor) <
                                                      BaitSlot(ICC_LM_BOSS_SPOT, best).GetExactDist2d(anchor)))
                best = slot;

        if (best < count)
            order.push_back(best);
    }

    for (size_t slot = 0; slot < count; ++slot)
        if (!taken(slot))
            order.push_back(slot);

    return order;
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

    Player* mainTank = nullptr;
    std::vector<Player*> bots;
    ForEachMember(bot,
                  [&](Player* member)
                  {
                      if (!member->IsAlive())
                          return;
                      if (!mainTank && PlayerbotAI::IsMainTank(member))
                          mainTank = member;
                      if (GET_PLAYERBOT_AI(member))
                          bots.push_back(member);
                  });
    std::sort(bots.begin(), bots.end(), IccGuidLess());

    std::vector<Player*> tanks;
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    for (Player* member : bots)
    {
        if (member == mainTank)
            continue;
        if (IsLmTank(member))
            tanks.push_back(member);
        else if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsRanged(member))
            ranged.push_back(member);
    }
    std::stable_sort(ranged.begin(), ranged.end(),
                     [](Player* a, Player* b) { return BaitRank(a) < BaitRank(b); });

    uint32 const wanted = IsRaid25Man(bot) ? BAITS_25 : BAITS_10;
    std::vector<Player*> baits;
    for (Player* member : ranged)
        if ((member->getClass() == CLASS_HUNTER || baits.size() < wanted) && baits.size() < LM_BAIT_SLOTS)
            baits.push_back(member);
    if (baits.empty() && !healers.empty())
        baits.push_back(healers.front());

    std::vector<size_t> const slotOrder = BaitSlotOrder(baits.size());
    std::vector<Player*> slotted(baits.size());
    for (size_t i = 0; i < baits.size(); ++i)
        slotted[slotOrder[i]] = baits[i];
    baits = std::move(slotted);

    auto const isBait = [&baits](Player* member)
    { return std::find(baits.begin(), baits.end(), member) != baits.end(); };

    std::unordered_map<ObjectGuid, uint8> slots;
    if (mainTank && GET_PLAYERBOT_AI(mainTank))
        slots[mainTank->GetGUID()] = 1;
    for (Player* tank : tanks)
        slots[tank->GetGUID()] = 1;

    bool const tanksAnchor = !slots.empty();
    auto const anchorNearestBait = [&baits, &slots](Position const& anchor, uint8 slot)
    {
        Player* nearest = nullptr;
        float nearestDistance = 0.0f;
        for (size_t i = 0; i < baits.size(); ++i)
        {
            if (slots.count(baits[i]->GetGUID()))
                continue;

            float const distance = BaitSlot(ICC_LM_BOSS_SPOT, i).GetExactDist2d(anchor);
            if (!nearest || distance < nearestDistance)
            {
                nearest = baits[i];
                nearestDistance = distance;
            }
        }

        if (nearest)
            slots[nearest->GetGUID()] = slot;
    };
    anchorNearestBait(ICC_LM_STORM_ANCHOR_60, 2);
    anchorNearestBait(ICC_LM_STORM_ANCHOR_300, 3);
    if (!tanksAnchor)
        anchorNearestBait(ICC_LM_STORM_ANCHOR_180, 1);

    state.offTanks.clear();
    state.inner.clear();
    state.baits.clear();
    state.stack.clear();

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

        if (!slots.count(guid))
            state.stack.push_back(guid);
    }
    for (Player* member : baits)
        state.baits.push_back(member->GetGUID());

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
    DealLmStormCover(state, bot, now);
    RefreshRoster(state, bot, now);
    CallHumanTank(state, bot, boss, now);
    UpdateStand(state, botAI, boss, phase, now);
}

void ResetLmEncounter(PlayerbotAI* botAI) { lmStates.Reset(botAI->GetBot()->GetInstanceId()); }
}
