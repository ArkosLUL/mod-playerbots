/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsBallKite.h"

#include <algorithm>
#include <array>
#include <limits>
#include <string>
#include <tuple>
#include <utility>

#include "FactionChampionsBallCommon.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsDefenceFocus.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsTargets.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float STEP_OFF_DIST = 10.0f;
constexpr uint32 STEP_OFF_MS = 2500;
constexpr uint32 STEP_OFF_REST_MS = 3000;

constexpr uint32 NITRO_FOCUS = 3;
constexpr float NITRO_MIN_HEALTH_PCT = 30.0f;
constexpr float NITRO_STEP_BACK = 5.0f;
constexpr float NITRO_MIN_RUN = 15.0f;
constexpr std::array<float, 9> RUN_TURNS = {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f, 120.0f, -120.0f};
constexpr float RUN_ARRIVE = 2.0f;
constexpr float NEXT_FOCUS_RADIUS = 30.0f;

constexpr std::array<uint32, 3> SPRINT = {11305, 8696, 2983};
constexpr std::array<uint32, 3> DASH = {33357, 9821, 1850};

constexpr uint32 NITRO_MELEE_FOCUS = 2;

constexpr float KITE_CLEAR = 30.0f;
constexpr std::array<float, 2> KITE_STEPS = {15.0f, 7.5f};
constexpr uint32 KITE_STEP_MS = 2500;
constexpr float KITE_HEALER_GAP = 10.0f;
constexpr float KITE_HOLD = 45.0f;
constexpr float KITE_CRAWL_RATE = 0.6f;
constexpr float KITE_CRAWL_MARGIN = 2.25f;
constexpr float KITE_CRAWL_REACH_RET = 17.0f;
constexpr float KITE_HEAL_REACH = 30.0f;
constexpr float KITE_CLOSING_COS = 0.1f;
constexpr uint32 CAST_BREAK_HOLD_MS = 1000;
constexpr float SAME_SPOT = 0.5f;

struct KiteStep
{
    Position spot;
    bool shortened;
};

std::vector<Player*> OtherHealers(Player* bot)
{
    std::vector<Player*> healers = Fighters(bot);
    std::erase_if(healers, [bot](Player* member) { return member == bot || !PlayerbotAI::IsHeal(member); });
    return healers;
}

float HealerGap(std::vector<Player*> const& healers, Position const& spot)
{
    float nearest = std::numeric_limits<float>::max();
    for (Player* healer : healers)
        nearest = std::min(nearest, healer->GetExactDist2d(&spot));

    return nearest;
}

bool Healed(float gap, float nowGap)
{
    return gap <= KITE_HEAL_REACH || gap < nowGap || nowGap == std::numeric_limits<float>::max();
}

std::vector<Unit*> MeleeOn(std::vector<Unit*> const& champions, Player* bot, float radius)
{
    std::vector<Unit*> on;
    for (Unit* champion : champions)
        if (KitesFrom(bot, champion) && bot->GetExactDist2d(champion) <= radius)
            on.push_back(champion);

    return on;
}

bool InContact(Unit* champion, Player* bot)
{
    return MayMove(champion) && !champion->HasAuraType(SPELL_AURA_MOD_DECREASE_SPEED) &&
           bot->GetExactDist2d(champion) <= SwingReach(champion, bot);
}

bool CrawlsOutOfReach(Unit* champion, Player* bot)
{
    if (MayMove(champion) && champion->GetSpeedRate(MOVE_RUN) > KITE_CRAWL_RATE)
        return false;

    float const reach = StrikeReach(champion, bot) + KITE_CRAWL_MARGIN;
    return bot->GetExactDist2d(champion) >
           (KindOf(champion) == ChampionKind::RetributionPaladin ? std::max(reach, KITE_CRAWL_REACH_RET) : reach);
}

std::vector<Unit*> KiteChasers(std::vector<Unit*> const& champions, Player* bot)
{
    std::vector<Unit*> chasers = MeleeOn(champions, bot, KITE_CLEAR);
    std::erase_if(chasers, [bot](Unit* chaser) { return CrawlsOutOfReach(chaser, bot); });
    return chasers;
}

BallMine* LiveMine(Player* bot) { return BallOf(bot) ? BallMineOf(bot) : nullptr; }

