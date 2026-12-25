/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarDefensives.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "BossAuraTriggers.h"
#include "Creature.h"
#include "ICCSeams.h"
#include "Marrowgar.h"
#include "MarrowgarState.h"
#include "MoveSpline.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidResistAura.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccMarrowgar
{
namespace
{
constexpr int32 COVER_LEAD_MS = static_cast<int32>(RAID_COVER_WINDOW_LEAD_MS);
constexpr int32 COVER_CAST_MS = static_cast<int32>(LM_STORM_WINDOW_MS - LM_STORM_TICK_MS);
constexpr float SACRIFICE_MIN_PCT = 50.0f;

struct StormCover
{
    RaidCover cover;
    uint8 playerClass;
    bool channel;
    bool eightMinute;
};

constexpr StormCover LANDING_COVER = {RaidCover::DivineSacrifice, CLASS_PALADIN, false, false};

constexpr StormCover STORM_COVERS[] = {
    LANDING_COVER,
    {RaidCover::DivineHymn, CLASS_PRIEST, true, true},
    {RaidCover::Tranquility, CLASS_DRUID, true, true},
    {RaidCover::AuraMastery, CLASS_PALADIN, false, false},
};

uint8 CoverBit(RaidCover cover) { return static_cast<uint8>(1u << static_cast<uint8>(cover)); }

uint8 EightMinuteBits()
{
    uint8 bits = 0;
    for (StormCover const& kind : STORM_COVERS)
        if (kind.eightMinute)
            bits |= CoverBit(kind.cover);

    return bits;
}

bool HoldsAnchor(Player* player)
{
    LmState const* state = LmStateOf(player);
    return state && AnchorOf(*state, player->GetGUID()) != 0;
}

float StormReach(Player* bot, Creature* boss)
{
    float const ax = boss->GetPositionX();
    float const ay = boss->GetPositionY();
    float dx = 0.0f;
    float dy = 0.0f;
    if (!boss->movespline->Finalized())
    {
        G3D::Vector3 const end = boss->movespline->FinalDestination();
        dx = end.x - ax;
        dy = end.y - ay;
    }

    float const px = bot->GetPositionX() - ax;
    float const py = bot->GetPositionY() - ay;
    float const lengthSq = dx * dx + dy * dy;
    float const t = lengthSq > 0.0f ? std::clamp((px * dx + py * dy) / lengthSq, 0.0f, 1.0f) : 0.0f;
    return std::hypot(px - t * dx, py - t * dy);
}

bool IsTankDuty(LmState const& state, ObjectGuid guid)
{
    uint8 const duty = DutyOf(state, guid);
    return duty == static_cast<uint8>(IccLmDuty::MainTank) || duty == static_cast<uint8>(IccLmDuty::OffTank);
}

LmState const* TankDutyState(Player* bot, PlayerbotAI* botAI)
{
    if (!bot || !bot->IsAlive())
        return nullptr;

    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    return state && IsTankDuty(*state, bot->GetGUID()) ? state : nullptr;
}

bool CoverReady(LmState const& state, Player* member, StormCover const& kind)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || !member->IsAlive() || member->getClass() != kind.playerClass ||
        (kind.channel && AnchorOf(state, member->GetGUID())))
        return false;

    uint32 const spellId = RaidCoverSpellId(memberAI, kind.cover);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || member->GetSpellHistory()->HasCooldown(spellId) ||
        info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
        return false;

    if (info->PowerType < MAX_POWERS && info->PowerType != POWER_RUNE &&
        static_cast<int32>(member->GetPower(Powers(info->PowerType))) <
            info->CalcPowerCost(member, info->GetSchoolMask()))
        return false;

    switch (kind.cover)
    {
        case RaidCover::DivineSacrifice:
            return RaidHasDivineGuardian(member) && member->GetHealthPct() >= SACRIFICE_MIN_PCT;
        case RaidCover::AuraMastery:
            return member->GetAuraOfRankedSpell(SPELL_FROST_RESISTANCE_AURA_RANK_1, member->GetGUID()) != nullptr;
        default:
            return true;
    }
}

void ReleaseCover(LmState& state)
{
    if (!state.coverHolder.IsEmpty())
        state.cover.erase(state.coverHolder);

    state.coverHolder = ObjectGuid::Empty;
}

void GiveCover(LmState& state, Player* holder, RaidCover cover, uint32 start)
{
    state.coverSpent |= CoverBit(cover);
    state.coverHolder = holder->GetGUID();
    state.coverStartMs = start;
    state.cover.Set(holder->GetGUID(), static_cast<uint8>(cover));
}

std::vector<Player*> LivingBots(Player* bot)
{
    std::vector<Player*> members;
    ForEachMember(bot,
                  [&members](Player* member)
                  {
                      if (member->IsAlive() && GET_PLAYERBOT_AI(member))
                          members.push_back(member);
                  });
    return members;
}

