/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothSupport.h"
#include "Creature.h"
#include "NaxxInterrupts.h"
#include "NaxxSpellIds.h"
#include "NaxxSupport.h"
#include "NothBlink.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxNoth
{
namespace
{
constexpr uint32 SPELL_CURSE_10 = 29213;
constexpr uint32 SPELL_CURSE_25 = 54835;

constexpr uint32 SPELL_ARCANE_EXPLOSION_10 = 54890;
constexpr uint32 SPELL_ARCANE_EXPLOSION_25 = 54891;
constexpr uint32 NEXT_IN_LINE_MS = 500;

constexpr std::ptrdiff_t MANY_ADDS = 3;
constexpr float ADD_TANK_LOW_PCT = 40.0f;
constexpr float CRIPPLED_LOW_PCT = 50.0f;

bool CastsExplosion(Creature* guardian)
{
    return guardian->FindCurrentSpellBySpellId(SPELL_ARCANE_EXPLOSION_10) ||
           guardian->FindCurrentSpellBySpellId(SPELL_ARCANE_EXPLOSION_25);
}

Creature* GuardianOf(Player* bot, KickTrack const& track)
{
    std::vector<Creature*> const& guardians = ViewOf(bot).adds[GUARDIANS];
    auto const guardian = std::find_if(guardians.begin(), guardians.end(),
                                       [&](Creature* creature) { return creature->GetGUID() == track.guardian; });
    return guardian != guardians.end() && CastsExplosion(*guardian) ? *guardian : nullptr;
}

std::ptrdiff_t AddsOn(Player* bot)
{
    std::ptrdiff_t count = 0;
    for (std::vector<Creature*> const& adds : ViewOf(bot).adds)
        count += std::count_if(adds.begin(), adds.end(), [bot](Creature* add) { return HeldBy(add) == bot; });
    return count;
}
}

Player* CursePatient(Player* bot)
{
    return Fighting(bot) && NothStateOf(bot).cursed.Get()
               ? CursedFor(bot, {SPELL_CURSE_10, SPELL_CURSE_25}, true)
               : nullptr;
}

void UpdateCurses(NothEncounterState& state, Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    bool const wasClean = !state.cursed.Get();
    state.cursed =
        std::count_if(raid.begin(), raid.end(), [](Player* member)
                      { return NaxxSpellIds::HasAnyAura(member, {SPELL_CURSE_10, SPELL_CURSE_25}); });
    if (!wasClean || !state.cursed.Get())
        return;

    for (Player* member : raid)
        if (IsDutyBot(member) && CursePatient(member))
            CutCast(member);
}

Creature* GuardianToKick(Player* bot)
{
    if (!Fighting(bot) || ViewOf(bot).adds[GUARDIANS].empty())
        return nullptr;

    for (KickTrack const& track : NothStateOf(bot).kicks)
        if (Creature* guardian = track.kicker == bot->GetGUID() ? GuardianOf(bot, track) : nullptr)
            return ReadyInterrupt(bot, guardian) ? guardian : nullptr;

    return nullptr;
}

bool KickGuardian(Player* bot)
{
    Creature* guardian = GuardianToKick(bot);
    return guardian && AiOf(bot)->CastSpell(ReadyInterrupt(bot, guardian), guardian);
}

void UpdateKicks(NothEncounterState& state, Player* bot, uint32 now)
{
    std::erase_if(state.kicks, [bot](KickTrack const& track) { return !GuardianOf(bot, track); });
    for (Creature* guardian : ViewOf(bot).adds[GUARDIANS])
    {
        bool const known = std::any_of(state.kicks.begin(), state.kicks.end(), [guardian](KickTrack const& track)
                                       { return track.guardian == guardian->GetGUID(); });
        if (known || !CastsExplosion(guardian))
            continue;

        state.guardianCasts = state.guardianCasts.Get() + 1;
        state.kicks.push_back({guardian->GetGUID(), ObjectGuid::Empty, now, {}});
    }

    for (KickTrack& track : state.kicks)
    {
        if (track.kicker && getMSTimeDiff(track.askedMs, now) < NEXT_IN_LINE_MS)
            continue;

        auto const mayAsk = [&](Player* member)
        {
            return !track.asked.count(member->GetGUID()) &&
                   std::none_of(state.kicks.begin(), state.kicks.end(), [member](KickTrack const& other)
                                { return other.kicker == member->GetGUID(); });
        };
        Player* next = NextInterrupter(bot, GuardianOf(bot, track), mayAsk);
        track.kicker = next ? next->GetGUID() : ObjectGuid::Empty;
        if (!next)
            continue;

        track.asked.insert(next->GetGUID());
        track.askedMs = now;
        state.kicker = next->GetGUID();
        CutCast(next);
    }

    if (state.kicks.empty())
        state.kicker = ObjectGuid::Empty;
}

uint32 TankButton(Player* bot, char const* note)
{
    if (!Fighting(bot) || !PlayerbotAI::IsTank(bot))
        return 0;

    std::ptrdiff_t const adds = AddsOn(bot);
    bool const crowded = adds >= MANY_ADDS || (adds && bot->GetHealthPct() < ADD_TANK_LOW_PCT);
    bool const crippled = bot == BossTank(bot) && HeldBy(ViewOf(bot).boss) == bot && Crippled(bot) &&
                          bot->GetHealthPct() < CRIPPLED_LOW_PCT;
    return crowded || crippled ? NextPhysicalDefensive(AiOf(bot), bot, note, 0) : 0;
}
}
