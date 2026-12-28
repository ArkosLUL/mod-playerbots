/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingHealers.h"

#include <algorithm>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "AiFactory.h"
#include "AiObjectContext.h"
#include "ICCSharedHelpers.h"
#include "Item.h"
#include "LichKingInfest.h"
#include "LichKingLift.h"
#include "LichKingTanks.h"
#include "LichKingVile.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "Timer.h"
#include "Trigger.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 SOULSTONE_AURAS[] = {20707, 20762, 20763, 20764, 20765, 27239, 47883};
constexpr size_t STONED_HEALERS = 2;
constexpr size_t TANK_HEALERS = 2;
constexpr size_t DRAIN_HEALERS = 2;
constexpr float SOULSTONE_RANGE = 30.0f;
constexpr char const* GROUP_HEAL_TRIGGER = "group heal setting";
constexpr size_t INFEST_GROUP = 6;
constexpr uint32 SPELL_BEACON_OF_LIGHT = 53563;
constexpr int32 BEACON_REFRESH_MS = 5000;
constexpr float TOP_UP_PCT = 98.0f;
constexpr float STRIKE_HEALTH_PCT = 60.0f;

bool IsBeaconPaladin(Player* bot)
{
    return bot->getClass() == CLASS_PALADIN && IsLkDutyBot(bot) && IsLkHealer(bot);
}

bool IsGroupHealDue(PlayerbotAI* botAI)
{
    Trigger* groupHeal = botAI->GetAiObjectContext()->GetTrigger(GROUP_HEAL_TRIGGER);
    return groupHeal && groupHeal->IsActive();
}

Player* InfestedFirst(PlayerbotAI* botAI, LkState const& st)
{
    if (!st.infested)
        return nullptr;

    Player* bot = botAI->GetBot();
    Player* lowest = nullptr;
    size_t count = 0;
    for (Player* member : LkMembersOnMap(bot))
    {
        if (!member->IsAlive() || IsTakenAway(member) || !IsLkInfested(member) || !InHealReach(bot, member))
            continue;

        ++count;
        if (!lowest || member->GetHealthPct() < lowest->GetHealthPct())
            lowest = member;
    }

    return count >= INFEST_GROUP && IsGroupHealDue(botAI) ? nullptr : lowest;
}

Player* ReaperTaker(LkState const& st, Player* bot)
{
    if (!IsReaperDue(st, getMSTime()) || IsLkSoaking(st, bot))
        return nullptr;

    Player* taker = LkReaperTaker(st, bot);
    return taker && taker->IsAlive() && !taker->GetVehicle() && !InFrostmourne(taker) &&
                   taker->GetHealthPct() < sPlayerbotAIConfig.AlmostFullHealth && InHealReach(bot, taker)
               ? taker
               : nullptr;
}

Player* StruckHolder(LkState const& st, Player* bot)
{
    if (st.phase != IccLichKingPhaseId::Three || !IsReaperDue(st, getMSTime()))
        return nullptr;

    Player* holder = PlayerOf(bot, st.holder);
    return holder && holder->IsAlive() && holder->GetHealthPct() < STRIKE_HEALTH_PCT && InHealReach(bot, holder)
               ? holder
               : nullptr;
}

bool IsDiscipline(Player* member)
{
    return member->getClass() == CLASS_PRIEST && AiFactory::GetPlayerSpecTab(member) == PRIEST_TAB_DISCIPLINE;
}

int8 TankHealRank(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_PRIEST:
            return IsDiscipline(member) ? 1 : 4;
        case CLASS_DRUID:
            return 2;
        case CLASS_SHAMAN:
            return 3;
        default:
            return 5;
    }
}