void DealLanding(LmState& state, Player* bot)
{
    Player* best = nullptr;
    for (Player* member : LivingBots(bot))
        if (CoverReady(state, member, LANDING_COVER) && (!best || member->GetGUID() < best->GetGUID()))
            best = member;

    if (!best)
        return;

    GiveCover(state, best, LANDING_COVER.cover, state.stormLandMs);
    state.coverNext = 1;
}

void DealWindow(LmState& state, Player* bot, uint32 start, uint32 windowsLeft)
{
    ReleaseCover(state);

    std::vector<Player*> const members = LivingBots(bot);
    bool eightMinuteTaken = (state.coverSpent & EightMinuteBits()) != 0;
    std::vector<std::pair<RaidCover, Player*>> ready;
    for (StormCover const& kind : STORM_COVERS)
    {
        if ((state.coverSpent & CoverBit(kind.cover)) || (kind.eightMinute && eightMinuteTaken))
            continue;

        Player* best = nullptr;
        auto const rank = [&kind](Player* player)
        { return std::make_pair(kind.channel && !PlayerbotAI::IsHeal(player), player->GetGUID()); };
        for (Player* member : members)
            if (CoverReady(state, member, kind) && (!best || rank(member) < rank(best)))
                best = member;

        if (!best)
            continue;

        ready.emplace_back(kind.cover, best);
        eightMinuteTaken = eightMinuteTaken || kind.eightMinute;
    }

    if (ready.empty() || ready.size() < windowsLeft)
        return;

    auto const [cover, holder] = ready.front();
    GiveCover(state, holder, cover, start);
}
}

bool IsLmTankStanceDue(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->getClass() == CLASS_WARRIOR && bot->GetShapeshiftForm() != FORM_DEFENSIVESTANCE &&
           TankDutyState(bot, botAI) && botAI->CanCastSpell("defensive stance", bot);
}

uint32 GetLmTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    LmState const* state = TankDutyState(bot, botAI);
    if (!state)
        return 0;

    uint32 const now = getMSTime();
    auto const spent = state->defensiveWindow.find(bot->GetGUID());
    bool const windowOpen =
        InSliceWindow(*state, now) && (spent == state->defensiveWindow.end() || spent->second != state->sliceWindow);
    bool const emergency = SlicingNow(*state, now) && bot->GetHealthPct() < LM_TANK_DEFENSIVE_PCT;
    if (!windowOpen && !emergency)
    {
        if (noteKind && RaidObs::Active())
            RaidObs::NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsLmTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsLmLive(botAI) && botAI->GetBot()->GetHealthPct() >= LM_TANK_LAST_RESORT_PCT;
}

bool GetLmStormHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    Aura const* storm = state && state->stormArmed ? boss->GetAura(SPELL_LM_BONE_STORM) : nullptr;
    SpellInfo const* tick =
        storm ? sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_LM_BONE_STORM_HIT, boss)) : nullptr;
    if (!tick || storm->GetDuration() < 0)
        return false;

    uint32 const now = getMSTime();
    uint32 const firstTick = state->stormStartMs + LM_STORM_TICK_MS;
    int32 const past = static_cast<int32>(now - firstTick) - static_cast<int32>(RAID_COVER_WINDOW_LATE_MS);
    uint32 const index = past <= 0 ? 0 : (static_cast<uint32>(past) + LM_STORM_WINDOW_MS - 1) / LM_STORM_WINDOW_MS;
    uint32 const start = firstTick + index * LM_STORM_WINDOW_MS;
    if (UntilMs(start, now) > static_cast<int32>(2 * RAID_COVER_WINDOW_LEAD_MS))
        return false;

    uint32 const end = now + static_cast<uint32>(storm->GetDuration());
    uint32 ticks = 0;
    while (ticks < LM_STORM_WINDOW_TICKS && UntilMs(end, start + ticks * LM_STORM_TICK_MS) > 0)
        ++ticks;

    if (!ticks)
        return false;

    SpellEffectInfo const& effect = tick->Effects[EFFECT_0];
    int32 const perTick = std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0);
    float const divisor = std::max(std::sqrt(std::max(StormReach(botAI->GetBot(), boss) - 9.0f, 0.0f)), 1.0f);

    hit = RaidPredictedHit();
    hit.startMs = start;
    hit.durationMs = (ticks - 1) * LM_STORM_TICK_MS;
    hit.damage = static_cast<uint32>(static_cast<float>(perTick * static_cast<int32>(ticks)) / divisor);
    hit.school = SPELL_SCHOOL_MASK_NORMAL;
    hit.noChannel = &HoldsAnchor;
    return true;
}

