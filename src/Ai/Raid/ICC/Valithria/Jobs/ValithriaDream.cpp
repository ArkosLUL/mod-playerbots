/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaDream.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "ValithriaHealers.h"

namespace IccValithria
{
namespace
{
constexpr int32 REFRESH_FLOOR_MS = 6000;
constexpr float CLOUD_ARRIVE = 5.0f;
constexpr float CLOUD_PAST = 3.0f;
constexpr float CLOUD_VIGOR_RANGE = 10.0f;
constexpr float CLOUD_BURST_RANGE = 15.0f;
constexpr uint32 CLOUD_POP_MS = 1300;
constexpr uint32 CLOUD_FORGET_MS = 5000;
constexpr float LAND_HEIGHT = 1.0f;
constexpr float LAND_RADIUS = 20.0f;
constexpr float LAND_STEP = static_cast<float>(M_PI) / 4.0f;
constexpr int32 LAND_LEAD_MS = 300;
constexpr int32 LAND_SLACK_MS = 300;
constexpr size_t LAND_PLACES = 6;
constexpr int32 MASTERY_LEAD_MS = 2000;
constexpr int32 CARRY_MS = 7000;
constexpr int32 JOIN_MS = 8500;
constexpr int32 APPROACH_MS = 10000;
constexpr float CARRY_STANDOFF = 12.0f;
constexpr float WAIT_STANDOFF = 9.0f;
constexpr float JOIN_RANGE = 8.0f;
constexpr float CLEAR_RADIUS = 15.0f;
constexpr float CLEAR_HEIGHT = 5.0f;

Player* LowestGuid(std::vector<Player*> const& players)
{
    Player* lowest = nullptr;
    for (Player* player : players)
        if (!lowest || player->GetGUID() < lowest->GetGUID())
            lowest = player;

    return lowest;
}

int32 VigorLeft(Player* player)
{
    Aura* vigor = player->GetAura(VigorId(player));
    return vigor ? vigor->GetDuration() : 0;
}

bool NeedsRefresh(Player* player)
{
    int32 const left = VigorLeft(player);
    return left > 0 && left < REFRESH_FLOOR_MS;
}

bool CapCarried(Player* bot, Aura const* dream)
{
    return VigorLeft(bot) >= dream->GetDuration() + VD_VIGOR_CARRY_MS - (JOIN_MS - CARRY_MS);
}

bool BurstComing(Player* bot, Creature* cloud)
{
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->IsAlive() && Dreaming(member) && member->GetExactDist(cloud) <= JOIN_RANGE)
            return true;