void AssignAhead(LkState& st, std::vector<Player*> healers, size_t places)
{
    healers.erase(std::remove_if(healers.begin(), healers.end(),
                                 [&st](Player* healer) {
                                     return healer->GetGUID() == st.harvestVictim ||
                                            st.drainHealers.count(healer->GetGUID());
                                 }),
                  healers.end());
    std::stable_partition(healers.begin(), healers.end(), [](Player* healer) { return !IsDiscipline(healer); });
    std::unordered_set<ObjectGuid> named;
    for (size_t i = 0; i < std::min(places, healers.size()); ++i)
        named.insert(healers[i]->GetGUID());

    std::vector<ObjectGuid> const before(st.healsAhead.begin(), st.healsAhead.end());
    for (ObjectGuid const& guid : before)
        if (!named.count(guid))
            st.healsAhead.erase(guid);

    for (ObjectGuid const& guid : named)
        st.healsAhead.insert(guid);
}

void AssignDrainHealers(LkState& st, std::vector<Player*> const& healers, std::vector<Player*> const& members)
{
    auto const victim = std::find_if(members.begin(), members.end(),
                                     [&st](Player* member) { return st.drained && member->GetGUID() == st.drained; });
    std::vector<Player*> ready;
    if (victim != members.end())
        for (Player* healer : healers)
            if (healer != *victim && !UnableToAct(healer) && InHealReach(healer, *victim) &&
                st.healer.find(healer->GetGUID())->second != static_cast<uint8>(LkHealerRole::Tanks))
                ready.push_back(healer);

    auto const rank = [&](Player* healer)
    {
        return std::make_tuple(!st.drainHealers.count(healer->GetGUID()),
                               st.healer.find(healer->GetGUID())->second != static_cast<uint8>(LkHealerRole::Raid),
                               healer->GetExactDist2d(*victim));
    };
    std::stable_sort(ready.begin(), ready.end(), [&](Player* a, Player* b) { return rank(a) < rank(b); });
    if (!ready.empty())
        ready.resize(std::min(ready.size(), ready.front()->GetMap()->Is25ManRaid() ? DRAIN_HEALERS : 1));

    std::vector<ObjectGuid> const before(st.drainHealers.begin(), st.drainHealers.end());
    for (ObjectGuid const& guid : before)
        if (std::none_of(ready.begin(), ready.end(), [&guid](Player* healer) { return healer->GetGUID() == guid; }))
            st.drainHealers.erase(guid);

    for (Player* healer : ready)
    {
        if (!st.drainHealers.count(healer->GetGUID()) && healer->GetCurrentSpell(CURRENT_GENERIC_SPELL))
            GET_PLAYERBOT_AI(healer)->RequestSpellInterrupt();

        st.drainHealers.insert(healer->GetGUID());
    }
}

bool HasSoulstone(Unit* unit)
{
    return std::any_of(std::begin(SOULSTONE_AURAS), std::end(SOULSTONE_AURAS),
                       [unit](uint32 spellId) { return unit->HasAura(spellId); });
}

Player* StoneSlot(Player* bot, std::vector<Player*> const& members)
{
    if (bot->getClass() != CLASS_WARLOCK || !IsLkDutyBot(bot) || !bot->IsAlive())
        return nullptr;

    std::vector<Player*> warlocks;
    for (Player* member : members)
        if (member->getClass() == CLASS_WARLOCK && IsLkDutyBot(member) && member->IsAlive())
            warlocks.push_back(member);

    std::sort(warlocks.begin(), warlocks.end(), IccGuidLess());
    size_t const slot = static_cast<size_t>(std::find(warlocks.begin(), warlocks.end(), bot) - warlocks.begin());

    std::vector<Player*> targets;
    if (Player* tank = LkMainTank(bot, members))
        targets.push_back(tank);

    auto const rank = [](Player* healer)
    { return healer->getClass() == CLASS_PALADIN ? 0 : healer->getClass() == CLASS_DRUID ? 1 : 2; };
    std::vector<Player*> healers = LkHealerOrder(members);
    std::stable_sort(healers.begin(), healers.end(), [&rank](Player* a, Player* b) { return rank(a) < rank(b); });
    for (size_t i = 0; i < healers.size() && i < STONED_HEALERS; ++i)
        targets.push_back(healers[i]);

    return slot < targets.size() ? targets[slot] : nullptr;
}
}

