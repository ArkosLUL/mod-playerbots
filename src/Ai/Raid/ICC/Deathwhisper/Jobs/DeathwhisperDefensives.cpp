/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperDefensives.h"

#include <algorithm>

#include "Deathwhisper.h"
#include "DeathwhisperInterrupts.h"
#include "ICCSeams.h"
#include "BossAuraTriggers.h"
#include "RaidDifficulty.h"
#include "RaidHumanTankCall.h"
#include "RaidResistAura.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_HUMAN_CALL_MS = 250;
constexpr float LDW_SACRIFICE_MIN_PCT = 50.0f;
constexpr float LDW_GUARDIAN_REACH = 30.0f;

struct Incoming
{
    bool deformed = false;
    bool frostbolt = false;
    bool fanatic = false;
    bool low = false;
    uint32 hitMs = 0;

    bool Any() const { return deformed || frostbolt || fanatic || low; }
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
    bool const hurt = tank->GetHealthPct() < LDW_FANATIC_HEALTH_PCT;

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*tank, guid);
        if (LdwFanaticTank(add) != tank)
            continue;

        incoming.fanatic = incoming.fanatic || hurt;
        if (add->GetEntry() == NPC_LDW_DEFORMED_FANATIC && tank->IsWithinMeleeRange(add))
            incoming.deformed = true;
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

bool InCoverWindow(uint32 startMs)
{
    int32 const until = static_cast<int32>(startMs - getMSTime());
    return until <= static_cast<int32>(RAID_COVER_WINDOW_LEAD_MS) && until >= -static_cast<int32>(RAID_COVER_WINDOW_LATE_MS);
}

bool CoverReady(Player* member, RaidCover cover, Unit* around)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || !IsDutyBot(member) || member->getClass() != CLASS_PALADIN || IsDominated(member))
        return false;

    uint32 const spellId = RaidCoverSpellId(memberAI, cover);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || member->GetSpellHistory()->HasCooldown(spellId) || !CanPayFor(member, info))
        return false;

    if (cover == RaidCover::AuraMastery)
        return member->GetAuraOfRankedSpell(SPELL_FROST_RESISTANCE_AURA_RANK_1, member->GetGUID()) != nullptr;

    return RaidHasDivineGuardian(member) && member->GetHealthPct() >= LDW_SACRIFICE_MIN_PCT && around &&
           member->GetExactDist2d(around) <= LDW_GUARDIAN_REACH;
}

Player* CoverTurn(Player* bot, RaidCover cover, Unit* around)
{
    Player* turn = nullptr;
    for (Player* member : MembersOnMap(bot))
        if ((!turn || member->GetGUID() < turn->GetGUID()) && CoverReady(member, cover, around))
            turn = member;

    return turn;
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
        else if (incoming.fanatic)
            why = "you hold a fanatic under 60%";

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

bool GetLdwVolleyHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state || !state->breakMs || boss->HasAura(SPELL_LDW_MANA_BARRIER))
        return false;

    uint32 const now = getMSTime();
    uint32 const start =
        state->volleyMs ? state->volleyMs + LDW_VOLLEY_REPEAT_MS : state->breakMs + LDW_VOLLEY_FIRST_MS;
    int32 const until = static_cast<int32>(start - now);
    if (until > static_cast<int32>(2 * RAID_COVER_WINDOW_LEAD_MS) ||
        until < -static_cast<int32>(RAID_COVER_WINDOW_LATE_MS))
        return false;

    SpellInfo const* info =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT_VOLLEY, boss));
    if (!info)
        return false;

    SpellEffectInfo const& effect = info->Effects[EFFECT_0];
    hit = RaidPredictedHit();
    hit.startMs = start;
    hit.damage = static_cast<uint32>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));
    hit.school = SPELL_SCHOOL_MASK_FROST;
    return true;
}

RaidCover GetLdwVolleyCover(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    bool const volley = GetLdwVolleyHit(botAI, hit);
    if (volley && InCoverWindow(hit.startMs) && CoverTurn(botAI->GetBot(), RaidCover::AuraMastery, nullptr) == botAI->GetBot())
        return RaidCover::AuraMastery;

    RaidCover const cover = GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, volley ? &hit : nullptr);
    return cover == RaidCover::DivineSacrifice ? RaidCover::None : cover;
}

bool LdwBlastCoverDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PALADIN || !IsDutyBot(bot))
        return false;

    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state)
        return false;

    float const reach = IsRaid25Man(bot) ? LDW_BLAST_REACH_25H : LDW_BLAST_REACH_10H;
    SpellInfo const* blast =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_VENGEFUL_BLAST, boss));
    int64 const most = blast ? static_cast<int64>(blast->Effects[EFFECT_0].BasePoints) + blast->Effects[EFFECT_0].DieSides
                             : 0;
    std::vector<Player*> const members = MembersOnMap(bot);
    for (ObjectGuid const& guid : state->shades)
    {
        Creature* shade = ObjectAccessor::GetCreature(*bot, guid);
        Unit* target = shade && shade->IsAlive() ? shade->GetVictim() : nullptr;
        Player* victim = target ? target->ToPlayer() : nullptr;
        if (!victim || shade->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED) ||
            shade->GetExactDist2d(victim) >= LDW_BLAST_IMMINENT)
            continue;

        size_t const hit = IsHeroic(bot) ? static_cast<size_t>(std::count_if(members.begin(), members.end(),
                                                                             [victim, reach](Player* member)
                                                                             { return member->GetExactDist2d(victim) <= reach; }))
                                         : 1;
        bool const lethal = static_cast<int64>(victim->GetHealth()) <= most;
        if ((hit >= RAID_COVER_MIN_UNDER || lethal) && CoverTurn(bot, RaidCover::DivineSacrifice, victim) == bot)
            return true;
    }

    return false;
}

bool IsLdwVolleyCoverHeld(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    return GetLdwVolleyHit(botAI, hit) && RaidHitLeadIn(hit);
}

uint8 IccDeathwhisperResistSchools(PlayerbotAI* botAI, uint8 /*previous*/)
{
    Creature* boss = LdwBoss(botAI);
    return boss && !boss->HasAura(SPELL_LDW_MANA_BARRIER) ? RAID_RESIST_FROST : 0;
}

bool IccDeathwhisperFrostWantsMastery(PlayerbotAI* botAI) { return IccDeathwhisperResistSchools(botAI, 0) != 0; }
}