    return false;
}

Creature* NearestCloud(std::vector<Creature*> const& clouds, Unit* unit)
{
    Creature* nearest = nullptr;
    for (Creature* cloud : clouds)
        if (!nearest || unit->GetExactDist(cloud) < unit->GetExactDist(nearest))
            nearest = cloud;

    return nearest;
}

bool CarriesFor(VdState const& st, ObjectGuid const& cloud, ObjectGuid const& other)
{
    for (auto const& [dreamer, held] : st.carryCloud)
        if (held == cloud && dreamer != other)
            return true;

    return false;
}

Creature* NearestUnburst(VdState const& st, std::vector<Creature*> const& clouds, Player* bot, bool avoidShared)
{
    Creature* nearest = nullptr;
    Creature* shared = nullptr;
    Creature* reserved = nullptr;
    auto const nearer = [bot](Creature* cloud, Creature* than)
    { return !than || bot->GetExactDist(cloud) < bot->GetExactDist(than); };
    for (Creature* cloud : clouds)
    {
        if (st.popped.count(cloud->GetGUID()))
            continue;

        if (avoidShared && cloud->GetGUID() == st.dreamCloud)
            shared = cloud;
        else if (CarriesFor(st, cloud->GetGUID(), bot->GetGUID()))
            reserved = nearer(cloud, reserved) ? cloud : reserved;
        else if (nearer(cloud, nearest))
            nearest = cloud;
    }

    return nearest ? nearest : shared ? shared : reserved;
}

Creature* HeldCloud(VdState const& st, std::vector<Creature*> const& clouds, Player* bot)
{
    Creature* nearest = nullptr;
    for (Creature* cloud : clouds)
        if (!st.popped.count(cloud->GetGUID()) && CarriesFor(st, cloud->GetGUID(), bot->GetGUID()) &&
            (!nearest || bot->GetExactDist(cloud) < bot->GetExactDist(nearest)))
            nearest = cloud;

    return nearest;
}

Position Standoff(Unit* toward, Creature* cloud, float yards)
{
    float const gap = toward->GetExactDist(cloud);
    float const scale = gap > 0.0f ? yards / gap : 0.0f;
    return Position(cloud->GetPositionX() + (toward->GetPositionX() - cloud->GetPositionX()) * scale,
                    cloud->GetPositionY() + (toward->GetPositionY() - cloud->GetPositionY()) * scale,
                    cloud->GetPositionZ() + (toward->GetPositionZ() - cloud->GetPositionZ()) * scale);
}

Creature* OwnCarryCloud(VdState const& st, std::vector<Creature*> const& clouds, Player* bot)
{
    auto const held = st.carryCloud.find(bot->GetGUID());
    if (held == st.carryCloud.end() || st.popped.count(held->second))
        return nullptr;

    for (Creature* cloud : clouds)
        if (cloud->GetGUID() == held->second)
            return cloud;

    return nullptr;
}

bool NeedsCarry(Player* dreamer)
{
    Aura const* dream = dreamer->GetAura(SPELL_DREAM_STATE);
    return dream && dream->GetDuration() > VD_DESCENT_MS && StacksCapped(dreamer) && !CapCarried(dreamer, dream);
}

void ReserveCarries(VdState& st, std::vector<Player*> dreamers, std::vector<Creature*> const& clouds)
{
    dreamers.erase(std::remove_if(dreamers.begin(), dreamers.end(), [](Player* dreamer) { return !NeedsCarry(dreamer); }),
                   dreamers.end());
    std::sort(dreamers.begin(), dreamers.end(), IccGuidLess());

    std::unordered_map<ObjectGuid, ObjectGuid> kept;
    std::unordered_set<ObjectGuid> taken;
    for (Player* dreamer : dreamers)
        if (Creature* held = OwnCarryCloud(st, clouds, dreamer))
            if (taken.insert(held->GetGUID()).second)
                kept[dreamer->GetGUID()] = held->GetGUID();

    for (Player* dreamer : dreamers)
    {
        if (kept.count(dreamer->GetGUID()))
            continue;

        auto const key = [&](Creature* cloud)
        { return std::make_tuple(cloud->GetGUID() == st.dreamCloud, dreamer->GetExactDist(cloud)); };
        Creature* best = nullptr;
        for (Creature* cloud : clouds)
            if (!st.popped.count(cloud->GetGUID()) && !taken.count(cloud->GetGUID()) && (!best || key(cloud) < key(best)))
                best = cloud;

        if (best)
        {
            kept[dreamer->GetGUID()] = best->GetGUID();
            taken.insert(best->GetGUID());
        }
    }

    st.carryCloud.swap(kept);
}

Creature* CloudOf(std::vector<Creature*> const& clouds, ObjectGuid const& guid)
{
    for (Creature* cloud : clouds)
        if (cloud->GetGUID() == guid)
            return cloud;

    return nullptr;
}

VdFlight CappedFlight(Player* bot, Creature* valithria, VdState const* st, std::vector<Creature*> const& clouds,
                      Aura const* dream, Position& dest)
{
    bool const refresh = NeedsRefresh(bot);
    int32 const left = dream->GetDuration();
    Creature* cloud = st && !refresh ? OwnCarryCloud(*st, clouds, bot) : nullptr;
    if (!cloud && st)
        cloud = NearestUnburst(*st, clouds, bot, !refresh);
    if (cloud && (refresh || (left <= APPROACH_MS && !CapCarried(bot, dream))))
    {
        bool const join = !refresh && left > CARRY_MS && left <= JOIN_MS && BurstComing(bot, cloud);
        if (refresh || left <= CARRY_MS || join)
        {
            dest = cloud->GetPosition();
            NoteDerived(bot, "vd.dream", refresh ? "refresh" : join ? "join" : "carry");
            return refresh ? VdFlight::Refresh : join ? VdFlight::Join : VdFlight::Carry;
        }

        dest = Standoff(bot, cloud, CARRY_STANDOFF);
        NoteDerived(bot, "vd.dream", "approach");
        return VdFlight::Approach;
    }

    Creature* shared = st ? CloudOf(clouds, st->dreamCloud) : nullptr;
    Position const anchor = shared ? shared->GetPosition() : bot->GetPosition();
    float const angle = valithria->GetAngle(anchor.GetPositionX(), anchor.GetPositionY());
    dest.Relocate(valithria->GetPositionX() + CLEAR_RADIUS * std::cos(angle),
                  valithria->GetPositionY() + CLEAR_RADIUS * std::sin(angle), valithria->GetPositionZ() + CLEAR_HEIGHT);
    NoteDerived(bot, "vd.dream", "clear");
    return VdFlight::Clear;
}

void NoteBursts(VdState& st, std::vector<Player*> const& dreamers, std::vector<Creature*> const& clouds, uint32 now)
{
    std::unordered_map<ObjectGuid, int32> seen;
    Creature* shared = CloudOf(clouds, st.dreamCloud);
    std::vector<Creature*> gathered;
    for (Creature* cloud : clouds)
        if (cloud == shared || st.popped.count(cloud->GetGUID()))
            gathered.push_back(cloud);

    for (Player* dreamer : dreamers)
    {
        int32 const left = VigorLeft(dreamer);
        seen[dreamer->GetGUID()] = left;
        auto const before = st.vigorSeen.find(dreamer->GetGUID());
        if (before == st.vigorSeen.end() || left <= before->second)
            continue;

        bool const refreshed = before->second > 0 && before->second < REFRESH_FLOOR_MS;
        bool const gathers = shared && !refreshed && !StacksCapped(dreamer) &&
                             dreamer->GetExactDist(shared) <= CLOUD_VIGOR_RANGE;
        // a burst can come just after the shared cloud moved on, the one it left is still up then
        Creature* burst = NearestCloud(gathers ? gathered : clouds, dreamer);
        if (burst && dreamer->GetExactDist(burst) <= CLOUD_BURST_RANGE)
            st.popped[burst->GetGUID()] = now;
    }

    st.vigorSeen.swap(seen);
}

Position MeanOf(std::vector<Player*> const& players)
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    for (Player* player : players)
    {
        x += player->GetPositionX();
        y += player->GetPositionY();
        z += player->GetPositionZ();
    }