std::vector<Player*> LkHealerOrder(std::vector<Player*> const& members)
{
    std::vector<Player*> healers;
    for (Player* member : members)
        if (IsLkDutyBot(member) && IsLkHealer(member) && member->IsAlive())
            healers.push_back(member);

    std::sort(healers.begin(), healers.end(),
              [](Player* a, Player* b)
              {
                  int8 const left = TankHealRank(a);
                  int8 const right = TankHealRank(b);
                  return left != right ? left < right : a->GetGUID() < b->GetGUID();
              });
    return healers;
}

Player* LkBeaconFeed(LkState const& st, Player* bot)
{
    Player* holder = PlayerOf(bot, st.holder);
    if (!holder || !PredictiveHealing::HoldsBeacon(bot, holder))
        return nullptr;

    if (Player* taker = ReaperTaker(st, bot))
        return taker;

    Player* lowest = nullptr;
    for (Player* member : LkMembersOnMap(bot))
    {
        if (member == holder || !member->IsAlive() || IsTakenAway(member) || InFrostmourne(member) ||
            (lowest && member->GetHealthPct() >= lowest->GetHealthPct()))
            continue;

        bool const wanted = member->GetGUID() == st.freeTank
                                ? member->GetHealthPct() < sPlayerbotAIConfig.AlmostFullHealth
                                : IsLkInfested(member);
        if (wanted && InHealReach(bot, member))
            lowest = member;
    }

    return lowest;
}

void AssignHealers(LkState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> const healers = LkHealerOrder(members);
    size_t const count = healers.size();
    size_t const tanks = count >= 4 ? TANK_HEALERS : count >= 2 ? 1 : 0;
    size_t const free = count >= 5 ? 1 : 0;

    std::unordered_map<ObjectGuid, uint8> roles;
    for (size_t i = 0; i < count; ++i)
    {
        LkHealerRole const role = i < tanks ? LkHealerRole::Tanks
                                  : i < tanks + free ? LkHealerRole::Free
                                                     : LkHealerRole::Raid;
        roles[healers[i]->GetGUID()] = static_cast<uint8>(role);
    }

    std::vector<ObjectGuid> gone;
    for (auto const& entry : st.healer)
        if (!roles.count(entry.first))
            gone.push_back(entry.first);

    for (ObjectGuid const& guid : gone)
        st.healer.erase(guid);

    for (auto const& entry : roles)
        st.healer.Set(entry.first, entry.second);

    AssignDrainHealers(st, healers, members);
    AssignAhead(st, healers, tanks);
    st.tankHealerOf.clear();
    Player* soaker = tanks == TANK_HEALERS && IsLkSoaking(st, members.front()) ? LkReaperTaker(st, members.front())
                                                                               : nullptr;
    ObjectGuid const second = soaker ? soaker->GetGUID() : st.freeTank;
    if (tanks == TANK_HEALERS && second && st.holder && (st.phase == IccLichKingPhaseId::One || soaker))
    {
        auto const returned = std::find_if(members.begin(), members.end(),
                                           [&st](Player* member)
                                           {
                                               return member->IsAlive() && member->GetGUID() == st.lostTank &&
                                                      member->GetHealthPct() < sPlayerbotAIConfig.AlmostFullHealth;
                                           });
        bool const heals = st.freeTank == st.holder && returned != members.end();
        st.tankHealerOf[healers[0]->GetGUID()] = heals ? st.lostTank : second;
        st.tankHealerOf[healers[1]->GetGUID()] = st.holder;
    }
}

Player* GetLkDrainHealTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->drainHealers.count(bot->GetGUID()) || UnableToAct(bot))
        return nullptr;

    Player* victim = PlayerOf(bot, st->drained);
    return victim && InHealReach(bot, victim) ? victim : nullptr;
}

