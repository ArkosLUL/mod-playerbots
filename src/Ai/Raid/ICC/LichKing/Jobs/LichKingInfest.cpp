/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingInfest.h"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "LichKingClock.h"
#include "LichKingFrostmourne.h"
#include "LichKingHealers.h"
#include "LichKingVile.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 INFEST_SPELLS[] = {70541, 73779, 73780, 73781};
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 FIRST_INFEST_MS = 5000;
constexpr uint32 QUAKE_INFEST_MS = 14000;
constexpr uint32 INFEST_EVERY_MS = 22500;
constexpr uint32 QUAKE_HARVEST_MS = 14000;
constexpr uint32 HARVEST_EVERY_MS = 75000;
constexpr uint32 HEROIC_HARVEST_EVERY_MS = 100000;
constexpr uint32 HARVEST_LATE_MS = 10000;
constexpr uint32 INFEST_CAST_MS = 2000;
constexpr uint32 VILE_SHIELD_MS = 20000;
constexpr uint32 VILE_SHIELD_TANKS_MS = 12000;
constexpr uint32 SHIELD_LEAD_MS = 8000;
constexpr uint32 INFEST_LATE_MS = 5000;
constexpr uint32 INFEST_LANDS_MS = INFEST_CAST_MS + 500;
constexpr float STOP_PCT = 71.0f;
constexpr int32 STOP_LEAD_MS = 5000;
constexpr uint32 STOP_MAX_MS = 10000;
constexpr uint32 STOP_SPARE_MS = 4000;
constexpr int32 COVER_LEAD_MS = 1000;
constexpr int32 COVER_LATE_MS = 1500;
constexpr uint32 SWORD_HEALS_MS[] = {2750, 17750};
constexpr int32 SWORD_HEAL_FOR_MS = 6000;
constexpr uint32 SWORD_HEAL_STAND_MS = 1000;
constexpr int32 SAME_HIT_MS = 1000;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr uint32 SPELL_ANTI_MAGIC_ZONE_AURA = 50461;
constexpr uint32 SPELL_SHADOW_RESISTANCE_AURA = 19876;
constexpr uint32 SPELL_ANTI_MAGIC_SHELL = 48707;
constexpr uint32 COVER_MIN_INSIDE = 3;
constexpr RaidCover COVERS[] = {RaidCover::AuraMastery, RaidCover::DivineSacrifice, RaidCover::AntiMagicZone,
                                RaidCover::DivineHymn, RaidCover::Tranquility};

int32 MsFrom(uint32 from, uint32 now) { return static_cast<int32>(now - from); }

bool InCoverWindow(LkState const& st, RaidCover cover, uint32 now)
{
    int32 const fromLand = MsFrom(st.coverLandMs, now);
    int32 const lead = IsRaidCoverChannel(cover) ? 0 : COVER_LEAD_MS;
    return fromLand >= -lead && fromLand <= (st.coverHeals ? SWORD_HEAL_FOR_MS : COVER_LATE_MS);
}

bool CoverSpellReady(LkState const& st, Player* member, uint32 spellId)
{
    if (!st.coverHeals || member->getClass() != CLASS_DRUID)
        return KnownReady(member, spellId) != nullptr;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           CanPayFor(member, info);
}

bool CoverCanAct(LkState const& st, Player* member)
{
    if (!st.coverInFm)
        return !UnableToAct(member);

    return member->IsAlive() && !member->GetVehicle() && InFrostmourne(member) &&
           !member->HasUnitState(UNIT_STATE_STUNNED);
}

