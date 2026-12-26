/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceHazards.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <utility>

#include "Creature.h"
#include "FactionChampionsBallKite.h"
#include "FactionChampionsDefenceInterrupts.h"
#include "FactionChampionsTargets.h"
#include "Map.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr int32 BLADESTORM_MIN_LEFT_MS = 300;
constexpr int32 HELLFIRE_KICK_WINDOW_MS = 2000;
constexpr uint32 HAZARD_NOTE_MS = 1000;

constexpr float BLADESTORM_CLEARANCE = 12.0f;
constexpr float BLADESTORM_WALK_S = 1.5f;
constexpr float WALK_CIRCLE_STEP = 3.0f;
constexpr uint32 AOE_BREAK_HOLD_MS = 1000;
constexpr int32 AOE_BREAK_MIN_LEFT_MS = 300;
constexpr float HELLFIRE_RADIUS = 10.0f;
constexpr float HELLFIRE_CLEARANCE = 13.0f;
constexpr float IN_AOE_MARGIN = 1.0f;

constexpr float AOE_SEARCH_RADIUS = 30.0f;
constexpr float HEAL_REACH = 30.0f;

Position BladestormWalk(Unit* warrior, Unit* victim, Aura const* storm)
{
    float const gap = warrior->GetExactDist2d(victim);
    float const seconds = storm->GetDuration() < 0
                              ? BLADESTORM_WALK_S
                              : std::min(BLADESTORM_WALK_S, static_cast<float>(storm->GetDuration()) / 1000.0f);
    float const walk = std::min(gap, warrior->GetSpeed(MOVE_RUN) * seconds);
    if (walk <= 0.0f)
        return warrior->GetPosition();

    float const angle = warrior->GetAbsoluteAngle(victim);
    return Position(warrior->GetPositionX() + std::cos(angle) * walk, warrior->GetPositionY() + std::sin(angle) * walk,
                    warrior->GetPositionZ());
}

Position OnWalk(HazardSource const& source, float along)
{
    return Position(source.pos.GetPositionX() + (source.walk.GetPositionX() - source.pos.GetPositionX()) * along,
                    source.pos.GetPositionY() + (source.walk.GetPositionY() - source.pos.GetPositionY()) * along,
                    source.pos.GetPositionZ());
}

float WalkGap(HazardSource const& source, Player* bot)
{
    float const dx = source.walk.GetPositionX() - source.pos.GetPositionX();
    float const dy = source.walk.GetPositionY() - source.pos.GetPositionY();
    float const length = dx * dx + dy * dy;
    float along = 0.0f;
    if (length > 0.0f && source.victim != bot->GetGUID())
        along = std::clamp(((bot->GetPositionX() - source.pos.GetPositionX()) * dx +
                            (bot->GetPositionY() - source.pos.GetPositionY()) * dy) / length,
                           0.0f, 1.0f);

    return bot->GetExactDist2d(OnWalk(source, along));
}

void AddClearance(std::vector<HazardCircle>& out, HazardSource const& source, Player* bot)
{
    out.emplace_back(source.pos, source.clearance);
    if (source.victim == bot->GetGUID())
        return;

    uint32 const steps =
        static_cast<uint32>(std::ceil(source.pos.GetExactDist2d(source.walk) / WALK_CIRCLE_STEP));
    for (uint32 step = 1; step <= steps; ++step)
        out.emplace_back(OnWalk(source, static_cast<float>(step) / static_cast<float>(steps)), source.clearance);
}

std::vector<uint32> const& ScanEntries()
{
    static std::vector<uint32> const entries = {
        static_cast<uint32>(ToCFactionChampions::NPC_ALLIANCE_WARRIOR),
        static_cast<uint32>(ToCFactionChampions::NPC_HORDE_WARRIOR),
        static_cast<uint32>(ToCFactionChampions::NPC_ALLIANCE_WARLOCK),
        static_cast<uint32>(ToCFactionChampions::NPC_HORDE_WARLOCK),
        NPC_GROUNDING_TOTEM,
        NPC_WINDFURY_TOTEM,
        NPC_TREMOR_TOTEM,
    };

    return entries;
}

bool IsChampionTotem(Player* bot, Creature* totem)
{
    ObjectGuid const owner = totem->GetOwnerGUID();
    return owner.IsCreature() && IsFactionChampion(owner.GetEntry()) && bot->IsValidAttackTarget(totem);
}

bool IgnoredBy(HazardSource const& source, Player* bot) { return source.kicker == bot->GetGUID(); }