RaidPersonalPick GetLmStormPersonal(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LmState const* state = GetLmBoss(botAI) ? LiveState(botAI) : nullptr;
    if (!state || !bot->IsAlive() || IsTankDuty(*state, bot->GetGUID()))
        return {};

    RaidPredictedHit hit;
    return GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, GetLmStormHit(botAI, hit) ? &hit : nullptr);
}

void DealLmStormCover(LmState& state, Player* bot, IccLmPhase phase, uint32 now)
{
    if (phase == IccLmPhase::Normal)
    {
        ReleaseCover(state);
        state.coverArmed = false;
        return;
    }

    if (!state.coverArmed)
    {
        state.coverArmed = true;
        state.coverNext = 0;
        state.coverSpent = 0;
    }

    if (!state.stormArmed)
    {
        if (!state.coverSpent && UntilMs(state.stormLandMs, now) <= COVER_LEAD_MS)
            DealLanding(state, bot);
        return;
    }

    uint32 const total = IsRaid25Man(bot) ? LM_STORM_MS_25 : LM_STORM_MS_10;
    uint32 const windows = (total - LM_STORM_TICK_MS + LM_STORM_WINDOW_MS - 1) / LM_STORM_WINDOW_MS;
    while (state.coverNext < windows)
    {
        uint32 const start = state.stormStartMs + LM_STORM_TICK_MS + state.coverNext * LM_STORM_WINDOW_MS;
        int32 const until = UntilMs(start, now);
        if (until > COVER_LEAD_MS)
            break;

        if (-until < COVER_CAST_MS)
            DealWindow(state, bot, start, windows - state.coverNext);

        ++state.coverNext;
    }
}

RaidCover GetLmStormCover(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LmState const* state = GetLmBoss(botAI) ? LiveState(botAI) : nullptr;
    if (!state || state->coverHolder != bot->GetGUID())
        return RaidCover::None;

    auto const held = state->cover.find(bot->GetGUID());
    int32 const until = UntilMs(state->coverStartMs, getMSTime());
    if (held == state->cover.Raw().end() || until > COVER_LEAD_MS || -until >= COVER_CAST_MS)
        return RaidCover::None;

    auto const cover = static_cast<RaidCover>(held->second);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? cover : RaidCover::None;
}

bool IsLmStormCoverHeld(PlayerbotAI* botAI)
{
    Creature* boss = GetLmBoss(botAI);
    return boss && ReadPhase(boss) != IccLmPhase::Normal;
}

bool IsLmStormWrathDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PALADIN || !PlayerbotAI::IsHeal(bot) || !bot->IsAlive())
        return false;

    Creature* boss = GetLmBoss(botAI);
    return boss && ReadPhase(boss) == IccLmPhase::Storm && botAI->CanCastSpell("avenging wrath", bot);
}

LmDeterrence GetLmDeterrence(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_HUNTER || !bot->IsAlive() || bot->HasAura(SPELL_LM_IMPALED))
        return LmDeterrence::None;

    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state || !AnchorOf(*state, bot->GetGUID()) || ReadPhase(boss) == IccLmPhase::Normal)
        return LmDeterrence::None;

    if (bot->HasAura(SPELL_LM_DETERRENCE))
        return !bot->isMoving() && !bot->HasInArc(static_cast<float>(M_PI), boss) ? LmDeterrence::Face
                                                                                   : LmDeterrence::None;

    bool coming = bot->GetExactDist2d(boss) <= LM_STORM_FULL_TICK;
    if (!coming && !boss->movespline->Finalized())
    {
        G3D::Vector3 const end = boss->movespline->FinalDestination();
        coming = bot->GetExactDist2d(end.x, end.y) <= LM_STORM_FULL_TICK;
    }

    return coming && botAI->CanCastSpell("deterrence", bot) ? LmDeterrence::Cast : LmDeterrence::None;
}

RaidBurstWindow GetLmBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    LmState const* state = LiveState(botAI);
    if (!state || !state->engaged)
        return window;

    uint32 const since = getMSTimeDiff(state->engageMs, getMSTime());
    if (since >= LM_LUST_LATEST_MS)
        return window;

    Player* mainTank = GetMainTank(botAI->GetBot());
    window.allowLust = since >= LM_LUST_EARLIEST_MS && mainTank &&
                       mainTank->GetExactDist2d(&ICC_LM_TANK_SPOT) <= LM_LUST_TANK_PARKED;
    return window;
}

uint8 GetLmResistSchools(PlayerbotAI* botAI, uint8 /*previous*/)
{
    bool spare = false;
    ForEachMember(botAI->GetBot(),
                  [&spare](Player* member)
                  {
                      spare = spare || (member->IsAlive() && member->getClass() == CLASS_PALADIN &&
                                        GET_PLAYERBOT_AI(member) && !PlayerbotAI::IsTank(member));
                  });
    return spare ? RAID_RESIST_FROST : 0;
}
}
