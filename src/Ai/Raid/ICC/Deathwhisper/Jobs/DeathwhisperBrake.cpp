/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperBrake.h"

#include <algorithm>
#include <limits>
#include <vector>

#include "DeathwhisperTargets.h"
#include "EncounterHelpers.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "RaidRedirectThreat.h"
#include "ThreatManager.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
bool FarFrom(Player* member, Creature* boss)
{
    return !PlayerbotAI::IsMelee(member) && member->GetExactDist2d(boss) > LDW_FAR_THREAT_YARDS;
}

bool AreaCappedOn(Player* bot, Unit* add)
{
    if (!LdwHitsHard(add) || !HeldByTank(add))
        return false;

    Unit* holder = add->GetVictim();
    if (holder == bot)
        return false;

    float const held = add->GetThreatMgr().GetThreat(holder);
    float const own = add->GetThreatMgr().GetThreat(bot);
    float const cap = add->IsWithinMeleeRange(bot) ? LDW_AREA_CAP_MELEE : LDW_AREA_CAP_RANGED;
    return held > 0.0f && own > 0.0f && own >= cap * held;
}

std::vector<Creature*> MinionsOn(Player* bot, Unit* target)
{
    std::vector<Creature*> out;
    for (Unit* controlled : bot->m_Controlled)
    {
        Creature* minion = controlled ? controlled->ToCreature() : nullptr;
        if (minion && !minion->IsTotem() && EncounterHelpers::IsControllableMinion(minion) &&
            minion->GetVictim() == target)
            out.push_back(minion);
    }

    return out;
}

bool OwnStopDue(PlayerbotAI* botAI, Creature* boss)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    return state && EncounterHelpers::IsAttackingTarget(bot, boss) &&
           (state->push.Get() || !LdwRedirectsOntoHerTank(bot, *state));
}
}

float LdwHerThreatShare(Player* member, Creature* boss)
{
    float top = 0.0f;
    for (Player* other : MembersOnMap(member))
        if (other != member && IsTankPlayer(other))
            top = std::max(top, boss->GetThreatMgr().GetThreat(other));

    return top > 0.0f ? boss->GetThreatMgr().GetThreat(member) / top : 0.0f;
}

float LdwHerStopShare(Player* member, Creature* boss)
{
    return LdwHerThreatShare(member, boss) / (FarFrom(member, boss) ? LDW_FAR_THREAT_CAP : LDW_THREAT_CAP);
}

void UpdateBrake(Player* bot, Creature* boss, LdwState& state)
{
    bool hold = false;
    if (IsDutyBot(bot) && IsRaidDpsBot(bot) && !boss->HasAura(SPELL_LDW_MANA_BARRIER))
    {
        bool const distant = FarFrom(bot, boss);
        float const cap = distant ? LDW_FAR_THREAT_CAP : LDW_THREAT_CAP;
        float const release = distant ? LDW_FAR_THREAT_RELEASE : LDW_THREAT_RELEASE;
        hold = (state.open.Get() && !LdwRedirectsOntoHerTank(bot, state)) ||
               LdwHerThreatShare(bot, boss) >= (state.braked.count(bot->GetGUID()) ? release : cap);
    }

    if (hold)
        state.braked.insert(bot->GetGUID());
    else
        state.braked.erase(bot->GetGUID());
}

bool LdwThreatBraked(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    return state && state->braked.count(bot->GetGUID());
}

bool LdwPushHeld(PlayerbotAI* botAI)
{
    LdwState const* state = LiveState(botAI);
    return state && state->push.Get();
}

bool LdwOpenHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    return state && state->open.Get() && IsDutyBot(bot) && IsRaidDpsBot(bot);
}

bool LdwRedirectsOntoHerTank(Player* bot, LdwState const& state)
{
    auto const redirect = state.redirectTank.find(bot->GetGUID());
    if (redirect == state.redirectTank.end() ||
        (redirect->second != state.herTank && redirect->second != state.pickup.Get()))
        return false;

    return bot->HasAura(SPELL_LDW_MISDIRECTION) || bot->HasAura(SPELL_MISDIRECTION_PROC) ||
           bot->HasAura(SPELL_LDW_TRICKS_OF_THE_TRADE) || bot->HasAura(SPELL_LDW_TRICKS_PROC);
}

