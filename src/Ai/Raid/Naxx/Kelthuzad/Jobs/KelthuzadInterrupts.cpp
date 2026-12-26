/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadInterrupts.h"
#include "Creature.h"
#include "NaxxInterrupts.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxKelthuzad
{
namespace
{
constexpr uint32 SPELL_FROSTBOLT_10 = 28478;
constexpr uint32 SPELL_FROSTBOLT_25 = 55802;
constexpr uint32 NEXT_IN_LINE_MS = 700;

uint32 InterruptOf(Player* member, Creature* boss)
{
    return Chained(member) || Frozen(member) ? 0 : ReadyInterrupt(member, boss);
}

bool CastsFrostbolt(Creature* boss)
{
    return boss->FindCurrentSpellBySpellId(SPELL_FROSTBOLT_10) || boss->FindCurrentSpellBySpellId(SPELL_FROSTBOLT_25);
}
}

uint32 InterruptDue(Player* bot)
{
    bool const asked = Fighting(bot) && KelthuzadStateOf(bot).interrupter.Get() == bot->GetGUID();
    return asked ? InterruptOf(bot, ViewOf(bot).boss) : 0;
}

bool Interrupt(Player* bot)
{
    uint32 const spellId = InterruptDue(bot);
    return spellId && AiOf(bot)->CastSpell(spellId, ViewOf(bot).boss);
}

void UpdateInterrupter(KelthuzadEncounterState& state, Player* bot, uint32 now)
{
    if (!CastsFrostbolt(ViewOf(bot).boss))
    {
        state.boltUp = false;
        state.boltOpen = false;
        state.interrupter = ObjectGuid::Empty;
        state.asked.clear();
        return;
    }

    if (!state.boltUp)
        state.bolts = state.bolts.Get() + 1;
    state.boltUp = true;

    std::vector<Player*> const raid = LivingRaiders(bot);
    bool const waits = state.interrupter.Get() && getMSTimeDiff(state.askedMs, now) < NEXT_IN_LINE_MS &&
                       std::any_of(raid.begin(), raid.end(), [&state](Player* member)
                                   { return member->GetGUID() == state.interrupter.Get() && !Frozen(member); });
    if (waits)
        return;

    Player* next = NextInterrupter(bot, ViewOf(bot).boss, [&state](Player* member)
                                   { return !state.asked.count(member->GetGUID()) && !Chained(member) && !Frozen(member); });
    state.interrupter = next ? next->GetGUID() : ObjectGuid::Empty;
    state.boltOpen = !next;
    if (!next)
        return;

    state.asked.insert(next->GetGUID());
    state.askedMs = now;
    CutCast(next);
}
}