    float const count = static_cast<float>(players.size());
    return Position(x / count, y / count, z / count);
}

bool Descending(Player* dreamer)
{
    Aura const* dream = dreamer->GetAura(SPELL_DREAM_STATE);
    return dream && dream->GetDuration() <= VD_DESCENT_MS + LAND_LEAD_MS;
}

void AssignLandings(VdState& st, Player* bot, std::vector<Player*> const& dreamers)
{
    if (dreamers.empty())
    {
        st.landingSet = false;
        st.landings.clear();
        return;
    }

    if (st.landingSet || std::none_of(dreamers.begin(), dreamers.end(), &Descending))
        return;

    Creature* valithria = SlotCreature(bot, VD_DATA_VALITHRIA_GUID);
    if (!valithria)
        return;

    st.landingSet = true;
    size_t const count = dreamers.size();
    if (count > LAND_PLACES || std::any_of(dreamers.begin(), dreamers.end(), &NightmaresLow))
        return;

    Position const group = MeanOf(dreamers);
    float const middle = valithria->GetAngle(&group);
    std::vector<Position> places;
    std::vector<size_t> order;
    for (size_t i = 0; i < count; ++i)
    {
        float const angle = middle + (static_cast<float>(i) - static_cast<float>(count - 1) / 2.0f) * LAND_STEP;
        places.emplace_back(valithria->GetPositionX() + LAND_RADIUS * std::cos(angle),
                            valithria->GetPositionY() + LAND_RADIUS * std::sin(angle),
                            valithria->GetPositionZ() + LAND_HEIGHT);
        order.push_back(i);
    }

    auto const longest = [&](std::vector<size_t> const& picks)
    {
        float flight = 0.0f;
        for (size_t i = 0; i < count; ++i)
            flight = std::max(flight, dreamers[i]->GetExactDist(places[picks[i]]) /
                                          std::max(dreamers[i]->GetSpeed(MOVE_FLIGHT), 1.0f));
        return flight;
    };

    std::vector<size_t> best = order;
    float least = longest(order);
    while (std::next_permutation(order.begin(), order.end()))
        if (float const flight = longest(order); flight < least)
        {
            least = flight;
            best = order;
        }

    for (size_t i = 0; i < count; ++i)
        st.landings[dreamers[i]->GetGUID()] = places[best[i]];
}

