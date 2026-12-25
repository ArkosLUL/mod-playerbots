/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperHazards.h"

#include <algorithm>
#include <cmath>

#include "DeathwhisperKite.h"
#include "DeathwhisperState.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_SHADE_CONTACT = 6.0f;
constexpr float LDW_ESCAPE_MIN_LEG = 10.0f;
constexpr float LDW_ESCAPE_OPEN = 35.0f;
constexpr float LDW_ESCAPE_WALL_COST = 0.5f;
constexpr int LDW_ESCAPE_STEPS = 6;
constexpr float LDW_ESCAPE_LEGS[] = {28.0f, 20.0f, 13.0f};
constexpr uint32 LDW_CAST_BREAK_MS = 100;

EncounterHelpers::HazardCircle ShadePath(Position const& from, Position const& shade)
{
    return {shade, std::min(LDW_SHADE_PATH, std::max(0.0f, shade.GetExactDist2d(from) - 0.5f))};
}

std::vector<EncounterHelpers::HazardCircle> ShadePaths(Position const& from, Unit* shade,
                                                       std::vector<LdwHazard> const& hazards)
{
    std::vector<EncounterHelpers::HazardCircle> paths{ShadePath(from, shade->GetPosition())};
    for (LdwHazard const& hazard : hazards)
        if (hazard.kind == LdwHazardKind::Shade)
            paths.push_back(ShadePath(from, hazard.pos));

    return paths;
}

struct HazardMemo
{
    ObjectGuid bot;
    uint32 ms = 0;
    std::vector<LdwHazard> hazards;
};

template <class Build>
std::vector<LdwHazard> const& Memoised(HazardMemo& memo, Player* bot, Build&& build)
{
    uint32 const now = getMSTime();
    if (memo.bot != bot->GetGUID() || memo.ms != now)
    {
        memo.bot = bot->GetGUID();
        memo.ms = now;
        memo.hazards = build();
    }

    return memo.hazards;
}

bool CastingMartyrdom(Unit* add)
{
    return add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_DARK_MARTYRDOM_FANATIC, add)) ||
           add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_DARK_MARTYRDOM_ADHERENT, add));
}

bool Inside(Player* bot, LdwHazard const& hazard) { return bot->GetExactDist2d(hazard.pos) < hazard.trigger; }

char const* KindName(LdwHazardKind kind)
{
    switch (kind)
    {
        case LdwHazardKind::DeathAndDecay:
            return "dnd";
        case LdwHazardKind::Martyrdom:
            return "martyrdom";
        case LdwHazardKind::Shade:
            return "shade";
        case LdwHazardKind::Blast:
            return "blast";
        case LdwHazardKind::DarkReckoning:
            return "reckoning";
        case LdwHazardKind::Deformed:
            return "deformed";
        default:
            return "none";
    }
}

int Danger(LdwHazardKind kind)
{
    switch (kind)
    {
        case LdwHazardKind::Shade:
            return 0;
        case LdwHazardKind::Blast:
            return 1;
        case LdwHazardKind::Martyrdom:
            return 2;
        case LdwHazardKind::Deformed:
            return 3;
        default:
            return 4;
    }
}

