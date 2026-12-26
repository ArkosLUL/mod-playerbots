/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsBallEscape.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "FactionChampionsBallCommon.h"
#include "FactionChampionsBallKite.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsTargets.h"
#include "GameObject.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ToCRaidWide.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr std::array<uint32, 6> DRAGONS_BREATH = {42950, 42949, 33043, 33042, 33041, 31661};
constexpr std::array<uint32, 5> SHADOWFURY = {47847, 47846, 30414, 30413, 30283};

constexpr float ESCAPE_MIN_GAIN = 12.0f;
constexpr float BLINK_DIST = 20.0f;
constexpr uint32 SPELL_BLINK = 1953;
constexpr uint32 SPELL_DEMONIC_CIRCLE_SUMMON = 48018;
constexpr uint32 SPELL_DEMONIC_CIRCLE_TELEPORT = 48020;
constexpr uint32 SPELL_DEMONIC_CIRCLE_IN_RANGE = 62388;
constexpr int32 CIRCLE_REFRESH_MS = 60000;

constexpr float BLINK_FLEE_RADIUS = 15.0f;
constexpr float LANDING_MIN_CLEAR = 12.0f;
constexpr uint32 SPELL_DISENGAGE = 781;
constexpr uint32 SPELL_FROST_TRAP = 13809;
constexpr float FROST_TRAP_SLICK = 10.0f;
constexpr float DISENGAGE_DIST = 15.0f;

struct Trouble
{
    Player* bot;
    std::vector<Unit*> champions;
    std::vector<Unit*> on;
    Unit* nearest;

    bool GripGuarded(Unit* champion) const
    {
        FactionChampionsDefenceState const* defence = DefenceOf(bot);
        return defence && Guarded(*defence, champion);
    }

    template <class Spares>
    bool Spared(Unit* centre, float radius, Spares const& spares) const
    {
        return std::ranges::none_of(champions,
                                    [&](Unit* champion)
                                    {
                                        return champion->GetExactDist2d(centre) <=
                                                   radius + champion->GetCombatReach() &&
                                               (spares(champion) || GripGuarded(champion));
                                    });
    }

    EscapeCast Area(std::span<uint32 const> ranks, Unit* at, bool fear) const
    {
        uint32 const rank = FirstKnownRank(bot, ranks);
        SpellInfo const* info = ReadyInstant(bot, rank);
        Unit* kill = info && fear ? KillTarget(bot) : nullptr;
        return info && Spared(at, SpellRadius(info, bot),
                              [kill](Unit* champion) { return champion == kill || HeldByBreakableCc(champion); })
                   ? EscapeCast{rank, at, std::nullopt}
                   : EscapeCast{};
    }
};

EscapeCast Blink(Trouble const& trouble)
{
    Player* bot = trouble.bot;
    if (!ReadyInstant(bot, SPELL_BLINK))
        return {};

    std::vector<Unit*> const melee = MeleeOf(trouble.champions);
    std::vector<Point> close;
    for (Unit* champion : melee)
        if (bot->GetExactDist2d(champion) <= BLINK_FLEE_RADIUS)
            close.push_back(At(champion));

    Point const from = Toward(MeanOf(close), At(bot));
    std::vector<HazardCircle> const hazards = AoeClearances(bot);
    EscapeCast blink;
    float bestClear = LANDING_MIN_CLEAR;
    for (float turn : {0.0f, 30.0f, -30.0f, 60.0f, -60.0f, 90.0f, -90.0f})
    {
        Point const dir = Rotate(from, turn);
        Position const landing = Along(bot->GetPosition(), dir, BLINK_DIST);
        float const clear = Clearance(melee, landing);
        if (clear < bestClear || !Clear(landing, hazards))
            continue;

        bestClear = clear;
        blink = {SPELL_BLINK, bot, Position::NormalizeOrientation(std::atan2(dir.y, dir.x))};
    }

    return blink;
}

EscapeCast CircleTeleport(Trouble const& trouble)
{
    Player* bot = trouble.bot;
    GameObject* circle = bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON);
    if (!circle || !bot->HasAura(SPELL_DEMONIC_CIRCLE_IN_RANGE) || !ReadyInstant(bot, SPELL_DEMONIC_CIRCLE_TELEPORT))
        return {};

    std::vector<Point> on;
    for (Unit* champion : trouble.on)
        on.push_back(At(champion));

    Point const mean = MeanOf(on);
    return Distance(At(circle), mean) >= Distance(At(bot), mean) + ESCAPE_MIN_GAIN &&
                   Clearance(MeleeOf(trouble.champions), circle->GetPosition()) >= LANDING_MIN_CLEAR &&
                   Clear(circle->GetPosition(), AoeClearances(bot))
               ? EscapeCast{SPELL_DEMONIC_CIRCLE_TELEPORT, bot, std::nullopt}
               : EscapeCast{};
}

