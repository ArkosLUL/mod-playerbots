/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsState.h"

#include <cstdio>

#include "IcehowlCharge.h"
#include "JormungarsBile.h"
#include "JormungarsCure.h"
#include "JormungarsMoves.h"
#include "JormungarsPools.h"
#include "NorthrendBeastsTanks.h"
#include "ObjectAccessor.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "ToCEncounterGate.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_SLIME_POOL_AURA = 66882;
constexpr float POOL_SEARCH_RADIUS = 200.0f;
constexpr uint32 POOL_SEARCH_INTERVAL_MS = 500;
constexpr uint32 ROLE_REFRESH_MS = 1000;
constexpr uint32 SETTLE_MS = 500;
constexpr float SETTLE_MOVE = 0.5f;
constexpr float SETTLE_TURN_DEG = 5.0f;
constexpr uint32 SPEW_FIRST_MS = 11000;
constexpr uint32 SPEW_REPEAT_MS = 22000;
constexpr uint32 SPEW_LEAD_MS = 4000;
constexpr uint32 SPEW_NOTE_TTL_MS = 3500;
static_assert(SPEW_LEAD_MS < SPEW_FIRST_MS, "spew lead");

struct WormSpells
{
    uint32 spew;
    uint32 spewTick;
    uint32 spray;
};
constexpr std::array<WormSpells, SLOT_COUNT> WORM_SPELLS = {{{66818, 66819, 66901}, {66821, 66820, 66902}}};

void NoteSpew(Creature* worm, uint32 spewTick)
{
    if (!RaidObs::Active())
        return;

    char params[80];
    snprintf(params, sizeof(params), "\"facing\":%.2f,\"arc\":%.1f,\"range\":%.1f", worm->GetOrientation(),
             HalfArcOf(spewTick) * 180.0f / RAID_PI, WORM_SPEW_HIT_RANGE);
    RaidObs::NoteHazard(worm->GetMap(), spewTick, worm->GetPosition(), "wedge", params, SPEW_NOTE_TTL_MS);
}

void ReadWorm(Creature* worm, WormSpells const& spells, WormRead& read, WormClock& clock, uint32 now)
{
    read.guid = worm->GetGUID();
    read.pos = worm->GetPosition();
    read.submerged = IsWormSubmerged(worm);
    read.mobile = IsWormMobile(worm);
    if (!read.submerged)
    {
        read.spewing = worm->FindCurrentSpellBySpellId(spells.spew) || worm->HasAura(spells.spew);
        read.sweeping = worm->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_SWEEP, worm));
    }

    bool const fresh = clock.guid != read.guid;
    if (fresh)
    {
        clock = WormClock();
        clock.guid = read.guid;
    }
    if (fresh || (clock.submerged && !read.submerged))
    {
        clock.spewMarkMs = now;
        clock.spewDelayMs = SPEW_FIRST_MS;
    }
    if (read.spewing && !clock.spewing)
    {
        clock.spewMarkMs = now;
        clock.spewDelayMs = SPEW_REPEAT_MS;
        NoteSpew(worm, sSpellMgr->GetSpellIdForDifficulty(spells.spewTick, worm));
    }
    clock.submerged = read.submerged;
    clock.spewing = read.spewing;

    if (fresh || worm->isMoving() || read.pos.GetExactDist2d(clock.motionPos) > SETTLE_MOVE ||
        TurnBetween(clock.motionPos.GetOrientation(), read.pos.GetOrientation()) > Radians(SETTLE_TURN_DEG))
    {
        clock.motionMs = now;
        clock.motionPos = read.pos;
    }
    read.settled = getMSTimeDiff(clock.motionMs, now) >= SETTLE_MS;
    read.spewArmed = read.spewing || getMSTimeDiff(clock.spewMarkMs, now) + SPEW_LEAD_MS >= clock.spewDelayMs;
}

