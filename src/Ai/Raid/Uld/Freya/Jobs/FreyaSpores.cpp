/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FreyaSpores.h"

#include <algorithm>
#include <functional>

#include "Creature.h"
#include "FreyaBurn.h"
#include "FreyaHazards.h"
#include "Playerbots.h"

namespace UldFreya
{
namespace
{
constexpr float ULDUAR_FREYA_SPORE_SEARCH_RADIUS = 40.0f;
constexpr uint32 ULDUAR_FREYA_SPORE_CROWD = 6;
constexpr float ULDUAR_FREYA_NATURES_FURY_RADIUS = 8.0f;
constexpr float ULDUAR_FREYA_NATURES_FURY_CLEAR = 11.0f;

Position StandAt(Player* bot, Creature* spore) { return SporeStand(*bot, *spore, ULDUAR_FREYA_SPORE_STAND_RANGE); }

auto Unbombed(Player* bot)
{
    return [bot, bombs = Bombs(bot, ULDUAR_FREYA_SPORE_SEARCH_RADIUS + ULDUAR_FREYA_NATURE_BOMB_AVOID_RADIUS,
                               ULDUAR_FREYA_NATURE_BOMB_AVOID_RADIUS)](Creature* spore)
    { return !WalkBombed(bot, StandAt(bot, spore), bombs); };
}

Creature* SporeToTake(Player* bot)
{
    auto const unbombed = Unbombed(bot);
    if (ViewOf(bot).melee && !TakesFreyaInBurn(bot))
    {
        Creature* parked = ConservatorSpore(bot, Hostile(bot, NPC_ANCIENT_CONSERVATOR));
        if (parked && unbombed(parked))
            return parked;
    }

    std::vector<Creature*> open = Spores(bot);
    std::erase_if(open, std::not_fn(unbombed));
    std::ranges::sort(open, {}, [bot](Creature* spore) { return bot->GetDistance2d(spore); });

    Hazards const beams = Beams(bot, ULDUAR_FREYA_HAZARD_SEARCH_RADIUS, ULDUAR_FREYA_SPORE_RADIUS);
    auto const clean = [&](Creature* spore) { return Clear(*spore, beams); };
    auto const roomy = [&](Creature* spore)
    { return clean(spore) && OthersNear(bot, *spore, ULDUAR_FREYA_SPORE_RADIUS).size() < ULDUAR_FREYA_SPORE_CROWD; };
    auto pick = std::ranges::find_if(open, roomy);
    if (pick == open.end())
        pick = std::ranges::find_if(open, clean);

    if (pick == open.end())
        pick = open.begin();

    return pick != open.end() ? *pick : nullptr;
}

Creature* FuryShelter(Player* bot)
{
    auto const unbombed = Unbombed(bot);
    return Lowest(
        Spores(bot),
        [&](Creature* spore)
        { return OthersNear(bot, *spore, ULDUAR_FREYA_NATURES_FURY_RADIUS).empty() && unbombed(spore); },
        [bot](Creature* spore) { return bot->GetDistance2d(spore); });
}
}

Creature* ConservatorSpore(Player* bot, Unit* conservator)
{
    if (!conservator)
        return nullptr;

    return Lowest(
        CreaturesAround(bot, conservator, ULDUAR_FREYA_SPORE_SEARCH_RADIUS, {NPC_HEALTHY_SPORE}),
        [](Creature*) { return true; }, [conservator](Creature* spore) { return spore->GetExactDist2d(conservator); });
}

Position SporeStand(Position const& from, Position const& spore, float range)
{
    float const distance = from.GetExactDist2d(spore);
    float const ratio = distance <= range ? 1.0f : range / distance;
    return Position(spore.GetPositionX() + (from.GetPositionX() - spore.GetPositionX()) * ratio,
                    spore.GetPositionY() + (from.GetPositionY() - spore.GetPositionY()) * ratio, spore.GetPositionZ());
}

std::optional<Position> StandToWalkTo(Player* bot)
{
    if (!ViewOf(bot).freya || ViewOf(bot).tank)
        return std::nullopt;

    if (std::optional<Position> const burnSpot = BurnMeleeSpot(bot))
        return OffBurnSpot(bot, *burnSpot) ? burnSpot : std::nullopt;

    if (bot->HasAura(SPELL_POTENT_PHEROMONES) || !Hostile(bot, NPC_ANCIENT_CONSERVATOR))
        return std::nullopt;

    Creature* spore = SporeToTake(bot);
    if (!spore || bot->GetExactDist2d(spore) <= ULDUAR_FREYA_SPORE_RADIUS - 1.0f)
        return std::nullopt;

    return StandAt(bot, spore);
}

bool WalkToSpore(RaidWalkAction& walk, Player* bot)
{
    std::optional<Position> const stand = StandToWalkTo(bot);
    return stand && walk.MoveTo(bot->GetMapId(), stand->GetPositionX(), stand->GetPositionY(), stand->GetPositionZ(),
                                false, false, false, true, MovementPriority::MOVEMENT_COMBAT);
}

bool FuryNearRaid(Player* bot)
{
    return ViewOf(bot).freya && !ViewOf(bot).tank &&
           (bot->HasAura(SPELL_NATURES_FURY_10) || bot->HasAura(SPELL_NATURES_FURY_25)) &&
           !OthersNear(bot, *bot, ULDUAR_FREYA_NATURES_FURY_RADIUS).empty();
}

bool CarryFuryAway(RaidWalkAction& walk, Player* bot)
{
    if (!FuryNearRaid(bot))
        return false;

    FreyaHop& hop = MemoryOf(bot).fury;
    if (CannotWalk(bot))
        return Drop(hop);

    if (Hopping(bot, hop) && OthersNear(bot, hop.spot, ULDUAR_FREYA_NATURES_FURY_RADIUS).empty())
        return true;

    Creature* shelter = FuryShelter(bot);
    if (shelter && bot->GetExactDist2d(shelter) > ULDUAR_FREYA_SPORE_STAND_RANGE)
        return HopTo(walk, bot, hop, StandAt(bot, shelter));

    Hazards hazards = Bombs(bot, ULDUAR_FREYA_HAZARD_SEARCH_RADIUS);
    for (Player* ally : OthersNear(bot, *bot, ULDUAR_FREYA_HAZARD_SEARCH_RADIUS))
        hazards.emplace_back(ally->GetPosition(), ULDUAR_FREYA_NATURES_FURY_CLEAR);

    FreyaSweep sweep(bot);
    sweep.Or(hazards);
    return HopTo(walk, bot, hop, sweep.spot);
}
}
