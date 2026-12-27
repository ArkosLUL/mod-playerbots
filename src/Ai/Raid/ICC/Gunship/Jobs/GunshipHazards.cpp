/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipHazards.h"

#include <algorithm>
#include <cmath>

#include "GunshipCannons.h"
#include "GunshipJumps.h"
#include "GunshipState.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "Timer.h"
#include "Transport.h"

namespace IccGunship
{
namespace
{
constexpr float GSB_HAZARD_SCAN = 80.0f;
constexpr float DODGE_STEP = 1.5f;
constexpr float DODGE_SWEEP = 12.0f;
constexpr uint32 DODGE_HEADINGS = 16;
constexpr float DETOUR_STEP = 3.0f;
constexpr float DETOUR_MAX_EXTRA = 10.0f;

struct DeckBox
{
    float minX;
    float maxX;
    float minY;
    float maxY;
};
constexpr DeckBox SKYBREAKER_BOX{-31.0f, 10.0f, -21.0f, 15.0f};
constexpr DeckBox ORGRIMS_HAMMER_BOX{-13.0f, 30.0f, -21.0f, 27.0f};

struct GsbHazard
{
    Position pos;
    float reach;
    char const* kind;
    bool landing;
};

void NoteArtillery(GsbState& state, Player* bot, Creature* mortar, Position const& dest)
{
    Position& noted = state.notedCasts[mortar->GetGUID()];
    if (noted.GetExactDist2d(dest) < 0.5f)
        return;

    noted = dest;
    RaidObs::NoteHazardCircle(bot->GetMap(), SPELL_GSB_ROCKET_ARTILLERY, dest, GSB_ARTILLERY_RADIUS, 10000);
}

std::vector<GsbHazard> BuildHazards(PlayerbotAI* botAI)
{
    std::vector<GsbHazard> hazards;
    Player* bot = botAI->GetBot();
    GsbState const* state = StateOf(bot);
    if (!state || !GsbLive(botAI))
        return hazards;

    for (ObjectGuid const& guid : state->mortars)
    {
        Creature* mortar = AliveCreature(bot, guid);
        Spell* cast = mortar ? mortar->FindCurrentSpellBySpellId(SPELL_GSB_ROCKET_ARTILLERY) : nullptr;
        if (!cast || !cast->m_targets.HasDst())
            continue;

        hazards.push_back({*cast->m_targets.GetDstPos(), GSB_ARTILLERY_RADIUS, "rocket", false});
    }

    for (Position const& marker :
         EncounterHelpers::GetDynamicObjectPositions(bot, GSB_HAZARD_SCAN, SPELL_GSB_ARTILLERY_MARKER))
        hazards.push_back({marker, GSB_ARTILLERY_RADIUS, "rocket", true});

    for (Position const& pitch :
         EncounterHelpers::GetDynamicObjectPositions(bot, GSB_HAZARD_SCAN, SPELL_GSB_BURNING_PITCH))
        hazards.push_back({pitch, GSB_PITCH_RADIUS + bot->GetCombatReach(), "pitch", true});

    return hazards;
}

std::vector<GsbHazard> const& HazardsNow(PlayerbotAI* botAI)
{
    struct Memo
    {
        ObjectGuid bot;
        uint32 ms = 0;
        std::vector<GsbHazard> hazards;
    };
    thread_local Memo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.bot != bot->GetGUID() || memo.ms != now)
    {
        memo.bot = bot->GetGUID();
        memo.ms = now;
        memo.hazards = BuildHazards(botAI);
    }

    return memo.hazards;
}

GsbHazard const* HazardWithin(PlayerbotAI* botAI, float margin)
{
    Player* bot = botAI->GetBot();
    for (GsbHazard const& hazard : HazardsNow(botAI))
        if (hazard.landing && bot->GetExactDist2d(hazard.pos) < hazard.reach + margin)
            return &hazard;

    return nullptr;
}

bool CanDodge(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    if (!side || !bot->IsAlive() || bot->GetVehicle() || !GsbLive(botAI) || GsbInFlight(botAI) ||
        GsbSeatFirst(botAI))
        return false;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    return deck == GsbDeck::Home || deck == GsbDeck::Enemy;
}
}

bool ClearOf(std::vector<EncounterHelpers::HazardCircle> const& hazards, float x, float y, float margin)
{
    return std::none_of(hazards.begin(), hazards.end(), [x, y, margin](EncounterHelpers::HazardCircle const& hazard)
                        { return hazard.first.GetExactDist2d(x, y) < hazard.second + margin; });
}

bool SweepDeck(Player* bot, GsbDeck deck, std::vector<EncounterHelpers::HazardCircle> const& hazards, float margin,
               Position const& prefer, Position& spot)
{
    for (float radius = DODGE_STEP; radius <= DODGE_SWEEP; radius += DODGE_STEP)
    {
        bool found = false;
        float best = 0.0f;
        for (uint32 heading = 0; heading < DODGE_HEADINGS; ++heading)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * heading / DODGE_HEADINGS;
            float const x = bot->GetPositionX() + radius * std::cos(angle);
            float const y = bot->GetPositionY() + radius * std::sin(angle);
            float const z = bot->GetPositionZ();
            if (!ClearOf(hazards, x, y, margin) || !GsbOnDeck(bot, deck, x, y, z))
                continue;

            float const score = prefer.GetExactDist2d(x, y);
            if (!found || score < best)
            {
                spot = Position(x, y, z);
                best = score;
                found = true;
            }
        }

        if (found)
            return true;
    }

    return false;
}