void ReadSpray(Creature* worm, uint32 sprayId, std::optional<WormSpray>& spray)
{
    Spell* cast = worm->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!cast || cast->getState() != SPELL_STATE_PREPARING ||
        cast->m_spellInfo->Id != sSpellMgr->GetSpellIdForDifficulty(sprayId, worm))
        return;

    if (Unit* target = ObjectAccessor::GetUnit(*worm, cast->m_targets.GetUnitTargetGUID()))
        spray = WormSpray{target->GetGUID(), target->GetPosition()};
}

void RefreshPools(Player* bot, JormungarsState& state)
{
    if (!state.poolSearchMs || getMSTimeDiff(*state.poolSearchMs, state.readMs) >= POOL_SEARCH_INTERVAL_MS)
    {
        state.poolSearchMs = state.readMs;
        state.poolGuids = EncounterHelpers::FindCreatureGuidsAround(bot, *bot, POOL_SEARCH_RADIUS,
                                                                    {static_cast<uint32>(ToCNpcs::NPC_SLIME_POOL)});
    }

    state.pools.clear();
    for (ObjectGuid const& guid : state.poolGuids)
    {
        Creature* pool = bot->GetMap()->GetCreature(guid);
        Aura* aura = pool && pool->IsAlive() ? pool->GetAura(SPELL_SLIME_POOL_AURA) : nullptr;
        AuraEffect* grow = aura ? aura->GetEffect(EFFECT_0) : nullptr;
        if (!grow)
            continue;

        int32 left = aura->GetDuration();
        if (TempSummon* summon = pool->ToTempSummon())
            left = std::min(left, static_cast<int32>(summon->GetTimer()));

        uint32 const tick = grow->GetTickNumber();
        state.pools.push_back(
            {pool->GetPosition(), tick, tick + PoolTicksIn(static_cast<uint32>(std::max(left, 0)))});
    }
}

void DropMine(Player* bot, JormungarsState& state, char const* cause)
{
    std::erase_if(state.mine,
                  [&](auto const& entry)
                  {
                      auto const& [guid, mine] = entry;
                      if (state.Member(guid))
                          return false;

                      if (Player* player = mine.hold ? ObjectAccessor::GetPlayer(bot->GetMap(), guid) : nullptr)
                          NoteDerived(player, "nb.wormhold", cause);
                      return true;
                  });
}

void RefreshRoster(Player* bot, JormungarsState& state)
{
    if (!state.rolesMs || getMSTimeDiff(*state.rolesMs, state.readMs) >= ROLE_REFRESH_MS)
    {
        state.roles.clear();
        state.rolesMs = state.readMs;
    }

    uint32 const toxinId = sSpellMgr->GetSpellIdForDifficulty(SPELL_PARALYTIC_TOXIN, bot);
    Player* mobileHolder = HolderOf(bot, HOLD_MOBILE_WORM);
    Player* stationaryHolder = HolderOf(bot, HOLD_STATIONARY_WORM);
    std::vector<Player*> raiders = Fighters(bot);
    std::ranges::sort(raiders, {}, [](Player* raider) { return raider->GetGUID().GetRawValue(); });
    state.roster.clear();
    for (Player* raider : raiders)
    {
        WormMember& member = state.roster.emplace_back();
        member.guid = raider->GetGUID();
        member.pos = raider->GetPosition();
        member.bot = AiOf(raider) != nullptr;
        auto const [role, missing] = state.roles.try_emplace(member.guid);
        if (missing)
            role->second = RoleOf(raider);
        member.role = role->second;

        if (Aura* toxin = raider->GetAura(toxinId))
        {
            member.toxin = true;
            if (AuraEffect* slow = toxin->GetEffect(EFFECT_0))
                member.snare = slow->GetAmount();
        }
        if (Aura* bile = raider->GetAura(SPELL_BURNING_BILE))
        {
            member.bile = true;
            member.bileAgeMs = static_cast<uint32>(std::max(bile->GetMaxDuration() - bile->GetDuration(), 0));
        }

        member.stationaryHolder = raider == stationaryHolder;
        member.holder = member.stationaryHolder || raider == mobileHolder;
        Creature* worm = member.holder
                             ? BeastOf(bot, raider == mobileHolder ? HOLD_MOBILE_WORM : HOLD_STATIONARY_WORM)
                             : nullptr;
        member.stuck = member.toxin && !member.bile && (member.holder || member.snare <= WORM_TOXIN_STUCK_SLOW);
        member.runner = member.bile && member.bot && (!member.holder || (worm && IsWormSubmerged(worm)));
    }
    DropMine(bot, state, "release gone");
}