std::vector<LdwHazard> BuildHazards(PlayerbotAI* botAI)
{
    std::vector<LdwHazard> hazards;
    Player* bot = botAI->GetBot();
    LdwState const* live = LiveState(botAI);
    if (!live || IsDominated(bot))
        return hazards;

    LdwState const& state = *live;
    for (Position const& pool : state.deathAndDecay)
        hazards.push_back({pool, LDW_DND_REACH, LDW_DND_REACH + LDW_DODGE_MARGIN, LdwHazardKind::DeathAndDecay});

    bool const tank = IsTankPlayer(bot);
    Creature* const kited = tank ? LdwDeformedOn(botAI) : nullptr;
    if (kited)
        hazards.push_back({kited->GetPosition(), 0.0f, LdwDeformedTrigger(kited, bot), LdwHazardKind::Deformed});

    Creature* boss = LdwBoss(botAI);
    bool const onHer = tank && boss && !boss->HasAura(SPELL_LDW_MANA_BARRIER) &&
                       (boss->GetVictim() == bot || state.pickup.Get() == bot->GetGUID());

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || !add->IsAlive())
            continue;

        if (CastingMartyrdom(add))
            hazards.push_back({add->GetPosition(), LDW_MARTYRDOM_REACH, LDW_MARTYRDOM_REACH + LDW_DODGE_MARGIN,
                               LdwHazardKind::Martyrdom});

        if (!onHer && add != kited && LdwIsDeformed(add))
        {
            float const trigger = LdwDeformedTrigger(add, bot);
            hazards.push_back({add->GetPosition(), trigger, trigger + LDW_DODGE_MARGIN, LdwHazardKind::Deformed});
        }
    }

    bool const heroic = IsHeroic(bot);
    float const blast = IsRaid25Man(bot) ? LDW_BLAST_REACH_25H : LDW_BLAST_REACH_10H;
    for (ObjectGuid const& guid : state.shades)
    {
        Creature* shade = ObjectAccessor::GetCreature(*bot, guid);
        Unit* victim = shade && shade->IsAlive() ? shade->GetVictim() : nullptr;
        if (!victim || shade->HasUnitState(UNIT_STATE_STUNNED))
            continue;

        if (victim == bot)
            hazards.push_back({shade->GetPosition(), LDW_SHADE_TRIGGER, LDW_SHADE_CLEAR, LdwHazardKind::Shade});
        else if (heroic && victim->IsPlayer() && !shade->HasUnitState(UNIT_STATE_ROOT) &&
                 shade->GetExactDist2d(victim) < LDW_BLAST_IMMINENT)
            hazards.push_back({victim->GetPosition(), blast, blast + LDW_DODGE_MARGIN, LdwHazardKind::Blast});
    }

    return hazards;
}

std::vector<LdwHazard> BuildDarkReckoningHazards(PlayerbotAI* botAI)
{
    std::vector<LdwHazard> hazards;
    Player* bot = botAI->GetBot();
    if (bot->GetMapId() != ICC_MAP_ID)
        return hazards;

    std::vector<Player*> const members = MembersOnMap(bot);
    bool const marked = bot->HasAura(SPELL_DARK_RECKONING);
    if (!marked && std::none_of(members.begin(), members.end(),
                                [](Player* member) { return member->HasAura(SPELL_DARK_RECKONING); }))
        return hazards;

    bool const walksAway = marked && !IsTankPlayer(bot);
    for (Player* member : members)
    {
        if (member == bot)
            continue;

        bool const holdsStill =
            member->HasAura(SPELL_DARK_RECKONING) && (IsTankPlayer(member) || !IsDutyBot(member));
        if (walksAway || holdsStill)
            hazards.push_back({member->GetPosition(), LDW_DARK_RECKONING_REACH,
                               LDW_DARK_RECKONING_REACH + LDW_DODGE_MARGIN, LdwHazardKind::DarkReckoning});
    }

    return hazards;
}

Position EscapeLeg(Player* bot, Position const& chaser, std::vector<EncounterHelpers::HazardCircle> const& paths,
                   std::vector<LdwHazard> const& hazards, float clear)
{
    Position const from = bot->GetPosition();
    float const away = std::atan2(from.GetPositionY() - chaser.GetPositionY(), from.GetPositionX() - chaser.GetPositionX());

    Position best;
    float bestScore = 0.0f;
    for (float leg : LDW_ESCAPE_LEGS)
    {
        for (int step = -LDW_ESCAPE_STEPS; step <= LDW_ESCAPE_STEPS; ++step)
        {
            float const angle = away + step * static_cast<float>(M_PI) / (2.0f * LDW_ESCAPE_STEPS);
            Position const to = EncounterHelpers::ValidateFloorPoint(
                bot, Position(from.GetPositionX() + leg * std::cos(angle), from.GetPositionY() + leg * std::sin(angle),
                              from.GetPositionZ()));
            if (from.GetExactDist2d(to) < LDW_ESCAPE_MIN_LEG || to.GetExactDist2d(ICC_LDW_HOME) > LDW_ROOM_RADIUS ||
                std::any_of(paths.begin(), paths.end(), [&from, &to](EncounterHelpers::HazardCircle const& path)
                            { return EncounterHelpers::SegmentCrossesCircle(from, to, path); }))
                continue;

            bool const blocked = std::any_of(hazards.begin(), hazards.end(),
                                             [&from, &to](LdwHazard const& hazard)
                                             {
                                                 return hazard.kind != LdwHazardKind::Shade &&
                                                        (to.GetExactDist2d(hazard.pos) < hazard.clear ||
                                                         EncounterHelpers::SegmentCrossesCircle(
                                                             from, to, {hazard.pos, hazard.trigger}));
                                             });
            if (blocked)
                continue;

            float nearest = to.GetExactDist2d(chaser);
            for (EncounterHelpers::HazardCircle const& path : paths)
                nearest = std::min(nearest, to.GetExactDist2d(path.first));

            float const score = nearest - LDW_ESCAPE_WALL_COST *
                                              std::max(0.0f, to.GetExactDist2d(LDW_ROOM_CENTER) - LDW_ESCAPE_OPEN);
            if (LdwIsEmpty(best) || score > bestScore)
            {
                best = to;
                bestScore = score;
            }
        }

        if (!LdwIsEmpty(best) && bestScore >= clear)
            break;
    }

    return best;
}
}