Player* GetLkSplitHealTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || UnableToAct(bot) || bot->GetVehicle() || InFrostmourne(bot))
        return nullptr;

    if (Player* victim = GetLkDrainHealTarget(botAI))
        return victim;

    auto const itr = st->healer.find(bot->GetGUID());
    if (itr == st->healer.end())
        return nullptr;

    LkHealerRole const role = static_cast<LkHealerRole>(itr->second);
    bool const tanks = role == LkHealerRole::Tanks;
    if (Player* struck = role != LkHealerRole::Raid ? StruckHolder(*st, bot) : nullptr)
        return struck;

    if (!tanks)
        if (Player* infested = InfestedFirst(botAI, *st))
            return infested;

    bool const topUp = !tanks && st->heroic && IsLkHarvestDue(*st, getMSTime(), HARVEST_TOP_UP_MS);
    if (!tanks && ((role != LkHealerRole::Raid && !topUp) || IsGroupHealDue(botAI)))
        return nullptr;

    if (tanks)
    {
        if (Player* taker = ReaperTaker(*st, bot))
            return taker;

        auto const own = st->tankHealerOf.find(bot->GetGUID());
        if (own != st->tankHealerOf.end())
        {
            Player* tank = PlayerOf(bot, own->second);
            return tank && tank->IsAlive() && !tank->GetVehicle() &&
                           tank->GetHealthPct() < sPlayerbotAIConfig.AlmostFullHealth && InHealReach(bot, tank)
                       ? tank
                       : nullptr;
        }

        if (bot->getClass() == CLASS_PALADIN)
            if (Player* feed = LkBeaconFeed(*st, bot))
                return feed;
    }

    float const below = tanks   ? sPlayerbotAIConfig.AlmostFullHealth
                        : topUp ? TOP_UP_PCT
                                : sPlayerbotAIConfig.MediumHealth;
    Player* lowest = nullptr;
    for (Player* member : LkMembersOnMap(bot))
    {
        float const health = member->GetHealthPct();
        if (IsLkTankPlayer(member) != tanks || health >= below || IsTakenAway(member) || InFrostmourne(member) ||
            (lowest && health >= lowest->GetHealthPct()) || IsLkLiftedByOther(*st, bot, member))
            continue;

        if (InHealReach(bot, member))
            lowest = member;
    }

    return lowest;
}

bool IsLkTankHealDue(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    if (!st)
        return false;

    auto const itr = st->healer.find(botAI->GetBot()->GetGUID());
    return itr != st->healer.end() && static_cast<LkHealerRole>(itr->second) == LkHealerRole::Tanks &&
           GetLkSplitHealTarget(botAI);
}

Player* GetLkBeaconTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsBeaconPaladin(bot) || UnableToAct(bot) || bot->GetVehicle() || InFrostmourne(bot) ||
        st->phase == IccLichKingPhaseId::Frostmourne || st->phase == IccLichKingPhaseId::Outro)
        return nullptr;

    Player* holder = PlayerOf(bot, st->holder);
    if (!holder || !holder->IsAlive() || holder->GetVehicle() || InFrostmourne(holder))
        return nullptr;

    Aura const* held = holder->GetAura(SPELL_BEACON_OF_LIGHT, bot->GetGUID());
    if ((held && held->GetDuration() >= BEACON_REFRESH_MS) || !InHealReach(bot, holder) ||
        !botAI->CanCastSpell("beacon of light", holder))
        return nullptr;

    return holder;
}

bool IsLkBeaconHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return IsBeaconPaladin(bot) && LiveStateOf(botAI);
}

Player* GetLkSoulstoneTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARLOCK || UnableToAct(bot) || bot->GetVehicle() || !InRoom(bot))
        return nullptr;

    Player* target = StoneSlot(bot, LkMembersOnMap(bot));
    if (!target || HasSoulstone(target) || bot->GetExactDist2d(target) > SOULSTONE_RANGE ||
        !bot->IsWithinLOSInMap(target))
        return nullptr;

    std::vector<Item*> const items =
        botAI->GetAiObjectContext()->GetValue<std::vector<Item*>>("inventory items", "soulstone")->Get();
    if (items.empty() || !items.front())
        return nullptr;

    uint32 const spellId = items.front()->GetTemplate()->Spells[0].SpellId;
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? target : nullptr;
}

bool IsLkSoulstoneHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_WARLOCK && IsLkDutyBot(bot) && InRoom(bot);
}
}
