/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadInterrupts.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <tuple>

namespace NaxxKelthuzad
{
std::vector<std::string> const CLASS_INTERRUPTS = {
    "kick", "kick on enemy healer", "pummel", "pummel on enemy healer", "shield bash", "shield bash on enemy healer",
    "mind freeze", "strangulate", "wind shear", "wind shear on enemy healer", "counterspell",
    "counterspell on enemy healer", "silencing shot"};

namespace
{
constexpr uint32 SPELL_FROSTBOLT_10 = 28478;
constexpr uint32 SPELL_FROSTBOLT_25 = 55802;
constexpr uint32 NEXT_IN_LINE_MS = 700;

struct Interrupter
{
    uint8 playerClass;
    uint32 spellId;
};

constexpr Interrupter INTERRUPTS[] = {
    {CLASS_ROGUE, 1766},   {CLASS_WARRIOR, 6552}, {CLASS_WARRIOR, 72}, {CLASS_DEATH_KNIGHT, 47528},
    {CLASS_SHAMAN, 57994}, {CLASS_HUNTER, 34490}, {CLASS_MAGE, 2139},  {CLASS_DEATH_KNIGHT, 47476}};

uint32 CooldownOf(uint32 spellId) { return sSpellMgr->AssertSpellInfo(spellId)->GetRecoveryTime(); }

uint32 InterruptOf(Player* member, Creature* boss)
{
    if (!IsDutyBot(member) || !member->IsAlive() || Chained(member) || Frozen(member))
        return 0;

    for (Interrupter const& row : INTERRUPTS)
        if (row.playerClass == member->getClass() && ReadySpell(member, row.spellId, boss) &&
            EncounterHelpers::IsInSpellReach(member, boss, row.spellId))
            return row.spellId;

    return 0;
}

Player* NextInterrupter(KelthuzadEncounterState const& state, Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    return Lowest(LivingRaiders(bot),
                  [&](Player* member) { return !state.asked.count(member->GetGUID()) && InterruptOf(member, boss); },
                  [boss](Player* member)
                  {
                      return std::make_tuple(PlayerbotAI::IsTank(member), StandsOff(member),
                                             CooldownOf(InterruptOf(member, boss)), member->GetGUID());
                  });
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

    Player* next = NextInterrupter(state, bot);
    state.interrupter = next ? next->GetGUID() : ObjectGuid::Empty;
    state.boltOpen = !next;
    if (!next)
        return;

    state.asked.insert(next->GetGUID());
    state.askedMs = now;
    CutCast(next);
}
}
