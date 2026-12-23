/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FreyaBurn.h"

#include "Creature.h"
#include "FreyaHazards.h"
#include "FreyaSpores.h"
#include "FreyaState.h"
#include "GameObject.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "UldScripts.h"
#include "Unit.h"

#include <algorithm>
#include <cmath>
#include <list>
#include <vector>

using namespace EncounterHelpers;

namespace UldFreya
{
namespace
{
constexpr uint32 BURN_SCAN_MS = 250;
constexpr float BURN_SEARCH_RADIUS = 80.0f;
constexpr float SPORE_PILE_RADIUS = 2.5f;

constexpr float TANK_PAST_SPORE = 5.0f;
constexpr float BOSS_PARKED_RANGE = 4.5f;
constexpr float SPORE_COVER_RANGE = 5.5f;
constexpr float COVER_STAND_RANGE = 5.0f;

constexpr float SPORE_SERVES_FREYA_RANGE = 12.0f;
constexpr uint32 SPORE_DRAG_MS = 6000;

constexpr float MELEE_FLANK_RANGE = 3.5f;
constexpr float MELEE_FLANK_ANGLE = static_cast<float>(M_PI) * 0.65f;

struct BurnField
{
    bool conservator = false;
    bool otherAdds = false;
    std::vector<Creature*> spores;
    std::vector<Position> beams;
    std::vector<Position> bombs;

    bool Covers(Position const& spot) const
    {
        for (Creature* spore : spores)
            if (spore->GetExactDist2d(&spot) <= SPORE_PILE_RADIUS)
                return true;

        return false;
    }

