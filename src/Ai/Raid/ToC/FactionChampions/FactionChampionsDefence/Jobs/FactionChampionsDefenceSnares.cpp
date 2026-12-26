/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceSnares.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <tuple>

#include "FactionChampionsBallKite.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsTargets.h"
#include "ToCData.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float PIERCING_HOWL_RADIUS = 10.0f;

constexpr float CONCUSSIVE_SHOT_RANGE = 35.0f;
constexpr float FROST_SHOCK_RANGE = 25.0f;
constexpr uint32 SPELL_HAMSTRING = 1715;
constexpr uint32 SPELL_PIERCING_HOWL = 12323;

constexpr float ICE_STAND = 15.0f;
constexpr float ICE_REPLAN = 3.0f;
constexpr float ICE_ARRIVE = 2.0f;
constexpr uint32 SPELL_WING_CLIP = 2974;
constexpr uint32 SPELL_CONCUSSIVE_SHOT = 5116;
constexpr std::array<uint32, 7> FROST_SHOCK_RANKS = {49236, 49235, 25464, 10473, 10472, 8058, 8056};

uint32 ReadySnare(Player* snarer, Unit* champion)
{
    auto const ready = [snarer](bool reached, uint32 spellId)
    { return reached && SpellReady(snarer, spellId) ? spellId : 0; };
    bool const inMelee = snarer->IsWithinMeleeRange(champion);
    switch (snarer->getClass())
    {
        case CLASS_WARRIOR:
            if (uint32 const hamstring = ready(inMelee, SPELL_HAMSTRING))
                return hamstring;

            return ready(snarer->GetExactDist2d(champion) <= PIERCING_HOWL_RADIUS, SPELL_PIERCING_HOWL);
        case CLASS_DEATH_KNIGHT:
            return CanChain(snarer, champion) ? SPELL_CHAINS_OF_ICE : 0;
        case CLASS_HUNTER:
            return inMelee ? ready(true, SPELL_WING_CLIP)
                           : ready(snarer->IsWithinCombatRange(champion, CONCUSSIVE_SHOT_RANGE),
                                   SPELL_CONCUSSIVE_SHOT);
        case CLASS_SHAMAN:
            return ready(snarer->IsWithinCombatRange(champion, FROST_SHOCK_RANGE),
                         FirstKnownRank(snarer, FROST_SHOCK_RANKS));
        default:
            return 0;
    }
}

Unit* IceDue(Player* bot)
{
    Unit* champion = IceTarget(bot);
    bool const due = champion && !OwnChainsHold(bot, champion) && Lands(SPELL_CHAINS_OF_ICE, champion) &&
                     !SnareImmune(champion) && !MidJump(champion) &&
                     !champion->HasUnitState(UNIT_STATE_LOST_CONTROL) && !IsCcProtected(bot, champion);
    return due ? champion : nullptr;
}
}

void UpdateSnares(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                  std::vector<Unit*> const& champions)
{
    state.snares.clear();

    struct Needy
    {
        Unit* champion;
        bool healerVictim;
        float victimHealth;
    };

    std::vector<Needy> needy;
    for (Unit* champion : champions)
    {
        if (!IsMelee(champion) || champion->HasUnitState(UNIT_STATE_LOST_CONTROL) ||
            champion->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED) || SnareImmune(champion))
            continue;

        Member const* victim = VictimIn(members, champion);
        if (victim && KitesFrom(victim->player, champion))
            needy.push_back({champion, victim->healer, (*victim)->GetHealthPct()});
        else if (ChampionIs(bot, champion, &Champion::escapee))
            needy.push_back({champion, false, 100.0f});
    }

    if (needy.empty())
        return;

    std::ranges::sort(needy, {},
                      [](Needy const& entry)
                      {
                          return std::tuple(!entry.healerVictim, entry.victimHealth,
                                            entry.champion->GetGUID().GetRawValue());
                      });

    std::vector<Player*> snarers;
    for (Member const& member : members)
        if (!member.healer && member->GetGUID() != state.grip.dk && !state.walls.contains(member->GetGUID()) &&
            FreeToAct(member.player) && AiOf(member.player) && !HasIceDuty(member.player))
            snarers.push_back(member.player);

    for (Needy const& entry : needy)
        NearestTakes(snarers, entry.champion,
                     [&state, champion = entry.champion](Player* snarer)
                     {
                         uint32 const spellId = ReadySnare(snarer, champion);
                         if (!spellId || !Lands(spellId, champion) || !snarer->IsWithinLOSInMap(champion))
                             return false;

                         state.snares[snarer->GetGUID()] = {champion->GetGUID(), spellId};
                         return true;
                     });
}

SpellAt<uint32> SnareOrder(Player* bot) { return LiveDuty(bot, &FactionChampionsDefenceState::snares); }

SpellAt<uint32> IceChains(Player* bot)
{
    Unit* champion = IceDue(bot);
    return champion && FreeToAct(bot) && CanChain(bot, champion) ? SpellAt<uint32>{champion, SPELL_CHAINS_OF_ICE}
                                                                 : SpellAt<uint32>{};
}

std::optional<Position> IceReach(Player* bot)
{
    Unit* champion = IceDue(bot);
    FactionChampionsDefenceState const* state = champion ? DefenceOf(bot) : nullptr;
    if (!state || !InControl(bot) || bot->HasAuraType(SPELL_AURA_MOD_ROOT) || !FrostRuneReady(bot) ||
        ChainsReach(bot, champion))
        return std::nullopt;

    float const base = champion->GetAngle(bot);
    for (float turn : {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f})
    {
        float const angle = base + turn * static_cast<float>(M_PI) / 180.0f;
        Position const spot(champion->GetPositionX() + ICE_STAND * std::cos(angle),
                            champion->GetPositionY() + ICE_STAND * std::sin(angle), champion->GetPositionZ());
        if (ARENA_CENTER.GetExactDist2d(spot) <= ARENA_FLOOR_RADIUS && ClearOfHazards(*state, spot))
            return bot->GetExactDist2d(&spot) > ICE_ARRIVE ? std::optional(spot) : std::nullopt;
    }

    return std::nullopt;
}

bool WalkToIceReach(ChampionsWalk& walk, Player* bot)
{
    std::optional<Position> const stand = IceReach(bot);
    if (!stand)
        return walk.Stop();

    LastMovement& last = walk.Booked();
    return walk.HeadsFor(*stand) ||
           (bot->isMoving() && stand->GetExactDist2d(last.lastMoveShort.GetPositionX(),
                                                     last.lastMoveShort.GetPositionY()) < ICE_REPLAN) ||
           walk.Rebook(*stand, std::min(last.priority, MovementPriority::MOVEMENT_NORMAL),
                       MovementPriority::MOVEMENT_COMBAT);
}
}