bool LeftToKite(HazardSource const& source, Player* bot)
{
    Unit* warrior =
        source.spellId == SPELL_BLADESTORM && MayMove(bot) ? ObjectAccessor::GetUnit(*bot, source.guid) : nullptr;
    return warrior && KitesFrom(bot, warrior);
}

bool DodgeSkips(HazardSource const& source, Player* bot) { return IgnoredBy(source, bot) || LeftToKite(source, bot); }

bool InAoeOf(HazardSource const& source, Player* bot)
{
    return MayMove(bot) && !DodgeSkips(source, bot) && WalkGap(source, bot) <= source.radius + IN_AOE_MARGIN;
}
}

void UpdateHazards(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members, uint32 now)
{
    static ToCEntrySet const scanSet(ScanEntries());
    std::vector<Creature*> creatures;
    GetCreatureListWithEntriesInGrid(bot, creatures, scanSet, CHAMPION_SEARCH_RADIUS);

    state.hazards.clear();
    state.totems.clear();
    std::unordered_map<ObjectGuid, KickDuty> kicks;
    for (Creature* creature : creatures)
    {
        if (!creature || !creature->IsAlive())
            continue;

        if (creature->IsTotem())
        {
            if (IsChampionTotem(bot, creature))
                state.totems.push_back(creature->GetGUID());

            continue;
        }

        HazardSource source;
        source.guid = creature->GetGUID();
        source.pos = creature->GetPosition();
        source.walk = source.pos;
        if (KindOf(creature) == ChampionKind::Warrior)
        {
            Aura const* storm = creature->GetAura(SPELL_BLADESTORM);
            if (!LastsAtLeast(storm, BLADESTORM_MIN_LEFT_MS))
                continue;

            if (Unit* victim = creature->GetVictim())
            {
                source.victim = victim->GetGUID();
                source.walk = BladestormWalk(creature, victim, storm);
            }

            source.spellId = SPELL_BLADESTORM;
            source.radius = BLADESTORM_RADIUS;
            source.clearance = BLADESTORM_CLEARANCE;
        }
        else
        {
            uint32 const hellfire = sSpellMgr->GetSpellIdForDifficulty(SPELL_HELLFIRE, creature);
            Aura const* aura = creature->GetAura(hellfire);
            if (!aura)
                continue;

            source.spellId = hellfire;
            source.radius = HELLFIRE_RADIUS;
            source.clearance = HELLFIRE_CLEARANCE;
            KickDuty const kick = KeepOrElectKicker(state, members, creature);
            if (!kick.bot.IsEmpty())
                kicks[creature->GetGUID()] = kick;

            if (kick.melee && aura->GetMaxDuration() >= 0 &&
                aura->GetMaxDuration() - aura->GetDuration() < HELLFIRE_KICK_WINDOW_MS)
                source.kicker = kick.bot;
        }

        state.hazards.push_back(source);
    }

    state.kicks = std::move(kicks);
    Release(state.kickNotes,
            [&state](ObjectGuid kicker, ObjectGuid)
            {
                return std::ranges::none_of(state.kicks,
                                            [kicker](auto const& kick) { return kick.second.bot == kicker; });
            });
    for (auto const& [warlock, kick] : state.kicks)
        state.kickNotes.Set(kick.bot, warlock);

    std::sort(state.totems.begin(), state.totems.end());

    std::erase_if(state.hazardNotedMs,
                  [&state](auto const& noted)
                  {
                      return std::ranges::none_of(state.hazards, [&noted](HazardSource const& source)
                                                  { return source.guid == noted.first; });
                  });

    if (!RaidObs::Active())
        return;

    for (HazardSource const& source : state.hazards)
    {
        auto const [noted, first] = state.hazardNotedMs.try_emplace(source.guid, now);
        if (!first && getMSTimeDiff(noted->second, now) < HAZARD_NOTE_MS)
            continue;

        noted->second = now;
        RaidObs::NoteHazardCircle(bot->GetMap(), source.spellId, source.pos, source.radius, HAZARD_NOTE_MS);
    }
}

