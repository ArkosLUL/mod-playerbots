/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideCovers.h"

#include <algorithm>
#include <vector>

#include "BossAuraTriggers.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccPutricide
{
namespace
{
constexpr float ERUPTION_COVER_SECONDS = 3.0f;
constexpr int32 ERUPTION_SEARCH_MS = 1000;
constexpr float GUARDIAN_REACH = 26.0f;
constexpr float INSTANT_ERUPTION_REACH = 15.0f;
constexpr uint32 INSTANT_ERUPTION_SHARE = 3;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr int32 COVER_CAST_SLACK_MS = 500;
constexpr uint8 P3_COVER_STACKS = 3;
constexpr uint8 P3_TURN = 4;

uint32 CoverSpell(Player* member, RaidCover cover)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->getClass() != CLASS_PALADIN || !IsDutyBot(member) || !member->IsAlive() ||
        RiddenAbomination(member))
        return 0;

    if (cover == RaidCover::AuraMastery &&
        !member->GetAuraOfRankedSpell(SPELL_SHADOW_RESISTANCE_AURA_RANK_1, member->GetGUID()))
        return 0;

    if (cover == RaidCover::DivineSacrifice &&
        (!RaidHasDivineGuardian(member) || member->GetHealthPct() < SACRIFICE_MIN_PCT))
        return 0;

    return RaidCoverSpellId(memberAI, cover);
}

bool Ready(Player* member, RaidCover cover)
{
    uint32 const spellId = CoverSpell(member, cover);
    return spellId && !member->GetSpellHistory()->HasCooldown(spellId);
}

bool CoverRunning(std::vector<Player*> const& members)
{
    return std::any_of(members.begin(), members.end(),
                       [](Player* member)
                       {
                           return member->HasAura(SPELL_PP_AURA_MASTERY) ||
                                  member->HasAura(SPELL_PP_DIVINE_GUARDIAN);
                       });
}

int32 GuardianLeftMs(std::vector<Player*> const& members)
{
    int32 left = 0;
    for (Player* member : members)
        if (Aura const* guardian = member->GetAura(SPELL_PP_DIVINE_GUARDIAN))
            left = std::max(left, guardian->GetDuration());

    return left;
}

Player* Dealt(PpState const& st, std::vector<Player*> const& members, RaidCover& cover)
{
    for (auto const& [guid, held] : st.cover)
        for (Player* member : members)
            if (member->GetGUID() == guid)
            {
                cover = held;
                return member;
            }

    return nullptr;
}

void DropDeal(PpState& st)
{
    while (!st.cover.empty())
        st.cover.erase(ObjectGuid(st.cover.begin()->first));
}

uint8 HottestStack(PpState const& st)
{
    uint8 hottest = 0;
    for (auto const& [guid, stacks] : st.mutated)
        hottest = std::max(hottest, stacks);

    return hottest;
}

Player* FindMember(std::vector<Player*> const& members, ObjectGuid guid)
{
    auto const itr = std::find_if(members.begin(), members.end(),
                                  [guid](Player* member) { return member->GetGUID() == guid; });
    return itr != members.end() ? *itr : nullptr;
}

struct Eruption
{
    ObjectGuid ooze;
    ObjectGuid victim;
    Unit* anchor = nullptr;
    float eta = 0.0f;
};

float AdhesiveCastLeft(Creature* ooze)
{
    Spell* cast = ooze->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (!cast || cast->getState() != SPELL_STATE_PREPARING ||
        cast->GetSpellInfo()->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_ADHESIVE, ooze))
        return -1.0f;

    return std::max(0, cast->GetCastTimeRemaining()) / 1000.0f;
}

bool RaidOn(Creature* ooze, std::vector<Player*> const& members)
{
    uint32 alive = 0;
    uint32 close = 0;
    for (Player* member : members)
        if (member->IsAlive())
        {
            ++alive;
            close += member->GetExactDist2d(ooze) <= INSTANT_ERUPTION_REACH;
        }

    return alive && close * INSTANT_ERUPTION_SHARE >= alive;
}