std::vector<LdwHazard> LdwHazardsFor(PlayerbotAI* botAI)
{
    thread_local HazardMemo memo;
    return Memoised(memo, botAI->GetBot(), [botAI] { return BuildHazards(botAI); });
}

std::optional<uint32> LdwShadeLeadMs(Player* member, LdwState const& state)
{
    std::optional<uint32> lead;
    for (ObjectGuid const& guid : state.shades)
    {
        Creature* shade = ObjectAccessor::GetCreature(*member, guid);
        if (!shade || !shade->IsAlive() || shade->GetVictim() != member)
            continue;

        float const gap = std::max(0.0f, member->GetExactDist2d(shade) - LDW_SHADE_TRIGGER);
        float const speed = shade->GetSpeed(MOVE_RUN);
        uint32 const ms = speed > 0.0f ? static_cast<uint32>(gap / speed * IN_MILLISECONDS) : 0;
        if (!lead || ms < *lead)
            lead = ms;
    }

    return lead;
}

void LdwBreakShadeCasts(Player* bot, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.castBreakMs && getMSTimeDiff(state.castBreakMs, now) < LDW_CAST_BREAK_MS)
        return;
    state.castBreakMs = now;

    for (ObjectGuid const& guid : state.shades)
    {
        Creature* shade = ObjectAccessor::GetCreature(*bot, guid);
        Unit* victim = shade && shade->IsAlive() ? shade->GetVictim() : nullptr;
        Player* member = victim ? victim->ToPlayer() : nullptr;
        PlayerbotAI* memberAI = member ? GET_PLAYERBOT_AI(member) : nullptr;
        if (memberAI && !IsDominated(member) && member->GetExactDist2d(shade) < LDW_SHADE_TRIGGER &&
            member->IsMovementPreventedByCasting())
        {
            memberAI->RequestSpellInterrupt();
            RaidObs::Note(member, "ldw.castbreak", "shade");
        }
    }

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || !add->IsAlive() || !LdwDeformedOnNonTank(add))
            continue;

        Player* member = add->GetVictim()->ToPlayer();
        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        if (memberAI && !IsDominated(member) && member->GetExactDist2d(add) < LdwDeformedTrigger(add, member) &&
            member->IsMovementPreventedByCasting())
        {
            memberAI->RequestSpellInterrupt();
            RaidObs::Note(member, "ldw.castbreak", "deformed");
        }
    }
}

LdwHazardKind LdwDodgeKind(PlayerbotAI* botAI)
{
    LdwHazardKind kind = LdwHazardKind::None;
    Player* bot = botAI->GetBot();
    for (LdwHazard const& hazard : LdwHazardsFor(botAI))
        if (Inside(bot, hazard) && (kind == LdwHazardKind::None || Danger(hazard.kind) < Danger(kind)))
            kind = hazard.kind;

    RaidObs::NoteDerived(bot, "ldw.dodge", KindName(kind));
    return kind;
}

Creature* LdwShadeChasing(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state || IsDominated(bot))
        return nullptr;

    Creature* nearest = nullptr;
    for (ObjectGuid const& guid : state->shades)
    {
        Creature* shade = ObjectAccessor::GetCreature(*bot, guid);
        if (shade && shade->IsAlive() && shade->GetVictim() == bot &&
            (!nearest || bot->GetExactDist2d(shade) < bot->GetExactDist2d(nearest)))
            nearest = shade;
    }

    return nearest;
}

bool LdwShadeEscapeHolds(Player* bot, Unit* shade, std::vector<LdwHazard> const& hazards, Position const& end)
{
    Position const from = bot->GetPosition();
    std::vector<EncounterHelpers::HazardCircle> const paths = ShadePaths(from, shade, hazards);
    return std::none_of(paths.begin(), paths.end(),
                        [&from, &end](EncounterHelpers::HazardCircle const& path)
                        {
                            return path.first.GetExactDist2d(end) < LDW_SHADE_TRIGGER ||
                                   EncounterHelpers::SegmentCrossesCircle(from, end, path);
                        });
}