bool SpotCovered(PlayerbotAI* botAI, Position const& spot)
{
    for (GsbHazard const& hazard : HazardsNow(botAI))
        if (spot.GetExactDist2d(hazard.pos) < hazard.reach + GSB_DODGE_CLEAR_MARGIN)
            return true;

    return false;
}

bool SpotUnderRocket(PlayerbotAI* botAI, Position const& spot)
{
    return !ClearOf(GsbHazards(botAI, false), spot.GetPositionX(), spot.GetPositionY(), GSB_DODGE_TRIGGER_MARGIN);
}

bool GsbWalkLeg(PlayerbotAI* botAI, Position const& end, Position const* inFlight, Position& leg)
{
    Player* bot = botAI->GetBot();
    std::vector<EncounterHelpers::HazardCircle> circles = GsbHazards(botAI, false);
    for (EncounterHelpers::HazardCircle& circle : circles)
        circle.second += GSB_DODGE_TRIGGER_MARGIN;

    auto const clear = [&circles](Position const& from, Position const& to)
    {
        return std::none_of(circles.begin(), circles.end(), [&from, &to](EncounterHelpers::HazardCircle const& circle)
                            { return EncounterHelpers::SegmentCrossesCircle(from, to, circle); });
    };

    Position const here = bot->GetPosition();
    if (clear(here, end))
    {
        leg = end;
        return true;
    }

    if (inFlight && clear(here, *inFlight) && clear(*inFlight, end))
    {
        leg = *inFlight;
        return true;
    }

    GsbSide const* side = GsbSideOf(bot);
    if (!side)
        return false;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    float best = here.GetExactDist2d(end) + DETOUR_MAX_EXTRA;
    bool found = false;
    for (float radius = DETOUR_STEP; radius <= DODGE_SWEEP; radius += DETOUR_STEP)
        for (uint32 heading = 0; heading < DODGE_HEADINGS; ++heading)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * heading / DODGE_HEADINGS;
            Position const via(here.GetPositionX() + radius * std::cos(angle),
                               here.GetPositionY() + radius * std::sin(angle), here.GetPositionZ());
            float const length = radius + via.GetExactDist2d(end);
            if (length >= best || !clear(here, via) || !clear(via, end) ||
                !GsbOnDeck(bot, deck, via.GetPositionX(), via.GetPositionY(), via.GetPositionZ()))
                continue;

            best = length;
            leg = via;
            found = true;
        }

    return found;
}

std::vector<EncounterHelpers::HazardCircle> GsbHazards(PlayerbotAI* botAI, bool withCasts)
{
    std::vector<EncounterHelpers::HazardCircle> circles;
    for (GsbHazard const& hazard : HazardsNow(botAI))
        if (hazard.landing || withCasts)
            circles.push_back({hazard.pos, hazard.reach});

    return circles;
}

bool GsbDodging(PlayerbotAI* botAI)
{
    GsbHazard const* hazard = CanDodge(botAI) ? HazardWithin(botAI, GSB_DODGE_TRIGGER_MARGIN) : nullptr;
    RaidObs::NoteDerived(botAI->GetBot(), "gsb.dodge", hazard ? hazard->kind : "none");
    return hazard != nullptr;
}

bool GsbNearHazard(PlayerbotAI* botAI)
{
    return CanDodge(botAI) && HazardWithin(botAI, GSB_DODGE_CLEAR_MARGIN + 1.0f) != nullptr;
}

bool GsbOnDeck(Player* bot, GsbDeck deck, float x, float y, float z)
{
    GsbSide const* side = GsbSideOf(bot);
    GsbState const* state = StateOf(bot);
    if (!side || !state || GsbDeckAt(*side, Position(x, y, z)) != deck)
        return false;

    bool const insideBound = deck == GsbDeck::Home ? (side->horde ? y <= side->homeBoundY : y >= side->homeBoundY)
                                                   : (side->horde ? y >= side->enemyBoundY : y <= side->enemyBoundY);
    if (!insideBound)
        return false;

    Transport* ship = deck == GsbDeck::Home    ? Ship(bot, state->homeShip)
                      : deck == GsbDeck::Enemy ? Ship(bot, state->enemyShip)
                                               : nullptr;
    if (!ship)
        return false;

    ship->CalculatePassengerOffset(x, y, z);
    DeckBox const& box = IsSkybreaker(ship->GetEntry()) ? SKYBREAKER_BOX : ORGRIMS_HAMMER_BOX;
    return x >= box.minX && x <= box.maxX && y >= box.minY && y <= box.maxY;
}

void NoteArtilleryCasts(GsbState& state, Player* bot)
{
    for (ObjectGuid const& guid : state.mortars)
    {
        Creature* mortar = AliveCreature(bot, guid);
        Spell* cast = mortar ? mortar->FindCurrentSpellBySpellId(SPELL_GSB_ROCKET_ARTILLERY) : nullptr;
        if (cast && cast->m_targets.HasDst())
            NoteArtillery(state, bot, mortar, *cast->m_targets.GetDstPos());
    }
}
}