Position LandingInReach(Player* bot, Position const& place, int32 left)
{
    float const reach = bot->GetSpeed(MOVE_FLIGHT) * std::max(left - LAND_SLACK_MS, 0) / IN_MILLISECONDS;
    if (bot->GetExactDist(place) <= reach)
        return place;

    float const drop = bot->GetPositionZ() - place.GetPositionZ();
    float const flat = std::sqrt(std::max(reach * reach - drop * drop, 0.0f));
    float const gap = bot->GetExactDist2d(place);
    float const part = gap > 0.0f ? std::min(flat / gap, 1.0f) : 1.0f;
    return Position(bot->GetPositionX() + (place.GetPositionX() - bot->GetPositionX()) * part,
                    bot->GetPositionY() + (place.GetPositionY() - bot->GetPositionY()) * part, place.GetPositionZ());
}
}

void UpdateDream(VdState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> dreamers;
    std::vector<Player*> group;
    std::vector<Player*> healers;
    for (Player* member : members)
    {
        bool const dreams = Dreaming(member);
        if (!IsDutyBot(member) || !member->IsAlive() || (!dreams && !st.claimSpot.count(member->GetGUID())))
            continue;

        healers.push_back(member);
        if (dreams)
        {
            dreamers.push_back(member);
            if (!NeedsRefresh(member) && !StacksCapped(member))
                group.push_back(member);
        }
    }

    AssignLandings(st, bot, dreamers);

    for (auto itr = st.popped.begin(); itr != st.popped.end();)
        itr = getMSTimeDiff(itr->second, now) > CLOUD_FORGET_MS ? st.popped.erase(itr) : std::next(itr);

    std::vector<Creature*> clouds = Resolve(bot, st.clouds);
    NoteBursts(st, dreamers, clouds, now);
    ReserveCarries(st, dreamers, clouds);
    auto const free = [&st](Creature* cloud)
    { return !st.popped.count(cloud->GetGUID()) && !CarriesFor(st, cloud->GetGUID(), ObjectGuid::Empty); };
    auto const nearestFree = [&](Position const& from, Creature* except)
    {
        Creature* nearest = nullptr;
        for (Creature* cloud : clouds)
            if (cloud != except && free(cloud) &&
                (!nearest || cloud->GetExactDist(from) < nearest->GetExactDist(from)))
                nearest = cloud;

        return nearest;
    };
    Creature* target = CloudOf(clouds, st.dreamCloud);
    if (target && !free(target))
        target = nullptr;
    Creature* next = CloudOf(clouds, st.nextCloud);
    if (next && !free(next))
        next = nullptr;

    Player* leader = LowestGuid(group);
    st.dreamLeader = leader ? leader->GetGUID() : ObjectGuid::Empty;
    ObjectGuid const before = st.dreamCloud;
    if (!leader)
    {
        st.dreamCloud = ObjectGuid::Empty;
        st.nextCloud = ObjectGuid::Empty;
        st.cloudArrivedMs = 0;
        if (!before.IsEmpty())
            NoteDerived(bot, "vd.cloud", "none");
        return;
    }

    if (target && leader->GetExactDist(target) <= CLOUD_ARRIVE)
    {
        if (!st.cloudArrivedMs)
            st.cloudArrivedMs = now;
        else if (getMSTimeDiff(st.cloudArrivedMs, now) >= CLOUD_POP_MS)
        {
            st.popped[target->GetGUID()] = now;
            target = nullptr;
        }
    }
    else
        st.cloudArrivedMs = 0;

    if (!target)
    {
        st.cloudArrivedMs = 0;
        target = next ? next : nearestFree(before.IsEmpty() ? MeanOf(healers) : leader->GetPosition(), nullptr);
    }

    if (target && (!next || next == target))
        next = nearestFree(*target, target);

    st.nextCloud = next ? next->GetGUID() : ObjectGuid::Empty;
    st.dreamCloud = target ? target->GetGUID() : ObjectGuid::Empty;
    if (st.dreamCloud != before)
        NoteDerived(bot, "vd.cloud",
                    target ? "cloud " + RaidObs::DescribeAssignment(target->GetGUID()) : std::string("none"));
}

