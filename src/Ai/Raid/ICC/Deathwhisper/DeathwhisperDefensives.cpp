/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperDefensives.h"

#include "DeathwhisperInterrupts.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_HUMAN_CALL_MS = 250;

struct Incoming
{
    bool deformed = false;
    bool frostbolt = false;
    bool low = false;
    uint32 hitMs = 0;

    bool Any() const { return deformed || frostbolt || low; }
    bool Physical() const { return deformed && !frostbolt && !low; }
};

bool AnyKickReady(Player* from, Creature* boss)
{
    for (Player* member : MembersOnMap(from))
        if (IsDutyBot(member) && LdwReadyInterrupt(member, boss))
            return true;

    return false;
}

Incoming IncomingFor(Player* tank, Creature* boss, LdwState const& state)
{
    Incoming incoming;
    if (!tank->IsAlive() || !tank->IsInCombat() || IsDominated(tank))
        return incoming;

    incoming.low = tank->GetHealthPct() < LDW_LOW_HEALTH_PCT;

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*tank, guid);
        if (add && add->IsAlive() && add->GetEntry() == NPC_LDW_DEFORMED_FANATIC && add->GetVictim() == tank &&
            tank->IsWithinMeleeRange(add))
        {
            incoming.deformed = true;
            break;
        }
    }

    Spell* cast = boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT, boss));
    if (cast && cast->m_targets.GetUnitTargetGUID() == tank->GetGUID())
    {
        int32 const left = cast->GetCastTimeRemaining();
        if (left >= 0 && left <= static_cast<int32>(LDW_FROSTBOLT_LAST_MS) && !AnyKickReady(tank, boss))
        {
            incoming.frostbolt = true;
            incoming.hitMs = static_cast<uint32>(left);
        }
    }

    return incoming;
}
}

void CallHumanTanks(PlayerbotAI* botAI, Creature* boss, LdwState& state)
{
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (state.humanCallMs && getMSTimeDiff(state.humanCallMs, now) < LDW_HUMAN_CALL_MS)
        return;
    state.humanCallMs = now;

    for (Player* member : MembersOnMap(bot))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        Incoming const incoming = IncomingFor(member, boss, state);
        uint32 const spellId = incoming.Any() ? ReadyTankDefensiveSpell(member, incoming.Physical(), 0, 0) : 0;
        if (!spellId)
            continue;

        char const* why = "you are low";
        if (incoming.frostbolt)
            why = "Frostbolt incoming";
        else if (incoming.deformed)
            why = "a Deformed Fanatic is on you";

        CallHumanTankDefensive(bot, member, spellId, incoming.hitMs, why, "ldw.humancall");
    }
}

uint32 LdwTankDefensive(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state)
        return 0;

    Incoming const incoming = IncomingFor(bot, boss, *state);
    if (!incoming.Any())
        return 0;

    return NextTankDefensive(botAI, bot, "ldw.defensive", incoming.Physical());
}
}