    uint32 Rank(Position const& spot) const
    {
        for (Position const& bomb : bombs)
            if (bomb.GetExactDist2d(&spot) < ULDUAR_FREYA_NATURE_BOMB_CLEAR_RADIUS)
                return 0;

        for (Position const& beam : beams)
            if (beam.GetExactDist2d(&spot) < ULDUAR_FREYA_UNSTABLE_SUN_BEAM_RADIUS)
                return 1;

        return 2;
    }
};

BurnField ReadBurnField(Unit* freya)
{
    BurnField field;

    static std::vector<uint32> const entries = {NPC_ANCIENT_CONSERVATOR,  NPC_DETONATING_LASHER, NPC_SNAPLASHER,
                                                NPC_STORM_LASHER,         NPC_ANCIENT_WATER_SPIRIT, NPC_HEALTHY_SPORE,
                                                NPC_FREYA_SUN_BEAM,       NPC_FREYA_UNSTABLE_SUN_BEAM};

    std::list<Creature*> found;
    freya->GetCreatureListWithEntryInGrid(found, entries, BURN_SEARCH_RADIUS);
    for (Creature* unit : found)
    {
        if (!unit || !unit->IsAlive())
            continue;

        switch (unit->GetEntry())
        {
            case NPC_ANCIENT_CONSERVATOR:
                field.conservator = true;
                break;
            case NPC_HEALTHY_SPORE:
                if (unit->HasAura(SPELL_SPORE_AUTO_GROW))
                    field.spores.push_back(unit);
                break;
            case NPC_FREYA_SUN_BEAM:
            case NPC_FREYA_UNSTABLE_SUN_BEAM:
                field.beams.push_back(unit->GetPosition());
                break;
            default:
                field.otherAdds = true;
                break;
        }
    }

    std::list<GameObject*> bombs;
    freya->GetGameObjectListWithEntryInGrid(bombs, GOBJECT_NATURE_BOMB, BURN_SEARCH_RADIUS);
    for (GameObject* bomb : bombs)
        if (bomb)
            field.bombs.push_back(bomb->GetPosition());

    return field;
}

bool FreyaServedBy(Unit* freya, Position const& spore)
{
    return !freya->isMoving() && freya->GetExactDist2d(&spore) <= SPORE_SERVES_FREYA_RANGE;
}

void UpdateBurnSpore(FreyaBurnState& burn, Unit* freya, BurnField const& field)
{
    Position const& spore = burn.spore.Get();

    bool const served = burn.sporeMs && FreyaServedBy(freya, spore);
    if (served)
        burn.apart = false;

    bool const leftBehind =
        burn.sporeMs && GetMSTimeDiffToNow(burn.sporeMs) >= SPORE_DRAG_MS && !freya->isMoving() && !served;

    uint32 const rank = burn.sporeMs && field.Covers(spore) ? field.Rank(spore) : 0;
    if (rank == 2 && !leftBehind)
        return;

    Creature* best = nullptr;
    uint32 bestRank = 0;
    for (Creature* candidate : field.spores)
    {
        if (leftBehind && freya->GetExactDist2d(candidate) > SPORE_SERVES_FREYA_RANGE)
            continue;

        uint32 const candidateRank = field.Rank(candidate->GetPosition());
        if (!candidateRank || candidateRank < bestRank)
            continue;

        if (!best || candidateRank > bestRank || candidate->GetGUID().GetCounter() > best->GetGUID().GetCounter())
        {
            best = candidate;
            bestRank = candidateRank;
        }
    }

    if (leftBehind && !best)
        burn.apart = true;

    if (best && (leftBehind || bestRank > rank))
    {
        burn.spore = Position(best->GetPositionX(), best->GetPositionY(), best->GetPositionZ());
        burn.sporeMs = getMSTime();
        return;
    }

    if (!rank)
    {
        burn.spore = Position();
        burn.sporeMs = 0;
    }
}

bool IsOffBurnStand(PlayerbotAI* botAI, Position const& spot)
{
    Player* bot = botAI->GetBot();
    Position const spore = GetFreyaBurnSpore(botAI);
    if (bot->GetExactDist2d(&spore) > SPORE_COVER_RANGE)
        return true;

    Unit* freya = GetFreyaScanUnitByEntry(botAI, NPC_FREYA);
    if (!freya || !FreyaServedBy(freya, spore))
        return false;

    if (!bot->IsWithinMeleeRange(freya))
        return true;

    return freya->GetExactDist2d(&spore) <= BOSS_PARKED_RANGE && freya->HasInArc(static_cast<float>(M_PI), bot) &&
           bot->GetExactDist2d(&spot) > 1.0f;
}
}  // namespace

void UpdateFreyaBurn(FreyaBurnState& burn, Unit* freya)
{
    if (burn.scanMs && GetMSTimeDiffToNow(burn.scanMs) < BURN_SCAN_MS)
        return;

    burn.scanMs = getMSTime();

    Aura const* attuned = freya->GetAura(SPELL_ATTUNED_TO_NATURE);
    burn.stacks = attuned ? attuned->GetStackAmount() : 0;

    if (burn.stacks < ULDUAR_FREYA_STACKS_WITH_A_WAVE_TO_COME)
    {
        BurnField const field = ReadBurnField(freya);
        if (field.conservator && !field.otherAdds)
        {
            burn.burning = true;
            UpdateBurnSpore(burn, freya, field);
            return;
        }
    }

    burn.burning = false;
    burn.apart = false;
    burn.spore = Position();
    burn.sporeMs = 0;
}

bool IsFreyaBurn(PlayerbotAI* botAI)
{
    FreyaBurnState const* burn = FreyaBurnStateOf(botAI);
    return burn && burn->burning;
}

bool TakesFreyaInBurn(PlayerbotAI* botAI)
{
    FreyaBurnState const* burn = FreyaBurnStateOf(botAI);
    return burn && burn->burning && !(burn->apart && PlayerbotAI::IsMelee(botAI->GetBot()));
}

Position GetFreyaBurnSpore(PlayerbotAI* botAI)
{
    FreyaBurnState const* burn = FreyaBurnStateOf(botAI);
    return burn && burn->burning ? burn->spore.Get() : Position();
}

bool IsFreyaBurnBossParked(Player* tank, Unit* boss, Position const& spore)
{
    return boss->GetExactDist2d(&spore) <= BOSS_PARKED_RANGE && tank->GetExactDist2d(&spore) <= SPORE_COVER_RANGE;
}

Position GetFreyaBurnTankSpot(Player* tank, Unit* boss, Position const& spore)
{
    float const angle = boss->GetAngle(&spore);
    Position const wanted(spore.GetPositionX() + TANK_PAST_SPORE * std::cos(angle),
                          spore.GetPositionY() + TANK_PAST_SPORE * std::sin(angle), spore.GetPositionZ());

    Position const floor = ValidateStaticFloorPoint(tank, wanted);
    return floor.GetExactDist2d(&spore) <= SPORE_COVER_RANGE ? floor : spore;
}

bool IsFreyaBurnTankSpotOpen(PlayerbotAI* botAI, Position const& spot)
{
    Player* bot = botAI->GetBot();
    float const walk = bot->GetExactDist2d(&spot);

    if (IsFreyaWalkBombed(bot->GetPosition(), spot,
                          GetFreyaNatureBombPositions(bot, walk + ULDUAR_FREYA_NATURE_BOMB_AVOID_RADIUS)))
        return false;

    for (Position const& beam : GetFreyaSunBeamPositions(botAI, walk + ULDUAR_FREYA_UNSTABLE_SUN_BEAM_RADIUS))
        if (beam.GetExactDist2d(&spot) < ULDUAR_FREYA_UNSTABLE_SUN_BEAM_RADIUS)
            return false;

    return true;
}

Position GetFreyaBurnMeleeSpot(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (PlayerbotAI::IsTank(bot) || !PlayerbotAI::IsMelee(bot))
        return Position();

    FreyaBurnState const* burn = FreyaBurnStateOf(botAI);
    if (!burn || !burn->burning || !burn->sporeMs)
        return Position();

    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* freya = GetFreyaScanUnitByEntry(botAI, NPC_FREYA);
    if (!freya || freya->GetVictim() == bot || AI_VALUE(Unit*, "current target") != freya)
        return Position();

    if (bot->HasAura(SPELL_NATURES_FURY_10) || bot->HasAura(SPELL_NATURES_FURY_25))
        return Position();

    Position const spore = burn->spore.Get();
    for (Position const& beam : GetFreyaSunBeamPositions(botAI, ULDUAR_FREYA_HAZARD_SEARCH_RADIUS))
        if (beam.GetExactDist2d(&spore) < ULDUAR_FREYA_UNSTABLE_SUN_BEAM_RADIUS)
            return Position();

    if (!FreyaServedBy(freya, spore))
        return GetMSTimeDiffToNow(burn->sporeMs) < SPORE_DRAG_MS || freya->isMoving()
                   ? GetFreyaSporeStand(bot->GetPosition(), spore, ULDUAR_FREYA_SPORE_STAND_RANGE)
                   : Position();

    float const off = freya->GetExactDist2d(&spore);
    if (off > BOSS_PARKED_RANGE)
        return GetFreyaSporeStand(freya->GetPosition(), spore, std::min(COVER_STAND_RANGE, off - MELEE_FLANK_RANGE));

    Position best;
    for (float const side : {MELEE_FLANK_ANGLE, -MELEE_FLANK_ANGLE})
    {
        float const angle = freya->GetOrientation() + side;
        Position const flank = GetFreyaSporeStand(Position(freya->GetPositionX() + MELEE_FLANK_RANGE * std::cos(angle),
                                                           freya->GetPositionY() + MELEE_FLANK_RANGE * std::sin(angle),
                                                           freya->GetPositionZ()),
                                                  spore, COVER_STAND_RANGE);
        if (best == Position() || bot->GetExactDist2d(&flank) < bot->GetExactDist2d(&best))
            best = flank;
    }

    return best;
}

bool IsFreyaBurnMeleeDue(PlayerbotAI* botAI, Position const& spot)
{
    Player* bot = botAI->GetBot();
    return IsOffBurnStand(botAI, spot) &&
           !IsFreyaWalkBombed(bot->GetPosition(), spot,
                              GetFreyaNatureBombPositions(
                                  bot, bot->GetExactDist2d(&spot) + ULDUAR_FREYA_NATURE_BOMB_AVOID_RADIUS));
}

bool IsFreyaBurnMeleeStanding(PlayerbotAI* botAI) { return GetFreyaBurnMeleeSpot(botAI) != Position(); }

bool IsFreyaBurnReachHeld(PlayerbotAI* botAI)
{
    Position const spot = GetFreyaBurnMeleeSpot(botAI);
    if (spot == Position())
        return false;

    Unit* freya = GetFreyaScanUnitByEntry(botAI, NPC_FREYA);
    return IsFreyaBurnMeleeDue(botAI, spot) || !freya || !FreyaServedBy(freya, GetFreyaBurnSpore(botAI));
}

bool IsFreyaBurnTankStanding(PlayerbotAI* botAI) { return GetFreyaBurnSpore(botAI) != Position(); }
}