VdFlight GetVdFlight(PlayerbotAI* botAI, Position& dest)
{
    Player* bot = botAI->GetBot();
    if (LandingPending(bot))
    {
        NoteDerived(bot, "vd.dream", "land");
        return VdFlight::Land;
    }

    Creature* valithria = GetVdValithria(botAI);
    if (!valithria)
        return VdFlight::None;

    Aura* dream = bot->GetAura(SPELL_DREAM_STATE);
    if (!dream)
    {
        if (IsDutyBot(bot) && IsHealer(bot))
            NoteDerived(bot, "vd.dream", "none");
        return VdFlight::None;
    }

    VdState const* st = VdStateOf(bot);
    if (dream->GetDuration() <= VD_DESCENT_MS)
    {
        if (st && st->landings.count(bot->GetGUID()))
        {
            dest = LandingInReach(bot, st->landings.at(bot->GetGUID()), dream->GetDuration());
            NoteDerived(bot, "vd.dream", "arc");
            return VdFlight::Descend;
        }

        float const angle = valithria->GetAngle(bot);
        float const radius = std::min(valithria->GetExactDist2d(bot), VD_KITE_RADIUS);
        dest.Relocate(valithria->GetPositionX() + radius * std::cos(angle),
                      valithria->GetPositionY() + radius * std::sin(angle), valithria->GetPositionZ() + LAND_HEIGHT);
        NoteDerived(bot, "vd.dream", "descend");
        return VdFlight::Descend;
    }

    std::vector<Creature*> clouds = st ? Resolve(bot, st->clouds) : std::vector<Creature*>();
    if (IsDutyBot(bot) && StacksCapped(bot))
        return CappedFlight(bot, valithria, st, clouds, dream, dest);

    std::vector<Player*> humans;
    for (Player* member : MembersOnMap(bot))
        if (!IsDutyBot(member) && Dreaming(member))
            humans.push_back(member);
    if (Player* human = LowestGuid(humans))
    {
        dest = human->GetPosition();
        NoteDerived(bot, "vd.dream", "human");
        return VdFlight::Human;
    }

    if (Creature* nearest = st && NeedsRefresh(bot) ? NearestUnburst(*st, clouds, bot, false) : nullptr)
    {
        dest = nearest->GetPosition();
        NoteDerived(bot, "vd.dream", "refresh");
        return VdFlight::Refresh;
    }

    if (Creature* shared = st ? CloudOf(clouds, st->dreamCloud) : nullptr)
    {
        Creature* next = CloudOf(clouds, st->nextCloud);
        dest = next ? Standoff(next, shared, CLOUD_PAST) : shared->GetPosition();
        NoteDerived(bot, "vd.dream", "cloud");
        return VdFlight::Cloud;
    }

    if (Creature* held = st && !VigorCarries(bot, dream) ? HeldCloud(*st, clouds, bot) : nullptr)
    {
        dest = Standoff(bot, held, WAIT_STANDOFF);
        NoteDerived(bot, "vd.dream", "wait");
        return VdFlight::Wait;
    }

    dest = bot->GetPosition();
    NoteDerived(bot, "vd.dream", "hover");
    return VdFlight::Hover;
}

int32 VdDreamStillMs(Player* bot, Aura const* dream)
{
    int32 const left = dream->GetDuration();
    if (left <= VD_DESCENT_MS)
        return 0;

    bool const capped = StacksCapped(bot);
    if (VigorCarries(bot, dream) || (capped && CapCarried(bot, dream)))
        return left - VD_DESCENT_MS;

    return capped ? std::max(std::min(left - APPROACH_MS, VigorLeft(bot) - REFRESH_FLOOR_MS), 0) : 0;
}

bool IsVdDreamAuraHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_PALADIN && IsDutyBot(bot) && IsVdDreaming(botAI);
}

bool WantsVdDreamAura(PlayerbotAI* botAI)
{
    return IsVdDreamAuraHeld(botAI) && !botAI->GetBot()->HasAura(SPELL_VD_CRUSADER_AURA) &&
           botAI->CanCastSpell("crusader aura", botAI->GetBot());
}

bool IsVdDreamMasteryHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_PALADIN && IsDutyBot(bot) && IsHealer(bot) && IsVdLive(botAI);
}

bool WantsVdDreamMastery(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsVdDreamAuraHeld(botAI) || !bot->HasAura(SPELL_VD_CRUSADER_AURA, bot->GetGUID()))
        return false;

    Aura* dream = bot->GetAura(SPELL_DREAM_STATE);
    return dream && dream->GetDuration() > VD_DESCENT_MS + MASTERY_LEAD_MS && botAI->CanCastSpell("aura mastery", bot);
}
}
