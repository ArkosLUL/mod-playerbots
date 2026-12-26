/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsBallCyclone.h"

#include <algorithm>
#include <array>
#include <optional>
#include <tuple>

#include "Creature.h"
#include "FactionChampionsBallCommon.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsTargets.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float SIDE_STEP_DEG = 15.0f;
constexpr float SIDE_REANCHOR = 6.0f;
constexpr float CYCLONE_STAND_MARGIN = 2.0f;
constexpr std::array<float, 3> CYCLONE_RINGS = {20.0f, 26.0f, 30.0f};
constexpr float STAND_TRIGGER = 3.0f;
constexpr float STAND_ARRIVE = 1.5f;

bool CastsCyclone(Player* member)
{
    return AiOf(member) && !PlayerbotAI::IsTank(member) && !PlayerbotAI::IsHeal(member) &&
           PlayerbotAI::IsRanged(member) && CycloneBot(member);
}

std::optional<Position> CycloneSpot(BallState const& state, Player* druid, Unit* kill, Unit* healer,
                                    Position const& centre, std::vector<HazardCircle> const& hazards)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_CYCLONE);
    float const reach = (info ? info->GetMaxRange(false, druid) : 0.0f) + druid->GetCombatReach() +
                        healer->GetCombatReach() - CYCLONE_STAND_MARGIN;
    auto const held = state.cycloneStands.find(druid->GetGUID());
    if (held != state.cycloneStands.end() && held->second.kill == kill->GetGUID() &&
        held->second.healer == healer->GetGUID() && healer->GetExactDist2d(&held->second.spot) <= reach &&
        kill->GetExactDist2d(&held->second.spot) <= CYCLONE_RINGS.back() + SIDE_REANCHOR &&
        Clear(held->second.spot, hazards))
        return held->second.spot;

    auto const cost = [&](Position const& spot)
    {
        float const toHealer = healer->GetExactDist2d(&spot);
        if (toHealer > reach)
            return std::tuple(2, toHealer, 0.0f);

        return std::tuple(toHealer <= reach - SIDE_REANCHOR ? 0 : 1, -centre.GetExactDist2d(&spot),
                          druid->GetExactDist2d(&spot));
    };

    Point const out = Toward({centre.GetPositionX(), centre.GetPositionY()}, At(kill));
    std::optional<Position> best;
    for (float ring : CYCLONE_RINGS)
        for (float turn = 0.0f; turn < 360.0f; turn += SIDE_STEP_DEG)
        {
            Position const spot = Along(kill->GetPosition(), Rotate(out, turn), ring);
            if (Clear(spot, hazards) && (!best || cost(spot) < cost(*best)))
                best = spot;
        }

    return best;
}

std::optional<Position> CycloneStandOf(Player* bot)
{
    BallState const* state = BallOf(bot);
    if (!state)
        return std::nullopt;

    auto const stand = state->cycloneStands.find(bot->GetGUID());
    return stand != state->cycloneStands.end() && !HasCcDuty(bot) ? std::optional(stand->second.spot) : std::nullopt;
}
}

void UpdateCycloneStands(BallState& state, Player* bot, std::vector<Player*> const& members)
{
    FactionChampionsState const* fight = LiveChampions(bot);
    Champion const* packHealer = fight && fight->KillTargetOut() ? PackHealer(*fight) : nullptr;
    Unit* healer = packHealer ? AliveCreature(bot, packHealer->guid) : nullptr;
    Unit* kill = healer ? KillTarget(bot) : nullptr;
    std::vector<ObjectGuid> covering;
    if (kill)
    {
        std::vector<HazardCircle> const hazards = AoeClearances(bot);
        for (Player* member : members)
        {
            std::optional<Position> const spot =
                CastsCyclone(member) ? CycloneSpot(state, member, kill, healer, fight->packCentre, hazards)
                                     : std::nullopt;
            if (!spot)
                continue;

            state.cycloneStands[member->GetGUID()] = {kill->GetGUID(), healer->GetGUID(), *spot};
            state.cyclone.Set(member->GetGUID(), healer->GetGUID());
            covering.push_back(member->GetGUID());
        }
    }

    auto const left = [&covering](ObjectGuid guid)
    { return std::ranges::find(covering, guid) == covering.end(); };
    Release(state.cyclone, [&left](ObjectGuid guid, ObjectGuid) { return left(guid); });
    std::erase_if(state.cycloneStands, [&left](auto const& stand) { return left(stand.first); });
}

bool CycloneStandDue(Player* bot)
{
    std::optional<Position> const stand = CycloneStandOf(bot);
    return stand && AiOf(bot)->CanMove() && !InAoe(bot) && bot->GetExactDist2d(&*stand) > STAND_TRIGGER;
}

bool WalkToCycloneStand(ChampionsWalk& walk, Player* bot)
{
    std::optional<Position> const stand = CycloneStandOf(bot);
    return stand && bot->GetExactDist2d(&*stand) > STAND_ARRIVE ? walk.Take(*stand) : walk.Stop();
}
}
