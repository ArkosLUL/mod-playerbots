/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceCarriers.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace IccRotface
{
namespace
{
constexpr float CARRIER_STOP = RF_MERGE_TOUCH - 2.0f;
constexpr float INTERCEPT_STEP = 1.0f;
constexpr int32 CARRIER_RUSH_SLACK_MS = 2000;
constexpr int32 SPOT_SHIFT_STEPS = 6;
constexpr float SPOT_SHIFT_DEG = 10.0f;
constexpr int32 FIRST_SPOT_STEPS = 18;
constexpr float FIRST_SPOT_SPACE = RF_FIRST_CURE_CLEAR + 1.5f;
constexpr float SPRAY_WALK_STEP = 1.5f;
constexpr float SPRAY_WALK_MARGIN = 0.5f;
constexpr float WADE_HEALTH_PCT = 50.0f;

bool SpotClear(PlayerbotAI* botAI, RfState const& st, Creature* boss, Position const& at, float margin)
{
    std::vector<Hazard> const& hazards = HazardsFor(botAI, st);
    return ClearOfSpray(st, boss, at.GetPositionX(), at.GetPositionY(), SPRAY_MARGIN) &&
           std::none_of(hazards.begin(), hazards.end(), [&](Hazard const& hazard)
                        { return hazard.at.GetExactDist2d(at) < hazard.radius + margin; });
}

bool WalkClearOfSpray(RfState const& st, Creature* boss, Position const& from, Position const& to)
{
    if (!st.spray)
        return true;

    float const length = from.GetExactDist2d(to);
    for (float along = SPRAY_WALK_STEP; along < length; along += SPRAY_WALK_STEP)
    {
        float const part = along / length;
        if (!ClearOfSpray(st, boss, from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * part,
                          from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * part, SPRAY_WALK_MARGIN))
            return false;
    }

    return true;
}

float FirstSpotReach(Player* bot, Creature* boss)
{
    Aura const* infection = bot->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_RF_MUTATED_INFECTION, boss));
    if (!infection || infection->GetDuration() <= 0)
        return RF_ROOM_RADIUS * 2.0f;

    int32 const walkMs = std::max(0, infection->GetDuration() - CARRIER_RUSH_SLACK_MS);
    return bot->GetSpeed(MOVE_RUN) * walkMs / IN_MILLISECONDS;
}

bool SpotSpaced(Player* bot, RfState const& st, std::vector<Player*> const& members, Position const& at, float space)
{
    ObjectGuid const kiter = st.kiter;
    return std::none_of(members.begin(), members.end(), [&](Player* other)
                        {
                            return other != bot && other->IsAlive() && other->GetGUID() != kiter &&
                                   other->GetExactDist2d(at) < space;
                        });
}

struct WalkLimit
{
    Position from;
    float reach = 0.0f;
};

bool FindRingSpot(PlayerbotAI* botAI, RfState const& st, Creature* boss, float bearing, int32 steps,
                  Player const* judge, std::vector<Player*> const* spacedFrom, WalkLimit const* walk, Position& spot)
{
    Player* bot = botAI->GetBot();
    for (int32 step = 0; step <= steps; ++step)
    {
        Position const sides[] = {RingPoint(RF_KITE_RADIUS, bearing + step * SPOT_SHIFT_DEG),
                                  RingPoint(RF_KITE_RADIUS, bearing - step * SPOT_SHIFT_DEG)};
        Position const* pick = nullptr;
        for (Position const& at : sides)
            if ((!walk || (walk->from.GetExactDist2d(at) <= walk->reach &&
                           WalkClearOfSpray(st, boss, walk->from, at))) &&
                SpotClear(botAI, st, boss, at, DODGE_MARGIN) &&
                (!spacedFrom || SpotSpaced(bot, st, *spacedFrom, at, FIRST_SPOT_SPACE)) &&
                (!pick || judge->GetExactDist2d(at) < judge->GetExactDist2d(*pick)))
                pick = &at;

        if (pick)
        {
            spot = *pick;
            return true;
        }
    }

    return false;
}

bool FindFirstSpot(PlayerbotAI* botAI, RfState const& st, Creature* boss, float bearing,
                   std::vector<Player*> const& members, bool unspaced, Position& spot)
{
    Player* bot = botAI->GetBot();
    WalkLimit const walk{bot->GetPosition(), FirstSpotReach(bot, boss)};
    return FindRingSpot(botAI, st, boss, bearing, FIRST_SPOT_STEPS, bot, &members, &walk, spot) ||
           (unspaced && FindRingSpot(botAI, st, boss, bearing, FIRST_SPOT_STEPS, bot, nullptr, &walk, spot));
}

