/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperHealers.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <unordered_map>
#include <vector>

#include "DeathwhisperCleave.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float HEAL_TAKE = 35.0f;
constexpr float HEAL_LOOSE = 37.0f;
constexpr float HEAL_KEEP = 38.0f;
constexpr float HEAL_ARRIVED = 1.5f;
constexpr float HEAL_SWEEP = 24.0f;
constexpr float HEAL_SWEEP_STEP = 2.0f;
constexpr float HEAL_PATH_STEP = 1.0f;
constexpr int HEAL_SPOKES = 24;
constexpr size_t HEAL_FLOOR_TRIES = 6;
constexpr float HEAL_SNAP = 0.75f;
constexpr float HEAL_RISE = 3.0f;
constexpr uint32 HEAL_RETRY_MS = 500;
constexpr uint8 LDW_HEAL_FIRST_ENOUGH = 2;
static_assert(HEAL_TAKE < HEAL_LOOSE && HEAL_LOOSE < HEAL_KEEP, "a stand has to clear the reach that sends a healer");

using IcecrownHelpers::PlayerOf;

struct Candidate
{
    float x;
    float y;
    int tier;
    float rank;
    float walk;
};

std::vector<Player*> LiveTanks(Player* bot, LdwState const& state)
{
    std::vector<Player*> tanks;
    for (ObjectGuid const& guid : state.tanks)
        if (Player* tank = PlayerOf(bot, guid))
            if (tank != bot && !IsDominated(tank))
                tanks.push_back(tank);

    return tanks;
}

float Farthest(std::vector<Player*> const& tanks, float x, float y)
{
    float worst = 0.0f;
    for (Player* tank : tanks)
        worst = std::max(worst, tank->GetExactDist2d(x, y));

    return worst;
}

size_t Covered(std::vector<Player*> const& tanks, float x, float y, float reach)
{
    return static_cast<size_t>(std::count_if(tanks.begin(), tanks.end(), [x, y, reach](Player* tank)
                                             { return tank->GetExactDist2d(x, y) <= reach; }));
}

Position Anchor(std::vector<Player*> const& tanks)
{
    Player* a = tanks.front();
    Player* b = tanks.front();
    float apart = 0.0f;
    for (size_t i = 0; i < tanks.size(); ++i)
        for (size_t j = i + 1; j < tanks.size(); ++j)
        {
            float const distance = tanks[i]->GetExactDist2d(tanks[j]);
            if (distance > apart)
            {
                apart = distance;
                a = tanks[i];
                b = tanks[j];
            }
        }

    return Position((a->GetPositionX() + b->GetPositionX()) / 2.0f, (a->GetPositionY() + b->GetPositionY()) / 2.0f,
                    std::max(a->GetPositionZ(), b->GetPositionZ()));
}

bool Rank(std::vector<Player*> const& tanks, size_t coveredNow, Candidate& candidate)
{
    float const worst = Farthest(tanks, candidate.x, candidate.y);
    if (worst <= HEAL_TAKE)
    {
        candidate.tier = 0;
        candidate.rank = 0.0f;
        return true;
    }

    if (worst <= HEAL_LOOSE)
    {
        candidate.tier = 1;
        candidate.rank = worst;
        return true;
    }

    size_t const covered = Covered(tanks, candidate.x, candidate.y, HEAL_TAKE);
    candidate.tier = 2;
    candidate.rank = -static_cast<float>(covered);
    return covered > coveredNow;
}

bool PathClear(std::vector<LdwHazard> const& hazards, Position const& from, float x, float y)
{
    Position const to(x, y, from.GetPositionZ());
    return std::none_of(hazards.begin(), hazards.end(), [&from, &to](LdwHazard const& hazard)
                        { return hazard.pos.GetExactDist2d(to) < hazard.clear ||
                                 EncounterHelpers::SegmentCrossesCircle(from, to, {hazard.pos, hazard.trigger}); });
}