bool LegsFree(Player* bot)
{
    BallMine const* mine = BallMineOf(bot);
    return MayMove(bot) && !(mine && mine->run) && !HasCcDuty(bot);
}

std::optional<Position> StillOn(std::optional<Run>& run, Player* bot, uint32 lastsMs, uint32 now)
{
    if (run && getMSTimeDiff(run->sinceMs, now) < lastsMs && bot->GetExactDist2d(&run->spot) > RUN_ARRIVE)
        return run->spot;

    run.reset();
    return std::nullopt;
}

bool TowardChaser(Player* bot, Point dir, std::vector<Unit*> const& chasers)
{
    return std::ranges::any_of(chasers,
                               [bot, dir](Unit* chaser)
                               {
                                   Point const to = Toward(At(bot), At(chaser));
                                   return dir.x * to.x + dir.y * to.y > KITE_CLOSING_COS;
                               });
}

std::optional<KiteStep> KiteHop(Player* bot, std::vector<Unit*> const& champions, std::vector<Unit*> const& chasers)
{
    std::vector<Point> from;
    for (Unit* chaser : chasers)
        from.push_back(At(chaser));

    Point const away = Toward(MeanOf(from), At(bot));
    std::vector<Player*> const healers = OtherHealers(bot);
    std::vector<Unit*> const melee = MeleeOf(champions);
    std::vector<HazardCircle> const hazards = AoeClearances(bot);
    float const nowGap = HealerGap(healers, bot->GetPosition());
    for (bool closing : {false, true})
        for (float step : KITE_STEPS)
        {
            std::optional<Position> best;
            std::pair<bool, float> bestCost;
            for (float turn : RUN_TURNS)
            {
                Point const dir = Rotate(away, turn);
                Position const spot = Along(bot->GetPosition(), dir, step);
                float const gap = HealerGap(healers, spot);
                if ((!closing && TowardChaser(bot, dir, chasers)) || gap < KITE_HEALER_GAP || !Clear(spot, hazards))
                    continue;

                bool const healed = Healed(gap, nowGap);
                std::pair<bool, float> const cost(!healed, healed ? -Clearance(melee, spot) : gap);
                if (!best || cost < bestCost)
                {
                    best = spot;
                    bestCost = cost;
                }
            }

            if (best && (closing || !bestCost.first))
                return KiteStep{*best, step != KITE_STEPS.front()};
        }

    return std::nullopt;
}
}

void BreakChasedCasts(BallState& state, std::vector<Player*> const& members, std::vector<Unit*> const& champions,
                      uint32 now)
{
    for (Player* member : members)
    {
        Spell* cast = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        PlayerbotAI* memberAI = AiOf(member);
        if (!cast || cast->getState() != SPELL_STATE_PREPARING || !member->IsMovementPreventedByCasting() || !memberAI)
            continue;

        auto const asked = state.castBreaks.find(member->GetGUID());
        if (asked != state.castBreaks.end() && getMSTimeDiff(asked->second, now) < CAST_BREAK_HOLD_MS)
            continue;

        float const leftSec = static_cast<float>(std::max(cast->GetCastTimeRemaining(), 0)) / 1000.0f;
        std::vector<Unit*> const chasers = KiteChasers(champions, member);
        bool const caught = std::ranges::any_of(
            chasers, [member, leftSec](Unit* chaser)
            {
                return member->GetExactDist2d(chaser) - StrikeReach(chaser, member) <=
                       chaser->GetSpeed(MOVE_RUN) * leftSec;
            });
        if (!caught || !LegsFree(member) || !KiteHop(member, champions, chasers))
            continue;

        state.castBreaks[member->GetGUID()] = now;
        memberAI->RequestSpellInterrupt();
        RaidObs::Note(member, "fc.castbreak", std::string(cast->GetSpellInfo()->SpellName[0]));
    }
}

bool StaysPut(Player* bot)
{
    return BallOf(bot) && !PlayerbotAI::IsTank(bot) && (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot));
}

bool KitesFrom(Player* member, Unit* champion)
{
    return member->IsAlive() && champion->GetVictim() == member && IsMelee(champion) &&
           (!PlayerbotAI::IsTank(member) || IceDutyOf(member) == champion->GetGUID());
}