bool CoverReady(LkState const& st, Player* member, RaidCover cover, std::vector<Player*> const& members)
{
    PlayerbotAI* ai = CoverCanAct(st, member) ? GET_PLAYERBOT_AI(member) : nullptr;
    uint32 const spellId = ai ? RaidCoverSpellId(ai, cover) : 0;
    if (!spellId || !CoverSpellReady(st, member, spellId) || (st.coverHeals && st.raise.count(member->GetGUID())))
        return false;

    switch (cover)
    {
        case RaidCover::AuraMastery:
            return member->GetAuraOfRankedSpell(SPELL_SHADOW_RESISTANCE_AURA, member->GetGUID()) != nullptr;
        case RaidCover::DivineSacrifice:
            return RaidHasDivineGuardian(member) && member->GetHealthPct() >= SACRIFICE_MIN_PCT;
        case RaidCover::AntiMagicZone:
        {
            SpellInfo const* zone = sSpellMgr->GetSpellInfo(SPELL_ANTI_MAGIC_ZONE_AURA);
            float const radius = zone ? zone->Effects[EFFECT_0].CalcRadius() : 0.0f;
            return static_cast<uint32>(std::count_if(members.begin(), members.end(),
                                                     [member, radius](Player* other)
                                                     { return member->GetExactDist(other) <= radius; })) >=
                   COVER_MIN_INSIDE;
        }
        default:
            return true;
    }
}

void DropCovers(LkState& st)
{
    std::vector<ObjectGuid> held;
    for (auto const& entry : st.cover)
        held.push_back(entry.first);

    for (ObjectGuid const& guid : held)
        st.cover.erase(guid);
}

void DealCover(LkState& st, std::vector<Player*> const& members)
{
    for (size_t step = 0; step < std::size(COVERS); ++step)
    {
        size_t const i = (st.coverNext + step) % std::size(COVERS);
        if (COVERS[i] == RaidCover::DivineHymn && st.phase == IccLichKingPhaseId::One)
            continue;

        bool const channel = IsRaidCoverChannel(COVERS[i]);
        if (st.coverInFm && channel != st.coverHeals)
            continue;

        Player* best = nullptr;
        auto const rank = [channel](Player* member)
        {
            return std::make_tuple(channel && !PlayerbotAI::IsHeal(member), channel && IsLkTankPlayer(member),
                                   member->GetGUID());
        };
        for (Player* member : members)
            if (IsLkDutyBot(member) && CoverReady(st, member, COVERS[i], members) &&
                (!best || rank(member) < rank(best)))
                best = member;

        if (best)
        {
            st.cover[best->GetGUID()] = static_cast<uint8>(COVERS[i]);
            st.coverNext = static_cast<uint8>((i + 1) % std::size(COVERS));
            return;
        }
    }
}

bool CanStandForCover(LkState const& st, Player* member, uint32 now)
{
    if (!st.coverHeals)
        return true;

    LateState const* late = LateStateIn(member->GetInstanceId());
    return late && CanStandInSword(*late, member, SWORD_HEAL_STAND_MS, now);
}

void BreakForCover(LkState const& st, std::vector<Player*> const& members, uint32 now)
{
    for (Player* member : members)
    {
        auto const itr = st.cover.find(member->GetGUID());
        PlayerbotAI* ai = itr != st.cover.end() ? GET_PLAYERBOT_AI(member) : nullptr;
        if (!ai)
            continue;

        RaidCover const cover = static_cast<RaidCover>(itr->second);
        uint32 const spellId = RaidCoverSpellId(ai, cover);
        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (spellId && InCoverWindow(st, cover, now) && CoverSpellReady(st, member, spellId) && spell &&
            spell->getState() == SPELL_STATE_PREPARING && spell->m_spellInfo->Id != spellId &&
            CanStandForCover(st, member, now))
            ai->RequestSpellInterrupt();
    }
}

Spell* InfestCast(Creature* boss)
{
    Spell* spell = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell)
        return nullptr;

    for (uint32 const id : INFEST_SPELLS)
        if (spell->m_spellInfo->Id == id)
            return spell;

    return nullptr;
}