bool SpotClear(std::vector<LdwHazard> const& hazards, std::function<bool(float, float)> const& clearOfCleaves,
               Position const& spot)
{
    float const x = spot.GetPositionX();
    float const y = spot.GetPositionY();
    return clearOfCleaves(x, y) && std::none_of(hazards.begin(), hazards.end(), [x, y](LdwHazard const& hazard)
                                                { return hazard.pos.GetExactDist2d(x, y) < hazard.clear; });
}

Position FindSpot(Player* bot, std::vector<Player*> const& tanks, std::function<bool(float, float)> const& clearOfCleaves,
                  std::vector<LdwHazard> const& hazards)
{
    Position const from = bot->GetPosition();
    Position const anchor = Anchor(tanks);
    size_t const coveredNow = Covered(tanks, from.GetPositionX(), from.GetPositionY(), HEAL_KEEP);
    std::vector<Candidate> candidates;
    auto consider = [&](float x, float y)
    {
        Candidate candidate{x, y, 0, 0.0f, from.GetExactDist2d(x, y)};
        if (Rank(tanks, coveredNow, candidate) && clearOfCleaves(x, y) && PathClear(hazards, from, x, y))
            candidates.push_back(candidate);
    };

    float const length = from.GetExactDist2d(anchor);
    for (float step = HEAL_PATH_STEP; step < length; step += HEAL_PATH_STEP)
        consider(from.GetPositionX() + (anchor.GetPositionX() - from.GetPositionX()) * step / length,
                 from.GetPositionY() + (anchor.GetPositionY() - from.GetPositionY()) * step / length);

    consider(anchor.GetPositionX(), anchor.GetPositionY());
    for (float ring = HEAL_SWEEP_STEP; ring <= HEAL_SWEEP; ring += HEAL_SWEEP_STEP)
        for (int spoke = 0; spoke < HEAL_SPOKES; ++spoke)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * spoke / HEAL_SPOKES;
            consider(anchor.GetPositionX() + ring * std::cos(angle), anchor.GetPositionY() + ring * std::sin(angle));
        }

    std::sort(candidates.begin(), candidates.end(), [](Candidate const& a, Candidate const& b)
              {
                  if (a.tier != b.tier)
                      return a.tier < b.tier;
                  return a.rank != b.rank ? a.rank < b.rank : a.walk < b.walk;
              });

    float const searchZ = std::max(from.GetPositionZ(), anchor.GetPositionZ()) + 1.0f;
    for (size_t i = 0; i < candidates.size() && i < HEAL_FLOOR_TRIES; ++i)
    {
        Position const wanted(candidates[i].x, candidates[i].y, searchZ);
        Position const floor = EncounterHelpers::ValidateFloorPoint(bot, wanted);
        if (floor.GetExactDist2d(wanted) > HEAL_SNAP || std::fabs(floor.GetPositionZ() - anchor.GetPositionZ()) > HEAL_RISE)
            continue;

        if (std::all_of(tanks.begin(), tanks.end(), [&floor](Player* tank)
                        { return tank->IsWithinLOS(floor.GetPositionX(), floor.GetPositionY(), floor.GetPositionZ()); }))
            return floor;
    }

    return Position();
}

bool Yields(Player* bot, LdwState const& state)
{
    return state.ccDuty.count(bot->GetGUID()) || state.cleaveStands.count(bot->GetGUID()) ||
           LdwShadeLeadMs(bot, state).has_value();
}
}