void Disengage(Player* bot, JormungarsState& state)
{
    state.roster.clear();
    DropMine(bot, state, "release phase");
    static_cast<WormFight&>(state) = WormFight();
    for (auto const& [guid, bits] : state.brake)
        if (bits)
            state.brake.Set(guid, 0);

    if (state.live || state.form.Get() != WORMS_NONE)
        state.form = WORMS_NONE;
}

WormForm FormOf(Player* bot, JormungarsState const& state, Creature* acidmaw, Creature* dreadscale)
{
    if (std::ranges::any_of(state.worms, &WormRead::submerged))
        return WORMS_SUBMERGED;

    if (acidmaw && dreadscale)
        return BeastOf(bot, HOLD_MOBILE_WORM) == dreadscale ? WORMS_DREADSCALE_MOBILE : WORMS_ACIDMAW_MOBILE;

    return dreadscale ? WORMS_LONE_DREADSCALE : WORMS_LONE_ACIDMAW;
}

template <class Due>
void BreakPinnedCasts(Player* bot, Due const& due)
{
    if (LatchedLane(bot))
        return;

    for (Player* raider : Fighters(bot))
    {
        Spell* cast = raider->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (AiOf(raider) && cast && cast->getState() == SPELL_STATE_PREPARING &&
            raider->IsMovementPreventedByCasting() &&
            due(raider, static_cast<uint32>(std::max(cast->GetCastTimeRemaining(), 0))))
            AiOf(raider)->RequestSpellInterrupt();
    }
}
}

void RefreshWorms(Player* bot, JormungarsState& state)
{
    state.live = ToCEncounterIsLive(AiOf(bot), ToCEncounter::NorthrendBeasts);
    Creature* acidmaw = state.live ? EngagedBeast(bot, ACIDMAW) : nullptr;
    Creature* dreadscale = state.live ? EngagedBeast(bot, DREADSCALE) : nullptr;
    state.engaged = acidmaw || dreadscale;
    if (!state.engaged)
    {
        Disengage(bot, state);
        RefreshPools(bot, state);
        if (bot->GetGroup() && !state.pools.empty())
            BreakPinnedCasts(bot, [&state](Player* raider, uint32 castMs)
                             { return !ClearOf(PoolCircles(state.pools, PoolTicksIn(castMs), 0.0f), *raider); });
        return;
    }

    state.spray.reset();
    for (std::size_t slot = 0; slot < SLOT_COUNT; ++slot)
    {
        Creature* worm = slot == SLOT_ACIDMAW ? acidmaw : dreadscale;
        WormRead& read = state.worms[slot] = WormRead();
        if (!worm)
            continue;

        ReadWorm(worm, WORM_SPELLS[slot], read, state.clocks[slot], state.readMs);
        if (read.UpStationary())
            ReadSpray(worm, WORM_SPELLS[slot].spray, state.spray);
    }
    RefreshPools(bot, state);
    RefreshRoster(bot, state);
    PairRunners(state);
    DealBileScatter(bot, state);

    float const halfArc = WormSpewHalfArc(AiOf(bot));
    BreakPinnedCasts(bot,
                     [&](Player* raider, uint32 castMs)
                     {
                         WormMember const& member = *state.Member(raider->GetGUID());
                         return (!member.holder || state.carrierOf.contains(member.guid)) &&
                                UrgentAt(state, member, member.pos, true, halfArc, castMs);
                     });
    state.form = FormOf(bot, state, acidmaw, dreadscale);
}
}