Eruption NextEruption(PpState const& st, Creature* boss, std::vector<Player*> const& members)
{
    Eruption next;
    float soonest = 0.0f;
    int32 const guardedMs = GuardianLeftMs(members);
    for (Add const& add : st.oozes)
    {
        Creature* ooze = boss->GetMap()->GetCreature(add.guid);
        if (!ooze || !ooze->IsAlive())
            continue;

        float eta = 0.0f;
        Unit* anchor = nullptr;
        if (add.victim.IsEmpty())
        {
            eta = AdhesiveCastLeft(ooze);
            if (eta < 0.0f || !RaidOn(ooze, members))
                continue;

            anchor = ooze;
        }
        else
        {
            Player* victim = FindMember(members, add.victim);
            if (!victim || !victim->IsAlive())
                continue;

            float const speed = ooze->GetSpeed(ooze->IsWalking() ? MOVE_WALK : MOVE_RUN);
            eta = speed > 0.0f ? ooze->GetExactDist2d(victim) / speed : 0.0f;
            if (st.coveredOoze == add.guid && st.coveredVictim == add.victim)
                continue;

            anchor = victim;
        }

        if (eta > ERUPTION_COVER_SECONDS || (next.anchor && eta >= soonest) ||
            guardedMs >= static_cast<int32>(eta * 1000.0f) + ERUPTION_SEARCH_MS)
            continue;

        next.ooze = add.guid;
        next.victim = add.victim;
        next.anchor = anchor;
        next.eta = eta;
        soonest = eta;
    }

    return next;
}

void WakeDealt(Player* member, Eruption const& next)
{
    if (next.anchor)
        WakeFromCast(member, static_cast<int32>(next.eta * 1000.0f) - COVER_CAST_SLACK_MS);
}
}

void UpdateCovers(PpState& st, Creature* boss, std::vector<Player*> const& members)
{
    RaidCover held = RaidCover::None;
    Player* holder = Dealt(st, members, held);
    PlayerbotAI* holderAI = holder ? GET_PLAYERBOT_AI(holder) : nullptr;
    uint32 const heldSpell = holderAI ? RaidCoverSpellId(holderAI, held) : 0;
    if (heldSpell && holder->GetSpellHistory()->HasCooldown(heldSpell))
    {
        if (st.coverOoze.IsEmpty())
            ++st.p3Covers;
        else
        {
            st.coveredOoze = st.coverOoze;
            st.coveredVictim = st.coverVictim;
        }

        DropDeal(st);
        holder = nullptr;
    }

    Eruption const next = NextEruption(st, boss, members);
    Unit* due = next.anchor;
    RaidCover want = RaidCover::None;
    if (due)
        want = RaidCover::DivineSacrifice;
    else if (st.phase == 3 && !CoverRunning(members) && HottestStack(st) >= P3_COVER_STACKS)
        want = st.p3Covers % P3_TURN < P3_TURN - 1 ? RaidCover::DivineSacrifice : RaidCover::AuraMastery;

    if (want == RaidCover::None)
    {
        DropDeal(st);
        return;
    }

    ObjectGuid const forOoze = due ? next.ooze : ObjectGuid::Empty;
    ObjectGuid const forVictim = due ? next.victim : ObjectGuid::Empty;
    auto const usable = [due](Player* member, RaidCover cover)
    { return Ready(member, cover) && (!due || member->GetExactDist2d(due) <= GUARDIAN_REACH); };

    RaidCover const other = want == RaidCover::DivineSacrifice ? RaidCover::AuraMastery : RaidCover::DivineSacrifice;
    std::vector<RaidCover> const kinds = due ? std::vector<RaidCover>{want} : std::vector<RaidCover>{want, other};
    for (RaidCover kind : kinds)
    {
        if (holder && held == kind && st.coverOoze == forOoze && st.coverVictim == forVictim && usable(holder, kind))
        {
            WakeDealt(holder, next);
            return;
        }

        Player* pick = nullptr;
        for (Player* member : members)
        {
            if (!usable(member, kind))
                continue;

            if (!pick || (due ? member->GetExactDist2d(due) < pick->GetExactDist2d(due)
                              : member->GetGUID() < pick->GetGUID()))
                pick = member;
        }

        if (pick)
        {
            DropDeal(st);
            st.cover.Set(pick->GetGUID(), kind);
            st.coverOoze = forOoze;
            st.coverVictim = forVictim;
            WakeDealt(pick, next);
            return;
        }
    }

    DropDeal(st);
}

RaidCover GetPpCover(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    if (!st)
        return RaidCover::None;

    Player* bot = botAI->GetBot();
    auto const itr = st->cover.find(bot->GetGUID());
    if (itr == st->cover.end())
        return RaidCover::None;

    uint32 const spellId = RaidCoverSpellId(botAI, itr->second);
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? itr->second : RaidCover::None;
}

bool IccPutricideShadowWantsMastery(PlayerbotAI* /*botAI*/) { return true; }
}