Position CarrierSpot(PlayerbotAI* botAI, RfState const& st, Creature* boss)
{
    Player* bot = botAI->GetBot();
    auto const latched = st.firstSpots.find(bot->GetGUID());
    if (latched != st.firstSpots.end())
        return latched->second;

    std::vector<Player*> const members = MembersOnMap(bot);
    Position spot;
    if (IsFirstCarrier(st, bot, boss, members))
    {
        float const bearing = BearingDeg(bot->GetPosition());
        return FindFirstSpot(botAI, st, boss, bearing, members, true, spot) ? spot
                                                                            : RingPoint(RF_KITE_RADIUS, bearing);
    }

    Player* kiter = KiterOf(bot, st);
    Position const oozeSpot = OozeSpot(st);
    return FindRingSpot(botAI, st, boss, BearingDeg(oozeSpot), SPOT_SHIFT_STEPS, kiter ? kiter : bot, nullptr,
                        nullptr, spot)
               ? spot
               : oozeSpot;
}

Position InterceptPoint(Player* bot, Creature* ooze)
{
    Unit* victim = ooze->GetVictim();
    float const oozeSpeed = ooze->GetSpeed(ooze->IsWalking() ? MOVE_WALK : MOVE_RUN);
    float const apart = victim ? ooze->GetExactDist2d(victim) : 0.0f;
    float const run = victim ? apart - ooze->GetMeleeRange(victim) : 0.0f;
    if (victim == bot || run <= 0.0f || oozeSpeed <= 0.0f)
        return ooze->GetPosition();

    float const ratio = bot->GetSpeed(MOVE_RUN) / oozeSpeed;
    float const dx = (victim->GetPositionX() - ooze->GetPositionX()) / apart;
    float const dy = (victim->GetPositionY() - ooze->GetPositionY()) / apart;
    auto const along = [&](float yards)
    { return Position(ooze->GetPositionX() + dx * yards, ooze->GetPositionY() + dy * yards, ooze->GetPositionZ()); };

    for (int32 step = 0; step * INTERCEPT_STEP < run; ++step)
    {
        float const yards = step * INTERCEPT_STEP;
        if (bot->GetExactDist2d(along(yards)) - CARRIER_STOP <= yards * ratio)
            return along(yards);
    }

    return along(run);
}

bool StrayInWay(Player* bot, RfState const& st, Creature* boss, Position const& spot)
{
    if (!Infected(bot, boss))
        return false;

    std::vector<Creature*> const strays = StrayLittleOozes(bot, st);
    return std::any_of(strays.begin(), strays.end(),
                       [&](Creature* ooze)
                       {
                           return EncounterHelpers::SegmentCrossesCircle(bot->GetPosition(), spot,
                                                                         {ooze->GetPosition(), RF_STRAY_CLEAR});
                       });
}
}

bool IsFirstCarrier(RfState const& st, Player* carrier, Creature* boss, std::vector<Player*> const& members)
{
    if (!Infected(carrier, boss) || !st.littleOozes.empty() || !MergeableOozes(carrier, st).empty())
        return false;

    return std::none_of(members.begin(), members.end(), [&](Player* other)
                        { return other != carrier && other->IsAlive() && Infected(other, boss); });
}

bool CarrierWalks(Player* bot, RfState const& st)
{
    return IsCarrierBot(bot, st) && (!IsKiterBot(bot, st) || !DutyOoze(bot, st));
}

Creature* CarrierTarget(Player* bot, RfState const& st, bool& big)
{
    std::vector<Creature*> const bigs = MergeableOozes(bot, st);
    ObjectGuid const kiter = st.kiter;
    Creature* target = nullptr;
    for (Creature* ooze : bigs)
        if (!kiter.IsEmpty() && ooze->GetVictim() && ooze->GetVictim()->GetGUID() == kiter)
            target = ooze;

    if (!target)
        target = Nearest(bot->GetPosition(), bigs);

    big = target != nullptr;
    if (big)
        return target;

    std::vector<Creature*> others;
    for (Creature* ooze : Resolve(bot, st.littleOozes))
        if (LittleOozeVictim(ooze) != bot)
            others.push_back(ooze);

    return Nearest(bot->GetPosition(), others);
}