EscapeCast DeathCoil(Trouble const& trouble)
{
    uint32 const coil = FirstKnownRank(trouble.bot, DEATH_COIL_RANKS);
    return ReadyInstant(trouble.bot, coil) && trouble.nearest != KillTarget(trouble.bot) &&
                   !trouble.GripGuarded(trouble.nearest)
               ? EscapeCast{coil, trouble.nearest, std::nullopt}
               : EscapeCast{};
}

EscapeCast FrostTrap(Trouble const& trouble)
{
    Player* bot = trouble.bot;
    return ReadyInstant(bot, SPELL_FROST_TRAP) &&
                   trouble.Spared(bot, FROST_TRAP_SLICK + DEFAULT_WORLD_OBJECT_SIZE,
                                  [bot](Unit* champion) { return ChampionIs(bot, champion, &Champion::iced); })
               ? EscapeCast{SPELL_FROST_TRAP, bot, std::nullopt}
               : EscapeCast{};
}

EscapeCast Disengage(Trouble const& trouble)
{
    Player* bot = trouble.bot;
    if (bot->GetExactDist2d(trouble.nearest) > trouble.nearest->GetMeleeRange(bot) ||
        !ReadyInstant(bot, SPELL_DISENGAGE))
        return {};

    float const facing = bot->GetAngle(trouble.nearest);
    Position const landing = Along(bot->GetPosition(), {-std::cos(facing), -std::sin(facing)}, DISENGAGE_DIST);
    return Clear(landing, AoeClearances(bot)) ? EscapeCast{SPELL_DISENGAGE, bot, facing} : EscapeCast{};
}

template <class... Tries>
EscapeCast FirstOf(Tries const&... tries)
{
    EscapeCast cast;
    static_cast<void>((static_cast<bool>(cast = tries()) || ...));
    return cast;
}
}

EscapeCast EscapeOrder(Player* bot)
{
    if (!StaysPut(bot) || !InControl(bot))
        return {};

    Trouble trouble{bot, ChampionsInCombat(bot), {}, nullptr};
    auto const gap = [bot](Unit* champion) { return bot->GetExactDist2d(champion) - SwingReach(champion, bot); };
    for (Unit* champion : trouble.champions)
        if (IsMelee(champion) && champion->GetVictim() == bot && !champion->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
            gap(champion) <= 0.0f)
            trouble.on.push_back(champion);

    trouble.nearest = Lowest(trouble.on, [](Unit*) { return true; }, gap);
    if (!trouble.nearest)
        return {};

    switch (bot->getClass())
    {
        case CLASS_MAGE:
            return FirstOf([&] { return trouble.Area(FROST_NOVA, bot, false); }, [&] { return Blink(trouble); },
                           [&]
                           {
                               EscapeCast breath = trouble.Area(DRAGONS_BREATH, bot, true);
                               if (breath)
                                   breath.facing = bot->GetAngle(trouble.nearest);

                               return breath;
                           });
        case CLASS_WARLOCK:
            return FirstOf([&] { return trouble.Area(SHADOWFURY, trouble.nearest, false); },
                           [&] { return CircleTeleport(trouble); },
                           [&] { return trouble.Area(HOWL_OF_TERROR, bot, true); },
                           [&] { return DeathCoil(trouble); });
        case CLASS_PRIEST:
            return trouble.Area(PSYCHIC_SCREAM, bot, true);
        case CLASS_HUNTER:
            return FirstOf([&] { return FrostTrap(trouble); }, [&] { return Disengage(trouble); });
        default:
            return {};
    }
}

bool CastEscape(Player* bot)
{
    EscapeCast const cast = EscapeOrder(bot);
    if (!cast)
        return false;

    bot->InterruptNonMeleeSpells(false);
    if (cast.facing)
        bot->SetOrientation(*cast.facing);

    if (!AiOf(bot)->CastSpell(cast.spell, cast.target))
        return false;

    RaidObs::Note(bot, "fc.escape", std::string(sSpellMgr->GetSpellInfo(cast.spell)->SpellName[0]));
    return true;
}

bool CircleDue(Player* bot)
{
    PlayerbotAI* botAI = AiOf(bot);
    if (bot->getClass() != CLASS_WARLOCK || !bot->IsAlive() || bot->IsInCombat() ||
        !bot->HasSpell(SPELL_DEMONIC_CIRCLE_SUMMON) || GetToCStagingBoss(botAI) != ToCStagingBoss::Champions ||
        !IsToCStagingHeld(botAI) || IsToCStagingRestHeld(botAI))
        return false;

    Aura const* circle = bot->GetAura(SPELL_DEMONIC_CIRCLE_SUMMON, bot->GetGUID());
    return !circle || (circle->GetDuration() >= 0 && circle->GetDuration() < CIRCLE_REFRESH_MS);
}

bool SummonCircle(Player* bot)
{
    return CircleDue(bot) && AiOf(bot)->CastSpell(SPELL_DEMONIC_CIRCLE_SUMMON, bot);
}
}
