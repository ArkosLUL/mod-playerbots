/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCECOMMON_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSDEFENCECOMMON_H

#include <algorithm>
#include <vector>

#include "FactionChampionsDefenceState.h"
#include "ObjectAccessor.h"

class Aura;

namespace ToCFactionChampionsFight
{
constexpr float BLADESTORM_RADIUS = 8.0f;

constexpr float GRIP_ELECT_REACH = 50.0f;

constexpr uint32 GRIP_BEARINGS = 16;
constexpr float GRIP_KEEP_RANGE = 29.0f;
constexpr uint32 GRIP_DUTY_MS = 8000;

constexpr uint32 GRIP_READY_SLACK_MS = 1000;

constexpr float CHAINS_OF_ICE_RANGE = 20.0f;

constexpr int32 ICE_RECAST_LEFT_MS = 4000;

constexpr uint32 FOCUS_PREEMPT_CHAMPIONS = 4;

struct Member
{
    Player* player = nullptr;
    bool healer = false;

    explicit operator bool() const { return player != nullptr; }
    Player* operator->() const { return player; }
};

std::vector<Member> Members(Player* bot);
void SortByRole(std::vector<Member>& members, bool healersFirst);
void SortByNeed(std::vector<Member>& members);
Member const* FindMember(std::vector<Member> const& members, ObjectGuid guid);
Member const* VictimIn(std::vector<Member> const& members, Unit* champion);

bool LastsAtLeast(Aura const* aura, int32 ms);
bool MidCast(Player* player);
bool FreeToAct(Player* player);
bool IsTankMember(Player* player);
bool HasIceDuty(Player* player);
bool IceAssigned(std::vector<Member> const& members, Unit* champion);

Position RingSpot(Unit* centre, float distance, uint32 bearing);
bool ClearOfHazards(FactionChampionsDefenceState const& state, Position const& spot);
bool Guarded(FactionChampionsDefenceState const& state, Unit* champion);

bool GripLands(Unit* target);
bool GripReadyIn(Player* dk, uint32 walkMs = 0);
bool SnareImmune(Unit* champion);
bool OwnChainsHold(Player* dk, Unit* champion, uint32 spareMs = 0);
bool FrostRuneReady(Player* dk);
bool ChainsReach(Player* dk, Unit* champion);
bool CanChain(Player* dk, Unit* champion);

template <class Take>
void NearestTakes(std::vector<Player*>& pool, Unit* target, Take const& take)
{
    std::ranges::stable_sort(pool, {}, [target](Player* player) { return player->GetExactDist2d(target); });
    auto const taker = std::ranges::find_if(pool, take);
    if (taker != pool.end())
        pool.erase(taker);
}

template <class Spell>
SpellAt<Spell> LiveDuty(Player* bot, Duties<Spell> FactionChampionsDefenceState::*duties, bool alive = true)
{
    FactionChampionsDefenceState const* state = DefenceOf(bot);
    if (!state)
        return {};

    auto const duty = (state->*duties).find(bot->GetGUID());
    Unit* target =
        duty != (state->*duties).end() ? ObjectAccessor::GetUnit(*bot, duty->second.target) : nullptr;
    return target && target->IsAlive() == alive ? SpellAt<Spell>{target, duty->second.spell} : SpellAt<Spell>{};
}
}

#endif