void UpdateFirstSpot(RfState& st, PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    ObjectGuid const guid = bot->GetGUID();
    bool big = false;
    std::vector<Player*> members;
    if (bot->IsAlive() && CarrierWalks(bot, st) && !CarrierTarget(bot, st, big))
        members = MembersOnMap(bot);

    if (members.empty() || !IsFirstCarrier(st, bot, boss, members))
    {
        st.firstSpots.erase(guid);
        return;
    }

    auto const held = st.firstSpots.find(guid);
    bool const kept = held != st.firstSpots.end();
    bool const clear = kept && SpotClear(botAI, st, boss, held->second, DODGE_TRIGGER) &&
                       WalkClearOfSpray(st, boss, bot->GetPosition(), held->second);
    if (clear && SpotSpaced(bot, st, members, held->second, RF_FIRST_CURE_CLEAR))
        return;

    Position spot;
    float const bearing = BearingDeg(kept ? held->second : bot->GetPosition());
    if (FindFirstSpot(botAI, st, boss, bearing, members, !clear, spot))
        st.firstSpots[guid] = spot;
    else if (!kept)
        st.firstSpots[guid] = RingPoint(RF_KITE_RADIUS, bearing);
}

bool CarrierWades(Player* bot, RfState const& st, Creature* boss)
{
    if (!IsCarrierBot(bot, st) || IsKiterBot(bot, st) || bot->GetHealthPct() <= WADE_HEALTH_PCT)
        return false;

    Aura const* infection = bot->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_RF_MUTATED_INFECTION, boss));
    float const speed = bot->GetSpeed(MOVE_RUN);
    bool big = false;
    Creature* ooze = infection && speed > 0.0f ? CarrierTarget(bot, st, big) : nullptr;
    if (!ooze || !big)
        return false;

    int32 floodLeftMs = 0;
    for (Wet const& wet : st.wet)
        if (wet.at.GetExactDist2d(ooze) < RF_FLOOD_RADIUS + DODGE_TRIGGER)
            floodLeftMs = std::max(floodLeftMs, wet.floodLeftMs);

    if (floodLeftMs <= 0)
        return false;

    float const walk = std::max(0.0f, bot->GetExactDist2d(InterceptPoint(bot, ooze)) - CARRIER_STOP);
    int32 const walkMs = static_cast<int32>(walk / speed * IN_MILLISECONDS);
    return infection->GetDuration() < floodLeftMs + walkMs + CARRIER_RUSH_SLACK_MS;
}

bool GetRfCarrierWalk(PlayerbotAI* botAI, Position& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !CarrierWalks(bot, *st))
        return false;

    bool big = false;
    if (Creature* target = CarrierTarget(bot, *st, big))
    {
        spot = big ? InterceptPoint(bot, target) : target->GetPosition();
        return target->GetExactDist2d(bot) > CARRIER_STOP && !StrayInWay(bot, *st, boss, spot);
    }

    if (st->dispel.count(bot->GetGUID()))
        return false;

    spot = CarrierSpot(botAI, *st, boss);
    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    bool const covered = std::any_of(hazards.begin(), hazards.end(), [&spot](Hazard const& hazard)
                                     { return hazard.at.GetExactDist2d(spot) < hazard.radius + DODGE_TRIGGER; });
    return !covered && bot->GetExactDist2d(spot) > RF_STAND_UNPARK &&
           WalkClearOfSpray(*st, boss, bot->GetPosition(), spot);
}

bool IsRfCarrierSpotBound(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    bool big = false;
    return st && bot->IsAlive() && CarrierWalks(bot, *st) && !CarrierTarget(bot, *st, big);
}

bool IsRfCarrierCureHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && bot->isMoving() && st->dispel.count(bot->GetGUID()) && IsRfCarrierSpotBound(botAI);
}

bool IsRfCarrierRush(PlayerbotAI* botAI, Position const& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    bool big = false;
    if (!st || !CarrierWalks(bot, *st) || !CarrierTarget(bot, *st, big))
        return false;

    Aura const* infection = bot->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_RF_MUTATED_INFECTION, boss));
    float const speed = bot->GetSpeed(MOVE_RUN);
    if (!infection || infection->GetDuration() <= 0 || speed <= 0.0f)
        return false;

    float const walk = std::max(0.0f, bot->GetExactDist2d(spot) - CARRIER_STOP);
    int32 const walkMs = static_cast<int32>(walk / speed * IN_MILLISECONDS);
    return walkMs > infection->GetDuration() - CARRIER_RUSH_SLACK_MS;
}

bool IsRfCarrierHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && CarrierWalks(bot, *st);
}
}