bool LdwPetHeld(PlayerbotAI* botAI, Unit* pick)
{
    return pick && (LdwPushHeld(botAI) || LdwOpenHeld(botAI)) && pick == LdwBoss(botAI);
}

bool LdwPushStopDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss =
        (LdwPushHeld(botAI) || LdwOpenHeld(botAI)) && !IsDominated(bot) ? LdwBoss(botAI) : nullptr;
    return boss && (OwnStopDue(botAI, boss) || !MinionsOn(bot, boss).empty());
}

bool LdwStopPush(PlayerbotAI* botAI)
{
    if (!LdwPushStopDue(botAI))
        return false;

    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    bool const self = OwnStopDue(botAI, boss) && EncounterHelpers::StopAttackingTarget(bot, boss);
    std::vector<Creature*> const minions = MinionsOn(bot, boss);
    Unit* pick = minions.empty() ? nullptr : LdwTarget(botAI);
    for (Creature* minion : minions)
        if (!pick || pick == boss || !EncounterHelpers::CommandPetAttack(minion, pick))
            minion->AttackStop();

    if (!self && minions.empty())
        return false;

    RaidObs::Note(bot, LdwPushHeld(botAI) ? "ldw.pushstop" : "ldw.openstop",
                  minions.empty() ? "self" : (self ? "both" : "pet"));
    return true;
}

bool LdwDominateDue(PlayerbotAI* botAI)
{
    LdwState const* state = LiveState(botAI);
    return state && state->dominateDue.Get();
}

bool LdwCappedOnAdd(Player* bot, Unit* add, bool onIt)
{
    if (!LdwHitsHard(add) || !HeldByTank(add))
        return false;

    Unit* holder = add->GetVictim();
    if (holder == bot)
        return false;

    float const held = add->GetThreatMgr().GetThreat(holder);
    float const own = add->GetThreatMgr().GetThreat(bot);
    return held > 0.0f && own > 0.0f && own >= (onIt ? LDW_THREAT_CAP : LDW_THREAT_RELEASE) * held;
}

bool LdwFreshFanatic(LdwState const& state, Unit* add)
{
    if (!add || add->GetEntry() != NPC_LDW_CULT_FANATIC || !state.addTankUp || HeldByTank(add) ||
        state.addsHeld.count(add->GetGUID()))
        return false;

    auto const seen = state.addsSeen.find(add->GetGUID());
    return seen != state.addsSeen.end() && getMSTimeDiff(seen->second, getMSTime()) < LDW_FRESH_HOLD_MS;
}

bool LdwCappedAddNear(PlayerbotAI* botAI, Unit* target)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state || !IsRaidDpsBot(bot))
        return false;

    for (ObjectGuid const& guid : state->adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || !add->IsAlive())
            continue;

        bool const inReach = bot->GetExactDist2d(add) <= LDW_BRAKE_AREA_REACH ||
                             (target && target->GetExactDist2d(add) <= LDW_BRAKE_AREA_REACH);
        if (inReach && AreaCappedOn(bot, add))
            return true;
    }

    return false;
}

float LdwPullShare(Unit* add, Player* tank)
{
    if (!LdwHitsHard(add))
        return 0.0f;

    ThreatManager& threat = add->GetThreatMgr();
    float top = 0.0f;
    for (ThreatReference const* ref : threat.GetUnsortedThreatList())
    {
        Unit* rival = ref->GetVictim();
        Player* player = rival ? rival->ToPlayer() : nullptr;
        if (!rival || rival == tank || !ref->IsAvailable() || (player && IsTankPlayer(player)))
            continue;

        top = std::max(top, ref->GetThreat());
    }

    float const own = threat.GetThreat(tank);
    if (own > 0.0f)
        return top / own;

    return top > 0.0f ? std::numeric_limits<float>::max() : 0.0f;
}
}