uint32 InfestLandsAtMs(LkState const& st, uint32 now)
{
    bool const two = st.phase == IccLichKingPhaseId::Two;
    if ((st.phase != IccLichKingPhaseId::One && !two) || !st.pullMs)
        return 0;

    if (st.infestCasting)
        return st.infestMs + INFEST_CAST_MS;

    uint32 from = st.infestMs;
    uint32 wait = INFEST_EVERY_MS;
    if (two && (!st.infestMs || MsFrom(st.quakeMs, st.infestMs) < 0))
    {
        if (!st.quakeMs || st.quakeSecond)
            return 0;

        from = st.quakeMs;
        wait = QUAKE_INFEST_MS;
    }
    else if (!st.infestMs)
    {
        from = st.pullMs;
        wait = FIRST_INFEST_MS;
    }

    uint32 const since = getMSTimeDiff(from, now);
    uint32 const land = wait + INFEST_CAST_MS;
    if (since + SHIELD_LEAD_MS < land || since > land + INFEST_LATE_MS)
        return 0;

    return now + std::max(land, since + INFEST_CAST_MS) - since;
}

bool InfestNear(LkState const& st, uint32 now)
{
    if (st.infested || st.infestCasting)
        return true;

    int32 const since = MsFrom(st.infestMs ? st.infestMs : st.pullMs, now);
    int32 const due = static_cast<int32>(st.infestMs ? INFEST_EVERY_MS : FIRST_INFEST_MS);
    return (st.infestMs && since <= static_cast<int32>(INFEST_LANDS_MS)) ||
           (since >= due - STOP_LEAD_MS && since <= due + static_cast<int32>(INFEST_LATE_MS));
}

void UpdateInfestStop(LkState& st, Creature* boss, uint32 now)
{
    float const health = boss->GetHealthPct();
    bool const wanted = st.phase == IccLichKingPhaseId::One && boss->IsInCombat() && health <= STOP_PCT &&
                        InfestNear(st, now) &&
                        SeventyInMs(st, health, now) + STOP_SPARE_MS <= NextShamblingInMs(st, now);
    if (wanted && !st.infestStopMs)
        st.infestStopMs = now;

    st.infestStopDone = st.infestStopDone ||
                        (st.infestStopMs && (!wanted || getMSTimeDiff(st.infestStopMs, now) >= STOP_MAX_MS));
    st.infestStop = wanted && !st.infestStopDone ? 1 : 0;
}

bool HarvestCast(Creature* boss)
{
    return std::any_of(std::begin(ICC_LK_HARVEST_SOULS), std::end(ICC_LK_HARVEST_SOULS),
                       [boss](uint32 spellId) { return boss->FindCurrentSpellBySpellId(spellId) != nullptr; });
}

bool Drained(Player* member)
{
    return std::any_of(std::begin(ICC_LK_HARVEST_SOUL), std::end(ICC_LK_HARVEST_SOUL),
                       [member](uint32 spellId) { return member->HasAura(spellId); });
}

void UpdateHarvestVictim(LkState& st, Creature* boss, std::vector<Player*> const& members)
{
    auto const drained = std::find_if(members.begin(), members.end(), &Drained);
    st.drained = drained != members.end() ? (*drained)->GetGUID() : ObjectGuid::Empty;
    if (st.drained)
        st.harvestVictim = st.drained;

    if (!st.harvestVictim || st.drained)
        return;

    Player* victim = ObjectAccessor::GetPlayer(*boss, st.harvestVictim);
    if (victim && victim->IsAlive() &&
        (victim->GetVehicle() || InFrostmourne(victim) || victim->HasAura(SPELL_LK_HARVEST_TELEPORT)))
        return;

    st.harvestVictim.Clear();
}
}

uint32 LkHarvestAtMs(LkState const& st)
{
    if (st.harvestMs)
        return st.harvestMs + (st.heroic ? HEROIC_HARVEST_EVERY_MS : HARVEST_EVERY_MS);

    return st.quakeMs && st.quakeSecond ? st.quakeMs + QUAKE_HARVEST_MS : 0;
}