Position FindLdwShadeEscape(Player* bot, Unit* shade, std::vector<LdwHazard> const& hazards)
{
    return EscapeLeg(bot, shade->GetPosition(), ShadePaths(bot->GetPosition(), shade, hazards), hazards,
                     LDW_SHADE_CLEAR);
}

Position FindLdwChaserEscape(Player* bot, Unit* chaser, float contact, float clear,
                             std::vector<LdwHazard> const& hazards)
{
    Position const at = chaser->GetPosition();
    std::vector<EncounterHelpers::HazardCircle> const paths{
        {at, std::min(contact, std::max(0.0f, at.GetExactDist2d(bot->GetPosition()) - 0.5f))}};
    return EscapeLeg(bot, at, paths, hazards, clear);
}

bool LdwShadeNitroDue(Player* bot)
{
    if (IsHeroic(bot))
        return true;

    SpellInfo const* info =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_VENGEFUL_BLAST, bot));
    if (!info)
        return false;

    SpellEffectInfo const& effect = info->Effects[EFFECT_0];
    return static_cast<int64>(bot->GetHealth()) <= static_cast<int64>(effect.BasePoints) + effect.DieSides;
}

bool LdwNearHazard(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (LdwShadeChasing(botAI))
        return true;

    Unit* target = PlayerbotAI::IsMelee(bot) ? CurrentTarget(botAI) : nullptr;
    for (LdwHazard const& hazard : LdwHazardsFor(botAI))
    {
        if (bot->GetExactDist2d(hazard.pos) < hazard.clear)
            return true;

        if (target && hazard.kind == LdwHazardKind::DeathAndDecay &&
            target->GetExactDist2d(hazard.pos) < hazard.trigger)
            return true;
    }

    return false;
}

std::vector<LdwHazard> LdwDarkReckoningHazards(PlayerbotAI* botAI)
{
    thread_local HazardMemo memo;
    return Memoised(memo, botAI->GetBot(), [botAI] { return BuildDarkReckoningHazards(botAI); });
}

bool LdwDarkReckoningDodging(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    for (LdwHazard const& hazard : LdwDarkReckoningHazards(botAI))
        if (Inside(bot, hazard))
            return true;

    return false;
}

Position FindLdwDodgeSpot(Player* bot, Unit* target, std::vector<LdwHazard> const& hazards, LdwHazardKind kind)
{
    Position const from = bot->GetPosition();
    auto accept = [&hazards, &from](float x, float y)
    {
        Position const to(x, y, from.GetPositionZ());
        for (LdwHazard const& hazard : hazards)
        {
            if (hazard.kind != LdwHazardKind::Shade || from.GetExactDist2d(hazard.pos) < LDW_SHADE_CONTACT)
                continue;

            if (EncounterHelpers::SegmentCrossesCircle(from, to, {hazard.pos, LDW_SHADE_CONTACT}))
                return false;
        }

        return true;
    };

    Position const prefer = target ? target->GetPosition() : from;

    bool const lethal = kind == LdwHazardKind::Shade || kind == LdwHazardKind::Blast;
    auto acceptInSight = [&accept, target, &from, lethal](float x, float y)
    { return accept(x, y) && (lethal || !target || target->IsWithinLOS(x, y, from.GetPositionZ())); };

    std::vector<EncounterHelpers::HazardCircle> circles;
    for (LdwHazard const& hazard : hazards)
        circles.push_back({hazard.pos, hazard.clear});

    Position spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, circles, LDW_DODGE_SWEEP, 2.0f,
                                                                        static_cast<float>(M_PI) / 8.0f, &prefer,
                                                                        acceptInSight);
    if (LdwIsEmpty(spot) && !lethal && target)
        spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, circles, LDW_DODGE_SWEEP, 2.0f,
                                                                   static_cast<float>(M_PI) / 8.0f, &prefer, accept);

    if (LdwIsEmpty(spot) && kind != LdwHazardKind::Shade)
    {
        circles.clear();
        for (LdwHazard const& hazard : hazards)
            circles.push_back({hazard.pos, hazard.trigger + 0.5f});

        spot = EncounterHelpers::FindNearestPositionClearOfHazards(bot, circles, LDW_DODGE_SWEEP, 2.0f,
                                                                   static_cast<float>(M_PI) / 8.0f, &prefer);
    }

    return spot;
}
}