void LdwUpdateHealerStand(PlayerbotAI* botAI, LdwState& state)
{
    Player* bot = botAI->GetBot();
    ObjectGuid const guid = bot->GetGUID();
    if (!bot->IsAlive() || IsDominated(bot) || !PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsTank(bot))
    {
        state.healerStands.erase(guid);
        return;
    }

    if (Yields(bot, state))
    {
        state.healerStands.erase(guid);
        RaidObs::NoteDerived(bot, "ldw.heal", "yield");
        return;
    }

    std::vector<Player*> const tanks = LiveTanks(bot, state);
    if (tanks.empty())
    {
        state.healerStands.erase(guid);
        RaidObs::NoteDerived(bot, "ldw.heal", "in");
        return;
    }

    std::function<bool(float, float)> const clearOfCleaves = LdwClearOfCleaves(bot, state);
    std::vector<LdwHazard> const hazards = LdwHazardsFor(botAI);
    auto const held = state.healerStands.find(guid);
    if (held != state.healerStands.end())
    {
        LdwHealerStand const& stand = held->second;
        if (bot->GetExactDist2d(stand.spot) > HEAL_ARRIVED && SpotClear(hazards, clearOfCleaves, stand.spot) &&
            Farthest(tanks, bot->GetPositionX(), bot->GetPositionY()) > HEAL_TAKE &&
            Covered(tanks, stand.spot.GetPositionX(), stand.spot.GetPositionY(), HEAL_KEEP) >= stand.covers)
        {
            RaidObs::NoteDerived(bot, "ldw.heal", "walk");
            return;
        }

        state.healerStands.erase(held);
    }

    if (Farthest(tanks, bot->GetPositionX(), bot->GetPositionY()) <= HEAL_KEEP)
    {
        RaidObs::NoteDerived(bot, "ldw.heal", "in");
        return;
    }

    uint32 const now = getMSTime();
    auto const tried = state.healerSearchMs.find(guid);
    if (tried != state.healerSearchMs.end() && getMSTimeDiff(tried->second, now) < HEAL_RETRY_MS)
        return;

    Position const spot = FindSpot(bot, tanks, clearOfCleaves, hazards);
    if (LdwIsEmpty(spot))
    {
        state.healerSearchMs[guid] = now;
        RaidObs::NoteDerived(bot, "ldw.heal", "blocked");
        return;
    }

    state.healerSearchMs.erase(guid);
    state.healerStands[guid] = {spot, Covered(tanks, spot.GetPositionX(), spot.GetPositionY(), HEAL_KEEP)};
    RaidObs::NoteDerived(bot, "ldw.heal", "walk");
}

bool LdwHealerWalk(PlayerbotAI* botAI, Position& spot)
{
    LdwState const* state = LiveState(botAI);
    if (!state)
        return false;

    auto const held = state->healerStands.find(botAI->GetBot()->GetGUID());
    if (held == state->healerStands.end())
        return false;

    spot = held->second.spot;
    return true;
}

Player* LdwHealFirst(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LdwBoss(botAI) ? LiveState(botAI) : nullptr;
    if (!state || !bot->IsAlive() || !IsDutyBot(bot) || !IcecrownHelpers::IsHealer(bot) || IsDominated(bot) ||
        state->ccDuty.count(bot->GetGUID()) || LdwShadeLeadMs(bot, *state).has_value())
        return nullptr;

    std::vector<Player*> const members = MembersOnMap(bot);
    std::unordered_map<Player*, size_t> fanatics;
    for (ObjectGuid const& guid : state->adds)
        if (Player* tank = LdwFanaticTank(ObjectAccessor::GetCreature(*bot, guid)))
            ++fanatics[tank];

    Player* best = nullptr;
    size_t bestCount = 0;
    for (auto const& [tank, count] : fanatics)
    {
        if (count < bestCount || (count == bestCount && best && tank->GetHealthPct() >= best->GetHealthPct()))
            continue;

        best = tank;
        bestCount = count;
    }

    if (!best || IsDominated(best) || best->GetHealthPct() >= sPlayerbotAIConfig.AlmostFullHealth ||
        bot->GetExactDist2d(best) > sPlayerbotAIConfig.HealDistance || !bot->IsWithinLOSInMap(best))
        return nullptr;

    uint8 incoming = 0;
    for (Player* member : members)
    {
        Spell const* spell = member != bot ? member->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        SpellInfo const* info = spell ? spell->GetSpellInfo() : nullptr;
        if (info && spell->getState() == SPELL_STATE_PREPARING &&
            spell->m_targets.GetUnitTargetGUID() == best->GetGUID() && info->HasEffect(SPELL_EFFECT_HEAL))
            ++incoming;
    }

    return incoming < LDW_HEAL_FIRST_ENOUGH ? best : nullptr;
}
}