bool IsLkHarvestDue(LkState const& st, uint32 now, uint32 leadMs)
{
    if (st.phase != IccLichKingPhaseId::Three || st.harvestCasting)
        return false;

    uint32 const due = LkHarvestAtMs(st);
    if (!due)
        return false;

    int32 const fromDue = MsFrom(due, now);
    return fromDue >= -static_cast<int32>(leadMs) && fromDue <= static_cast<int32>(HARVEST_LATE_MS);
}

void UpdateInfest(LkState& st, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    Spell* cast = InfestCast(boss);
    st.infestCasting = cast != nullptr;
    if (cast)
        st.infestMs = now - static_cast<uint32>(std::max(0, cast->GetCastTime() - cast->GetCastTimeRemaining()));

    UpdateHarvestVictim(st, boss, members);
    bool const harvest = HarvestCast(boss) || st.drained;
    if (harvest && !st.harvestCasting)
        st.harvestMs = now;
    st.harvestCasting = harvest;

    bool const vile =
        st.phase == IccLichKingPhaseId::Three && IsVileShieldDue(boss->GetInstanceId(), now, VILE_SHIELD_MS);
    bool const harvestDue = IsLkHarvestDue(st, now, SHIELD_LEAD_MS);
    st.infestLandMs = InfestLandsAtMs(st, now);
    st.infest = static_cast<uint8>(st.infestLandMs ? 1 : harvestDue ? 2 : vile ? 3 : 0);
    st.infested = std::any_of(members.begin(), members.end(),
                              [](Player* member) { return member->IsAlive() && IsLkInfested(member); });
    UpdateInfestStop(st, boss, now);
}

void AssignInfestCover(LkState& st, std::vector<Player*> const& members, uint32 now)
{
    bool const inside = st.heroic && std::any_of(members.begin(), members.end(), [](Player* member)
                                                 { return member->IsAlive() && InFrostmourne(member); });
    if (inside && !st.fmInside)
        st.fmLandMs = now;
    st.fmInside = inside;

    uint32 hitFor = 0;
    uint32 landMs = 0;
    bool inFm = false;
    bool heals = false;
    bool const infestPhase = st.phase == IccLichKingPhaseId::One || st.phase == IccLichKingPhaseId::Two;
    if (infestPhase && st.infestMs && MsFrom(st.infestMs, now) <= static_cast<int32>(INFEST_CAST_MS) + COVER_LATE_MS)
    {
        hitFor = st.infestMs;
        landMs = st.infestMs + INFEST_CAST_MS;
    }
    else if (st.returnMs && MsFrom(st.returnMs, now) <= COVER_LATE_MS)
    {
        hitFor = st.returnMs;
        landMs = st.returnMs;
    }
    else if (inside && MsFrom(st.fmLandMs, now) <= COVER_LATE_MS)
    {
        hitFor = st.fmLandMs;
        landMs = st.fmLandMs;
        inFm = true;
    }
    else if (inside)
        for (uint32 const after : SWORD_HEALS_MS)
            if (int32 const since = MsFrom(st.fmLandMs + after, now); since >= 0 && since <= SWORD_HEAL_FOR_MS)
            {
                hitFor = st.fmLandMs + after;
                landMs = hitFor;
                inFm = true;
                heals = true;
            }

    st.coverInFm = inFm;
    st.coverHeals = heals;
    if (!hitFor)
    {
        st.coverFor = 0;
        DropCovers(st);
        return;
    }

    bool const lost = heals && std::none_of(members.begin(), members.end(), [&st](Player* member)
                                            { return st.cover.count(member->GetGUID()) != 0; });
    if (!st.coverFor || lost || std::abs(MsFrom(st.coverFor, hitFor)) >= SAME_HIT_MS)
    {
        st.coverFor = hitFor;
        st.coverLandMs = landMs;
        DropCovers(st);
        DealCover(st, members);
    }

    BreakForCover(st, members, now);
}

