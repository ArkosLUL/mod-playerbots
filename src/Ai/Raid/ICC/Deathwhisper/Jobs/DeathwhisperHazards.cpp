/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperHazards.h"

#include <algorithm>
#include <cmath>

#include "DeathwhisperState.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_SHADE_CONTACT = 6.0f;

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
        default:
            return 3;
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

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (add && add->IsAlive() && CastingMartyrdom(add))
            hazards.push_back({add->GetPosition(), LDW_MARTYRDOM_REACH, LDW_MARTYRDOM_REACH + LDW_DODGE_MARGIN,
                               LdwHazardKind::Martyrdom});
    }

    bool const heroic = IsHeroic(bot);
    float const blast = IsRaid25Man(bot) ? LDW_BLAST_REACH_25H : LDW_BLAST_REACH_10H;
    for (ObjectGuid const& guid : state.shades)
    {
        Creature* shade = ObjectAccessor::GetCreature(*bot, guid);
        Unit* victim = shade && shade->IsAlive() ? shade->GetVictim() : nullptr;
        if (!victim)
            continue;

        if (victim == bot)
            hazards.push_back({shade->GetPosition(), LDW_SHADE_TRIGGER, LDW_SHADE_CLEAR, LdwHazardKind::Shade});
        else if (heroic && victim->IsPlayer() && shade->GetExactDist2d(victim) < LDW_BLAST_IMMINENT)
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

bool LdwNearHazard(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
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

    if (LdwIsEmpty(spot))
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
