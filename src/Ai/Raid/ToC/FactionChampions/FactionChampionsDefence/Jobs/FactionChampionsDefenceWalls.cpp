/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceWalls.h"

#include <optional>
#include <tuple>

#include "Creature.h"
#include "FactionChampionsChain.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "ToCData.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float WALL_MIN_OFF_CENTRE = 34.0f;
constexpr float WALL_STAND_DISTS[] = {27.0f, 22.0f};
constexpr float WALL_HEAL_REACH = 38.0f;
constexpr uint32 WALL_WALK_MAX_MS = 6000;
constexpr float WALL_ARRIVE = 1.5f;
constexpr float WALL_AT_STAND = 0.5f;
constexpr uint32 WALL_AIRBORNE_MS = 8000;
constexpr uint32 WALL_CHAIN_MS = 4000;

struct WallOrder
{
    Unit* champion = nullptr;
    Position stand;
    uint32 spellId = 0;
    bool gripped = false;
};

uint32 WalkMs(Player* player, Position const& spot)
{
    float const speed = player->GetSpeed(MOVE_RUN);
    return speed > 0.0f ? static_cast<uint32>(player->GetExactDist2d(&spot) / speed * IN_MILLISECONDS) : 0;
}

bool WallDk(FactionChampionsDefenceState const& state, Player* player)
{
    return CanGrip(player) && player->GetGUID() != state.grip.dk && !HasChainLink(player) &&
           (HasIceDuty(player) || !IsPackTank(player));
}

bool WallVictim(std::vector<Member> const& members, Player* dk, Unit* champion, Member const* victim)
{
    if (!victim || victim->player == dk)
        return false;

    ObjectGuid const own = IceDutyOf(dk);
    return own.IsEmpty() ? !IsTankMember(victim->player) && !IceAssigned(members, champion)
                         : own == champion->GetGUID() && OwnChainsHold(dk, champion);
}

uint32 WallWalkBudget(Player* dk, Unit* champion)
{
    if (IceDutyOf(dk) != champion->GetGUID())
        return WALL_WALK_MAX_MS;

    Aura const* chains = champion->GetAura(SPELL_CHAINS_OF_ICE, dk->GetGUID());
    if (!chains || chains->GetDuration() < 0)
        return chains ? WALL_WALK_MAX_MS : 0;

    int32 const spare = chains->GetDuration() - ICE_RECAST_LEFT_MS - static_cast<int32>(GRIP_READY_SLACK_MS);
    return static_cast<uint32>(std::clamp<int32>(spare, 0, static_cast<int32>(WALL_WALK_MAX_MS)));
}

bool WallWalkFits(Player* dk, Unit* champion, Position const& stand)
{
    uint32 const walkMs = WalkMs(dk, stand);
    return GripReadyIn(dk, walkMs) && (IceDutyOf(dk) != champion->GetGUID() ||
                                       OwnChainsHold(dk, champion, walkMs + GRIP_READY_SLACK_MS));
}

bool WallGrippable(FactionChampionsDefenceState const& state, Player* bot, Unit* champion, Unit* killTarget,
                   uint32 now)
{
    auto const air = state.airborneMs.find(champion->GetGUID());
    return IsMelee(champion) && champion != killTarget && !MidJump(champion) &&
           (air == state.airborneMs.end() || getMSTimeDiff(air->second, now) >= WALL_AIRBORNE_MS) &&
           !champion->HasAuraType(SPELL_AURA_MOD_ROOT) && !champion->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
           !Guarded(state, champion) && GripLands(champion) && !IsCcProtected(bot, champion);
}

std::optional<Position> WallStand(FactionChampionsDefenceState const& state, Player* dk, Unit* champion,
                                  Unit* victim, std::vector<Member> const& members)
{
    float const minAway = victim->GetExactDist2d(champion) + GRIP_MIN_GAIN;
    uint32 const maxWalkMs = WallWalkBudget(dk, champion);
    std::optional<Position> stand;
    float best = 0.0f;
    for (float distance : WALL_STAND_DISTS)
    {
        for (uint32 bearing = 0; bearing < GRIP_BEARINGS; ++bearing)
        {
            Position const spot = RingSpot(champion, distance, bearing);
            float const offCentre = ARENA_CENTER.GetExactDist2d(spot);
            float const away = victim->GetExactDist2d(&spot);
            if (offCentre > ARENA_FLOOR_RADIUS || offCentre < WALL_MIN_OFF_CENTRE || away < minAway ||
                (stand && away <= best) || WalkMs(dk, spot) > maxWalkMs || !ClearOfHazards(state, spot) ||
                std::ranges::none_of(members,
                                     [dk, &spot](Member const& member)
                                     {
                                         return member.healer && member.player != dk &&
                                                member->GetExactDist2d(&spot) <= WALL_HEAL_REACH;
                                     }))
                continue;

            stand = spot;
            best = away;
        }
    }

    return stand;
}