void BreakCastsInAoe(FactionChampionsDefenceState& state, std::vector<Member> const& members, uint32 now)
{
    if (state.hazards.empty())
        return;

    for (Member const& member : members)
    {
        Player* player = member.player;
        Spell* cast = player->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!cast || cast->getState() != SPELL_STATE_PREPARING || !player->IsMovementPreventedByCasting() ||
            cast->GetCastTimeRemaining() <= AOE_BREAK_MIN_LEFT_MS)
            continue;

        auto const asked = state.aoeBreaks.find(player->GetGUID());
        if (!AiOf(player) ||
            (asked != state.aoeBreaks.end() && getMSTimeDiff(asked->second, now) < AOE_BREAK_HOLD_MS) ||
            std::ranges::none_of(state.hazards,
                                 [player](HazardSource const& source) { return InAoeOf(source, player); }))
            continue;

        state.aoeBreaks[player->GetGUID()] = now;
        AiOf(player)->RequestSpellInterrupt();
        RaidObs::Note(player, "fc.aoebreak", std::string(cast->GetSpellInfo()->SpellName[0]));
    }
}

bool InAoe(Player* bot)
{
    FactionChampionsDefenceState const* state = DefenceOf(bot);
    return state && std::ranges::any_of(state->hazards,
                                        [bot](HazardSource const& source) { return InAoeOf(source, bot); });
}

std::vector<HazardCircle> AoeClearances(Player* bot)
{
    std::vector<HazardCircle> clearances;
    if (FactionChampionsDefenceState const* state = DefenceOf(bot))
        for (HazardSource const& source : state->hazards)
            if (!IgnoredBy(source, bot))
                AddClearance(clearances, source, bot);

    return clearances;
}

bool ReachesIntoAoe(Player* bot)
{
    FactionChampionsDefenceState const* state = PlayerbotAI::IsMelee(bot) ? DefenceOf(bot) : nullptr;
    Unit* target = state ? CurrentTargetOf(bot) : nullptr;
    if (!target)
        return false;

    float const standOff = bot->GetMeleeRange(target);
    return std::ranges::any_of(state->hazards,
                               [bot, target, standOff](HazardSource const& source)
                               {
                                   return !IgnoredBy(source, bot) &&
                                          (target->GetGUID() == source.guid ||
                                           target->GetExactDist2d(source.pos) <=
                                               source.radius + IN_AOE_MARGIN + standOff);
                               });
}

Position AoeDodgeSpot(Player* bot)
{
    FactionChampionsDefenceState const* state = DefenceOf(bot);
    if (!state)
        return Position();

    std::vector<HazardCircle> clearances;
    std::vector<HazardCircle> others;
    for (HazardSource const& source : state->hazards)
    {
        if (DodgeSkips(source, bot))
            continue;

        AddClearance(clearances, source, bot);
        if (bot->GetExactDist2d(source.pos) > source.radius + IN_AOE_MARGIN)
            others.emplace_back(source.pos, source.radius);
    }

    std::vector<Point> healers;
    for (Player* member : Fighters(bot))
        if (member != bot && PlayerbotAI::IsHeal(member))
            healers.push_back(At(member));

    EncounterHelpers::HazardSweepCache cache;
    if (healers.empty())
        return EncounterHelpers::FindNearestPositionClearOfHazards(bot, clearances, AOE_SEARCH_RADIUS, &cache);

    std::vector<std::pair<Point, float>> melee;
    for (Unit* champion : ChampionsInCombat(bot))
        if (IsMelee(champion))
            melee.emplace_back(At(champion), SwingReach(champion, bot));

    Point const middle = MeanOf(healers);
    Position const centre(middle.x, middle.y, bot->GetPositionZ());
    Position const from = bot->GetPosition();
    auto const accept = [&healers, &melee, &others, &from](float spotX, float spotY)
    {
        Point const at{spotX, spotY};
        Position const spot(spotX, spotY, from.GetPositionZ());
        return std::ranges::any_of(healers, [at](Point healer) { return Distance(healer, at) <= HEAL_REACH; }) &&
               std::ranges::none_of(melee, [at](auto const& champion)
                                    { return Distance(champion.first, at) < champion.second; }) &&
               std::ranges::none_of(others, [&from, &spot](HazardCircle const& circle)
                                    { return EncounterHelpers::SegmentCrossesCircle(from, spot, circle); });
    };

    constexpr float ringStep = 2.0f;
    constexpr float angleStep = static_cast<float>(M_PI) / 8.0f;
    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, clearances, AOE_SEARCH_RADIUS, ringStep, angleStep, &centre, accept, &cache);
    if (spot.GetPositionX() || spot.GetPositionY())
        return spot;

    return EncounterHelpers::FindNearestPositionClearOfHazards(bot, clearances, AOE_SEARCH_RADIUS, ringStep,
                                                               angleStep, &centre, {}, &cache);
}
}