bool KiteHeld(Player* bot) { return BallOf(bot) && !MeleeOn(ChampionsInCombat(bot), bot, KITE_HOLD).empty(); }

std::optional<Position> StepOffSpot(Player* bot)
{
    BallMine* mine = LiveMine(bot);
    if (!mine)
        return std::nullopt;

    uint32 const now = getMSTime();
    bool const stepping = mine->step.has_value();
    if (std::optional<Position> const spot = StillOn(mine->step, bot, STEP_OFF_MS, now))
        return spot;

    if (stepping)
        mine->stepEndMs = now;

    if (!PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsTank(bot) || !MayMove(bot) || bot->IsNonMeleeSpellCast(false) ||
        mine->run || mine->kite || (mine->stepEndMs && getMSTimeDiff(*mine->stepEndMs, now) < STEP_OFF_REST_MS))
        return std::nullopt;

    std::vector<Point> on;
    for (Unit* champion : ChampionsInCombat(bot))
        if (IsMelee(champion) && !champion->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
            bot->GetExactDist2d(champion) <= SwingReach(champion, bot))
            on.push_back(At(champion));

    if (on.empty())
        return std::nullopt;

    std::vector<HazardCircle> const hazards = AoeClearances(bot);
    Point const away = Toward(MeanOf(on), At(bot));
    for (float turn : {0.0f, 45.0f, -45.0f, 90.0f, -90.0f})
    {
        Position const spot = Along(bot->GetPosition(), Rotate(away, turn), STEP_OFF_DIST);
        if (!Clear(spot, hazards))
            continue;

        mine->step = Run{now, spot};
        return spot;
    }

    return std::nullopt;
}

std::optional<Position> NitroSpot(Player* bot)
{
    BallMine* mine = LiveMine(bot);
    if (!mine)
        return std::nullopt;

    uint32 const now = getMSTime();
    if (std::optional<Position> const spot = StillOn(mine->run, bot, EncounterHelpers::NITRO_BOOSTS_DURATION_MS, now))
        return spot;

    if (PlayerbotAI::IsTank(bot) || !LegsFree(bot) || bot->GetHealthPct() < NITRO_MIN_HEALTH_PCT ||
        !EncounterHelpers::NitroBoostsReady(bot))
        return std::nullopt;

    std::vector<Unit*> const champions = ChampionsInCombat(bot);
    std::vector<Point> on;
    std::vector<Point> meleeOn;
    std::vector<Point> close;
    uint32 contact = 0;
    for (Unit* champion : champions)
    {
        if (champion->HasUnitState(UNIT_STATE_LOST_CONTROL))
            continue;

        if (champion->GetVictim() == bot)
        {
            on.push_back(At(champion));
            if (IsMelee(champion))
            {
                meleeOn.push_back(At(champion));
                contact += InContact(champion, bot);
            }
        }

        if (bot->GetExactDist2d(champion) <= NEXT_FOCUS_RADIUS)
            close.push_back(At(champion));
    }

    std::string why;
    if (on.size() >= NITRO_FOCUS)
        why = "focus " + std::to_string(on.size());
    else if (meleeOn.size() >= NITRO_MELEE_FOCUS)
        why = "melee " + std::to_string(meleeOn.size());
    else if (contact)
        why = "contact " + std::to_string(contact);
    else if (NextFocus(bot) == bot->GetGUID())
        why = "next";

    std::vector<Point> const& from = !meleeOn.empty() ? meleeOn : !on.empty() ? on : close;
    if (why.empty() || from.empty())
        return std::nullopt;

    Point const away = Toward(MeanOf(from), At(bot));
    float const reach = bot->GetSpeed(MOVE_RUN) * EncounterHelpers::NITRO_BOOSTS_SPEED_FACTOR *
                        EncounterHelpers::NITRO_BOOSTS_DURATION_MS / IN_MILLISECONDS;
    bool const heals = PlayerbotAI::IsHeal(bot);
    std::vector<HazardCircle> const hazards = AoeClearances(bot);
    std::vector<Player*> const healers = OtherHealers(bot);
    std::vector<Unit*> const melee = MeleeOf(champions);
    float const nowGap = HealerGap(healers, bot->GetPosition());
    std::optional<Position> best;
    std::pair<float, float> bestScore;
    for (float turn : RUN_TURNS)
        for (float run = reach; run >= NITRO_MIN_RUN; run -= NITRO_STEP_BACK)
        {
            Position const spot = Along(bot->GetPosition(), Rotate(away, turn), run);
            float const gap = HealerGap(healers, spot);
            if ((!heals && gap < KITE_HEALER_GAP) || !Healed(gap, nowGap) || !Clear(spot, hazards))
                continue;

            std::pair<float, float> const score(Clearance(melee, spot), run);
            if (!best || score > bestScore)
            {
                best = spot;
                bestScore = score;
            }

            break;
        }

    if (best)
    {
        mine->run = Run{now, *best};
        RaidObs::Note(bot, "fc.nitro", why);
    }

    return best;
}