bool KeepsWall(FactionChampionsDefenceState const& state, Player* bot, std::vector<Member> const& members,
               Player* dk, Unit* champion, WallDuty const& duty, Unit* killTarget, uint32 now)
{
    if (champion == killTarget || !WallDk(state, dk))
        return false;

    if (duty.gripped)
        return getMSTimeDiff(duty.grippedMs, now) < WALL_CHAIN_MS &&
               !champion->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED) && !SnareImmune(champion);

    return getMSTimeDiff(duty.sinceMs, now) < GRIP_DUTY_MS &&
           champion->GetExactDist2d(&duty.stand) <= GRIP_KEEP_RANGE &&
           WallVictim(members, dk, champion, VictimIn(members, champion)) &&
           WallWalkFits(dk, champion, duty.stand) && WallGrippable(state, bot, champion, killTarget, now);
}

WallOrder WallGrip(Player* bot)
{
    FactionChampionsDefenceState const* state = bot->getClass() == CLASS_DEATH_KNIGHT ? DefenceOf(bot) : nullptr;
    if (!state)
        return {};

    auto const held = state->walls.find(bot->GetGUID());
    Creature* champion = held != state->walls.end() ? AliveCreature(bot, held->second.champion) : nullptr;
    if (!champion)
        return {};

    WallDuty const& duty = held->second;
    if (!duty.gripped && bot->GetExactDist2d(&duty.stand) > WALL_ARRIVE)
        return {champion, duty.stand};

    WallOrder order{champion, bot->GetPosition(), 0, duty.gripped};
    if (MidJump(champion))
        return order;

    if (duty.gripped)
        order.spellId = Lands(SPELL_CHAINS_OF_ICE, champion) && CanChain(bot, champion) ? SPELL_CHAINS_OF_ICE : 0;
    else if (bot->IsWithinCombatRange(champion, GRIP_RANGE) && bot->IsWithinLOSInMap(champion) &&
             SpellReady(bot, SPELL_DEATH_GRIP))
        order.spellId = SPELL_DEATH_GRIP;

    return order;
}
}

void UpdateWalls(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                 std::vector<Unit*> const& champions, Unit* killTarget, uint32 now)
{
    for (Unit* champion : champions)
        if (IsMelee(champion) && MidJump(champion))
            state.airborneMs[champion->GetGUID()] = now;

    std::erase_if(state.walls,
                  [&](auto const& held)
                  {
                      auto const champion = std::ranges::find_if(
                          champions, [&held](Unit* each) { return each->GetGUID() == held.second.champion; });
                      Member const* dk = FindMember(members, held.first);
                      bool const keep = dk && champion != champions.end() &&
                                        KeepsWall(state, bot, members, dk->player, *champion, held.second,
                                                  killTarget, now);
                      if (!keep)
                          state.wallNotes.erase(held.first);

                      return !keep;
                  });

    std::vector<Player*> dks;
    for (Member const& member : members)
        if (!state.walls.contains(member->GetGUID()) && WallDk(state, member.player) &&
            GripReadyIn(member.player, WALL_WALK_MAX_MS))
            dks.push_back(member.player);

    std::ranges::sort(dks, {}, [](Player* dk) { return std::pair(!HasIceDuty(dk), dk->GetGUID().GetRawValue()); });

    for (Player* dk : dks)
    {
        std::vector<Unit*> candidates = champions;
        std::erase_if(candidates,
                      [&](Unit* champion)
                      {
                          return dk->GetExactDist2d(champion) > GRIP_ELECT_REACH ||
                                 std::ranges::any_of(state.walls, [champion](auto const& held)
                                                     { return held.second.champion == champion->GetGUID(); }) ||
                                 !WallVictim(members, dk, champion, VictimIn(members, champion)) ||
                                 !WallGrippable(state, bot, champion, killTarget, now);
                      });
        std::ranges::sort(candidates, {},
                          [&members](Unit* champion)
                          {
                              Member const* victim = VictimIn(members, champion);
                              return std::tuple(!victim->healer, (*victim)->GetHealthPct(),
                                                champion->GetGUID().GetRawValue());
                          });

        for (Unit* champion : candidates)
        {
            std::optional<Position> const stand = WallStand(state, dk, champion, champion->GetVictim(), members);
            if (!stand || !WallWalkFits(dk, champion, *stand))
                continue;

            state.walls[dk->GetGUID()] = {champion->GetGUID(), *stand, now, 0, false};
            state.wallNotes.Set(dk->GetGUID(), champion->GetGUID());
            break;
        }
    }
}

bool WallGripHeld(Player* bot)
{
    WallOrder const order = WallGrip(bot);
    return order.champion && !order.gripped;
}

bool WallGripDue(Player* bot)
{
    WallOrder const order = WallGrip(bot);
    return order.champion && (order.spellId || !order.gripped);
}

bool WalkToWallGrip(ChampionsWalk& walk, Player* bot)
{
    WallOrder const order = WallGrip(bot);
    if (!order.champion)
        return walk.Stop();

    if (order.spellId)
    {
        walk.Stop();
        if (!AiOf(bot)->CastSpell(order.spellId, order.champion))
            return false;

        if (!order.gripped)
            TrackWallGrip(bot, order.champion);

        return true;
    }

    if (bot->GetExactDist2d(&order.stand) <= WALL_AT_STAND)
        return walk.Stop();

    return walk.HeadsFor(order.stand) || walk.WalkTo(order.stand, MovementPriority::MOVEMENT_FORCED);
}
}