RaidCover GetLkInfestCover(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot) || !CoverCanAct(*st, bot))
        return RaidCover::None;

    auto const itr = st->cover.find(bot->GetGUID());
    if (itr == st->cover.end())
        return RaidCover::None;

    RaidCover const cover = static_cast<RaidCover>(itr->second);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    Spell const* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    uint32 const now = getMSTime();
    if (!InCoverWindow(*st, cover, now) || !spellId || !CoverSpellReady(*st, bot, spellId) ||
        (channel && channel->m_spellInfo->Id == spellId))
        return RaidCover::None;

    if (!st->coverHeals)
        return cover;

    return !bot->GetSpellHistory()->HasGlobalCooldown(sSpellMgr->GetSpellInfo(spellId)) &&
                   CanStandForCover(*st, bot, now)
               ? cover
               : RaidCover::None;
}

bool IsLkInfested(Unit* unit)
{
    return std::any_of(std::begin(INFEST_SPELLS), std::end(INFEST_SPELLS),
                       [unit](uint32 spellId) { return unit->HasAura(spellId); });
}

uint32 GetLkInfestWard(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot) || UnableToAct(bot) || bot->GetVehicle() || InFrostmourne(bot))
        return 0;

    bool const one = st->phase == IccLichKingPhaseId::One;
    if (!one && st->phase != IccLichKingPhaseId::Two)
        return 0;

    uint32 spellId = 0;
    bool window = false;
    if (bot->getClass() == CLASS_DEATH_KNIGHT)
    {
        spellId = SPELL_ANTI_MAGIC_SHELL;
        window = st->infestCasting && (one || !IsLkTankPlayer(bot));
    }
    else if (bot->getClass() == CLASS_WARLOCK)
    {
        spellId = SpellIdOf(botAI, "shadow ward");
        window = one ? st->infest.Get() != 0 : st->infestCasting;
    }

    if (!window || !spellId || bot->HasAura(spellId) || !KnownReady(bot, spellId) ||
        !botAI->CanCastSpell(spellId, bot))
        return 0;

    return spellId;
}

bool IsLkCoverHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && (st->phase == IccLichKingPhaseId::One || st->phase == IccLichKingPhaseId::Two);
}

bool IsLkHymnHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    if (!st)
        return false;

    bool const one = st->phase == IccLichKingPhaseId::One;
    return (one && st->infest.Get()) || ((one || st->phase == IccLichKingPhaseId::Winter1) && st->infested);
}

Unit* GetLkInfestShieldTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->infest.Get() || bot->getClass() != CLASS_PRIEST || !IsLkDutyBot(bot) || UnableToAct(bot) ||
        st->drainHealers.count(bot->GetGUID()))
        return nullptr;

    auto const role = st->healer.find(bot->GetGUID());
    if (st->infest.Get() == 3 && role != st->healer.end() &&
        static_cast<LkHealerRole>(role->second) == LkHealerRole::Tanks &&
        !IsVileShieldDue(bot->GetInstanceId(), getMSTime(), VILE_SHIELD_TANKS_MS))
        return nullptr;

    uint32 const shield = SpellIdOf(botAI, "power word: shield");
    SpellInfo const* info = KnownReady(bot, shield);
    if (!info)
        return nullptr;

    float const range = info->GetMaxRange(true, bot);
    Player* lowest = nullptr;
    for (Player* member : LkMembersOnMap(bot))
    {
        if (lowest && (member->GetHealth() > lowest->GetHealth() ||
                       (member->GetHealth() == lowest->GetHealth() && lowest->GetGUID() < member->GetGUID())))
            continue;

        if (IsTakenAway(member) || member->HasAura(SPELL_WEAKENED_SOUL) ||
            (st->infest.Get() == 2 && !st->heroic && IsLkTankPlayer(member)) ||
            (member != bot && (bot->GetExactDist(member) > range || !bot->IsWithinLOSInMap(member))))
            continue;

        lowest = member;
    }

    if (!lowest || !botAI->CanCastSpell(shield, lowest))
        return nullptr;

    spellId = shield;
    return lowest;
}
}