std::optional<Position> KiteSpot(Player* bot)
{
    BallMine* mine = LiveMine(bot);
    if (!mine)
        return std::nullopt;

    std::vector<Unit*> const champions = ChampionsInCombat(bot);
    std::vector<Unit*> const chasers = KiteChasers(champions, bot);
    if (chasers.empty() || !LegsFree(bot))
    {
        mine->kite.reset();
        return std::nullopt;
    }

    uint32 const now = getMSTime();
    if (std::optional<Position> const spot = StillOn(mine->kite, bot, KITE_STEP_MS, now))
        return spot;

    std::optional<KiteStep> const hop = KiteHop(bot, champions, chasers);
    if (!hop)
        return std::nullopt;

    mine->kite = Run{now, hop->spot};
    RaidObs::Note(bot, "fc.kite",
                  std::to_string(chasers.size()) + " melee, " +
                      std::to_string(static_cast<int>(Clearance(chasers, bot->GetPosition()))) + " yd" +
                      (hop->shortened ? ", short" : ""));
    return hop->spot;
}

bool WalkStepOff(ChampionsWalk& walk, Player* bot) { return walk.Take(StepOffSpot(bot)); }

bool RunFromChasers(ChampionsWalk& walk, Player* bot)
{
    std::optional<Position> const spot = NitroSpot(bot);
    if (!spot)
        return walk.Stop();

    if (walk.HeadsFor(*spot))
        return true;

    bot->InterruptNonMeleeSpells(false);
    if (!bot->HasAura(EncounterHelpers::NITRO_BOOSTS_SPEED_SPELL))
        EncounterHelpers::UseNitroBoosts(bot);

    return walk.WalkTo(*spot, MovementPriority::MOVEMENT_FORCED);
}

bool WalkKite(ChampionsWalk& walk, Player* bot)
{
    std::optional<Position> const spot = KiteSpot(bot);
    if (!spot)
        return walk.Stop();

    if (walk.HeadsFor(*spot))
        return true;

    bot->InterruptNonMeleeSpells(false);
    LastMovement& last = walk.Booked();
    bool const ownHop =
        last.priority == MovementPriority::MOVEMENT_FORCED &&
        walk.hop.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) < SAME_SPOT;
    if (!walk.Rebook(*spot, ownHop ? MovementPriority::MOVEMENT_COMBAT : last.priority,
                     MovementPriority::MOVEMENT_FORCED))
        return false;

    walk.hop = *spot;
    return true;
}

SpellAt<uint32> SpeedBoostOrder(Player* bot)
{
    if (!BallOf(bot))
        return {};

    uint32 rank = 0;
    if (bot->getClass() == CLASS_ROGUE)
        rank = FirstKnownRank(bot, SPRINT);
    else if (bot->getClass() == CLASS_DRUID && bot->GetShapeshiftForm() == FORM_CAT)
        rank = FirstKnownRank(bot, DASH);

    SpellInfo const* info = ReadyInstant(bot, rank);
    if (!info ||
        bot->GetMaxPositiveAuraModifier(SPELL_AURA_MOD_INCREASE_SPEED) >= info->Effects[EFFECT_0].CalcValue(bot) ||
        !LegsFree(bot))
        return {};

    std::vector<Unit*> const chasers = MeleeOn(ChampionsInCombat(bot), bot, KITE_CLEAR);
    return std::ranges::any_of(chasers, [bot](Unit* chaser) { return InContact(chaser, bot); })
               ? SpellAt<uint32>{bot, rank}
               : SpellAt<uint32>{};
}
}
