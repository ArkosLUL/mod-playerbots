/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenDefensives.h"

#include <algorithm>
#include <vector>

#include "BossAuraTriggers.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSeams.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;

constexpr uint32 END_WINDOW_MS = 60000;

constexpr uint32 WHIRL_FLIGHT_MS = 850;
constexpr float WHIRL_TICKS = 3.0f;
constexpr float PRESENCE_PER_STACK = 0.05f;

constexpr uint32 SPELL_DIVINE_SHIELD = 642;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr uint32 SPELL_AVENGING_WRATH_MARKER = 61987;
constexpr uint32 SPELL_BQL_AURA_MASTERY = 31821;
constexpr uint32 SPELL_BQL_DIVINE_GUARDIAN = 70940;
constexpr float SACRIFICE_MIN_PCT = 50.0f;

bool EndWindow(BqlState const& st, uint32 now)
{
    return st.pullMs && getMSTimeDiff(st.pullMs, now) >= BQL_BERSERK_MS - END_WINDOW_MS;
}

// not CanCastSpell: that fails on the GCD, then Divine Protection wins the pick and its Forbearance locks the shield
bool ShieldReady(Player* bot)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_DIVINE_SHIELD);
    if (!info || !bot->HasSpell(SPELL_DIVINE_SHIELD) || bot->GetSpellHistory()->HasCooldown(SPELL_DIVINE_SHIELD) ||
        (info->ExcludeCasterAuraSpell && bot->HasAura(info->ExcludeCasterAuraSpell)))
        return false;

    if (info->PreventionType == SPELL_PREVENTION_TYPE_SILENCE && bot->HasUnitFlag(UNIT_FLAG_SILENCED))
        return false;

    return !bot->HasUnitState(UNIT_STATE_LOST_CONTROL) || info->HasAttribute(SPELL_ATTR5_ALLOW_WHILE_STUNNED);
}

bool OnWhirlSaveDuty(BqlState const& st, Player* bot)
{
    return bot->IsAlive() && IsDutyBot(bot) && !IsTankPlayer(bot) && RoleOf(st, bot) == TankRole::None &&
           !IsMindControlled(bot);
}

bool OnWhirlPersonalDuty(BqlState const& st, Player* bot) { return OnWhirlSaveDuty(st, bot) && !IsBiteDue(bot); }

uint32 NextWhirlNeedMs(BqlState const& st, uint32 now)
{
    if (st.phase == IccBqlPhase::Ground || st.whirlDone)
        return st.nextCenterMs + BQL_WHIRL_FROM_WALK_MS;

    return st.whirlSeen ? now : st.centerSinceMs + BQL_WHIRL_FROM_WALK_MS;
}

uint32 CooldownLeftMs(Player* member, uint32 spellId)
{
    SpellHistory* history = member->GetSpellHistory();
    return history->HasCooldown(spellId) ? std::max<uint32>(history->GetRemainingCooldown(spellId), 1) : 0;
}

bool BubbleReadyBy(Player* bot, uint32 withinMs)
{
    Aura const* forbearance = bot->GetAura(SPELL_FORBEARANCE);
    if (forbearance && (forbearance->GetDuration() < 0 || static_cast<uint32>(forbearance->GetDuration()) > withinMs))
        return false;

    for (uint32 const spellId : {SPELL_DIVINE_SHIELD, SPELL_BQL_SAVE_DIVINE_PROTECTION})
        if (bot->HasSpell(spellId) && CooldownLeftMs(bot, spellId) <= withinMs)
            return true;

    return false;
}

bool WhirlTicked(Creature* queen)
{
    Aura* whirl = queen ? queen->GetAura(SPELL_BQL_BLOODBOLT_WHIRL) : nullptr;
    AuraEffect* effect = whirl ? whirl->GetEffect(EFFECT_0) : nullptr;
    return effect && effect->GetTickNumber() > 0;
}

bool AnotherReady(BqlState const& st, Player* bot, RaidCover cover, uint32 now)
{
    int32 const toNext = st.whirlSeen ? static_cast<int32>(st.nextWhirlMs - now) : 0;
    for (Player* member : MembersOnMap(bot))
    {
        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        uint32 const spellId = member != bot && member->IsAlive() && memberAI ? RaidCoverSpellId(memberAI, cover) : 0;
        if (!spellId || static_cast<int32>(CooldownLeftMs(member, spellId)) > toNext)
            continue;

        if (cover == RaidCover::DivineSacrifice && !RaidHasDivineGuardian(member))
            continue;

        if (cover == RaidCover::AuraMastery &&
            !member->GetAuraOfRankedSpell(SPELL_SHADOW_RESISTANCE_AURA_RANK_1, member->GetGUID()))
            continue;

        return true;
    }

    return false;
}

bool SavedForNextWhirl(BqlState const& st, PlayerbotAI* botAI, RaidCover cover, uint32 now)
{
    if (IsRaidCoverChannel(cover) || AnotherReady(st, botAI->GetBot(), cover, now))
        return false;

    if (!st.whirlSeen)
        return true;

    if (getMSTimeDiff(st.pullMs, st.nextWhirlMs) >= BQL_BERSERK_MS)
        return false;

    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    return static_cast<int32>(st.nextWhirlMs - now) < EncounterHelpers::SpellCooldownMs(botAI->GetBot(), spellId);
}

uint32 PactCoverSpell(Player* member, RaidCover cover)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->getClass() != CLASS_PALADIN || !IsDutyBot(member) || !member->IsAlive() ||
        IsMindControlled(member))
        return 0;

    if (cover == RaidCover::AuraMastery &&
        !member->GetAuraOfRankedSpell(SPELL_SHADOW_RESISTANCE_AURA_RANK_1, member->GetGUID()))
        return 0;

    if (cover == RaidCover::DivineSacrifice && !RaidHasDivineGuardian(member))
        return 0;

    return RaidCoverSpellId(memberAI, cover);
}

bool PactCoverReady(Player* member, RaidCover cover, uint32 spellId)
{
    return member && spellId && !member->GetSpellHistory()->HasCooldown(spellId) && !OnSideDuty(member) &&
           (cover != RaidCover::DivineSacrifice || member->GetHealthPct() >= SACRIFICE_MIN_PCT);
}

uint32 WhirlsCovered(std::vector<uint32> ready, uint32 need, uint32 gap, uint32 berserkAt, uint32 cooldown)
{
    uint32 covered = 0;
    for (; static_cast<int32>(berserkAt - need) > 0; need += gap)
    {
        auto const first = std::min_element(ready.begin(), ready.end(),
                                            [](uint32 a, uint32 b) { return static_cast<int32>(a - b) < 0; });
        if (first == ready.end() || static_cast<int32>(*first - need) > 0)
            continue;

        *first = need + cooldown;
        ++covered;
    }

    return covered;
}

bool KeepsWhirlCover(BqlState const& st, Player* bot, std::vector<Player*> const& members, Player* caster,
                     RaidCover cover, uint32 spellId, uint32 now)
{
    std::vector<uint32> ready;
    size_t casterAt = 0;
    for (Player* member : members)
    {
        uint32 const memberSpell = PactCoverSpell(member, cover);
        if (!memberSpell || (cover == RaidCover::DivineSacrifice && PactCoverSpell(member, RaidCover::AuraMastery)))
            continue;

        if (member == caster)
            casterAt = ready.size() + 1;

        ready.push_back(now + CooldownLeftMs(member, memberSpell));
    }

    if (!casterAt)
        return true;

    uint32 const cooldown = static_cast<uint32>(std::max(EncounterHelpers::SpellCooldownMs(caster, spellId), 0));
    uint32 const gap = (Is25(bot) ? BQL_NEXT_AIR_MS_25 : BQL_NEXT_AIR_MS_10) + BQL_CENTER_WALK_MS;
    uint32 const need = NextWhirlNeedMs(st, now);
    uint32 const berserkAt = st.pullMs + BQL_BERSERK_MS;
    uint32 const before = WhirlsCovered(ready, need, gap, berserkAt, cooldown);
    ready[casterAt - 1] = now + cooldown;
    return WhirlsCovered(ready, need, gap, berserkAt, cooldown) >= before;
}

bool CoverRunning(Player* member)
{
    return member->HasAura(SPELL_BQL_AURA_MASTERY) || member->HasAura(SPELL_BQL_DIVINE_GUARDIAN);
}

void DropPactCover(BqlState& st)
{
    while (!st.pactCover.empty())
        st.pactCover.erase(ObjectGuid(st.pactCover.begin()->first));
}

Player* PactCoverHolder(BqlState const& st, std::vector<Player*> const& members, RaidCover& cover)
{
    for (auto const& [guid, held] : st.pactCover)
        for (Player* member : members)
            if (member->GetGUID() == guid)
            {
                cover = held;
                return member;
            }

    return nullptr;
}
}

void AssignPactCover(BqlState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (st.pactCoverFor != st.pactSinceMs)
    {
        st.pactCoverFor = st.pactSinceMs;
        st.pactCovered = false;
    }

    RaidCover held = RaidCover::None;
    Player* holder = PactCoverHolder(st, members, held);
    uint32 const heldSpell = holder ? PactCoverSpell(holder, held) : 0;
    if ((heldSpell && holder->GetSpellHistory()->HasCooldown(heldSpell)) ||
        std::any_of(members.begin(), members.end(), &CoverRunning))
        st.pactCovered = true;

    if (!st.pactSinceMs || st.pactCovered || st.phase != IccBqlPhase::Ground)
    {
        DropPactCover(st);
        return;
    }

    if (PactCoverReady(holder, held, heldSpell))
        return;

    DropPactCover(st);
    for (RaidCover cover : {RaidCover::AuraMastery, RaidCover::DivineSacrifice})
    {
        Player* pick = nullptr;
        for (Player* member : members)
        {
            uint32 const spellId = PactCoverSpell(member, cover);
            if (!PactCoverReady(member, cover, spellId) || (pick && pick->GetGUID() < member->GetGUID()) ||
                !KeepsWhirlCover(st, bot, members, member, cover, spellId, now))
                continue;

            pick = member;
        }

        if (pick)
        {
            st.pactCover.Set(pick->GetGUID(), cover);
            return;
        }
    }
}

RaidCover GetBqlPactCover(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->pactSinceMs || st->pactCovered)
        return RaidCover::None;

    auto const itr = st->pactCover.find(bot->GetGUID());
    if (itr == st->pactCover.end())
        return RaidCover::None;

    uint32 const spellId = RaidCoverSpellId(botAI, itr->second);
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? itr->second : RaidCover::None;
}

void CallHumanTank(BqlState& st, Player* sender, Creature* queen, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    bool const end = EndWindow(st, now);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        bool const held = queen->GetVictim() == member;
        bool const linked = member->HasAura(SPELL_BQL_BLOOD_MIRROR_LINK);
        bool const low = member->GetHealthPct() < BQL_TANK_DEFENSIVE_PCT;
        if ((!held && !linked) || (!low && !end))
            continue;

        uint32 const spellId = ReadyTankDefensiveSpell(member, held, 0, 0);
        if (spellId)
            CallHumanTankDefensive(sender, member, spellId, 0, low ? "you are low" : "Berserk is a minute away",
                                   "bql.humancall");
    }
}

bool GetBqlWhirlHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Creature* queen = GetBqlQueen(botAI);
    Aura* whirl = queen ? queen->GetAura(SPELL_BQL_BLOODBOLT_WHIRL) : nullptr;
    AuraEffect* effect = whirl ? whirl->GetEffect(EFFECT_0) : nullptr;
    if (!effect)
        return false;

    int32 const ticksLeft = effect->GetTotalTicks() - static_cast<int32>(effect->GetTickNumber());
    SpellInfo const* bolt = sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_WHIRL_BOLT, queen));
    SpellInfo const* shroud =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_SHROUD_OF_SORROW, queen));
    if (ticksLeft <= 0 || !bolt || !shroud)
        return false;

    auto const base = [](SpellInfo const* info)
    {
        SpellEffectInfo const& damage = info->Effects[EFFECT_0];
        return static_cast<float>(std::max(damage.BasePoints + (damage.DieSides + 1) / 2, 0));
    };

    float const left = static_cast<float>(ticksLeft);
    float const presence = 1.0f + PRESENCE_PER_STACK * static_cast<float>(queen->GetAuraCount(SPELL_BQL_PRESENCE));
    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + static_cast<uint32>(std::max(effect->GetPeriodicTimer(), 0)) + WHIRL_FLIGHT_MS;
    hit.durationMs = static_cast<uint32>((ticksLeft - 1) * std::max(effect->GetAmplitude(), 0));
    hit.damage = static_cast<uint32>((base(bolt) * left / WHIRL_TICKS + base(shroud) * left) * presence);
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    return true;
}

RaidCover GetBqlWhirlCover(PlayerbotAI* botAI)
{
    if (!IsBqlLive(botAI))
        return RaidCover::None;

    RaidPredictedHit hit;
    RaidCover const cover = GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, GetBqlWhirlHit(botAI, hit) ? &hit : nullptr);
    BqlState const* st = cover != RaidCover::None ? LiveState(botAI) : nullptr;
    bool const saved = st && SavedForNextWhirl(*st, botAI, cover, getMSTime());
    NoteDerived(botAI->GetBot(), "bql.coversave", saved ? "1" : "0");
    return saved ? RaidCover::None : cover;
}

RaidPersonalPick GetBqlWhirlPersonal(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    Player* bot = botAI->GetBot();
    if (IsBiteDue(bot) || !GetBqlWhirlHit(botAI, hit))
        return {};

    RaidPersonalPick pick = GetRaidPersonalDefensive(botAI, ICC_DEFENSIVE_SCOPE, &hit);
    BqlState const* st = pick ? nullptr : LiveState(botAI);
    if (!st || !OnWhirlPersonalDuty(*st, bot) || bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        return pick;

    int32 const toFirst = static_cast<int32>(hit.startMs - getMSTime());
    if (toFirst > static_cast<int32>(RAID_PERSONAL_LEAD_MS) && !WhirlTicked(GetBqlQueen(botAI)))
        return pick;

    uint32 const needMs = static_cast<uint32>(std::max(toFirst, 0)) + hit.durationMs;
    if (bot->getClass() == CLASS_PALADIN && !IsVampire(bot) && ShieldReady(bot))
        pick.spellId = SPELL_DIVINE_SHIELD;
    else
        pick.spellId = NextMagicDefensive(botAI, bot, nullptr, needMs);

    return pick;
}

bool IsBqlClassCoverHeld(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st ? IsWhirlAhead(*st) : IsBqlLive(botAI);
}

bool IsBqlWrathHeld(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_PALADIN || !OnWhirlSaveDuty(*st, bot) || !IsWhirlAhead(*st))
        return false;

    SpellInfo const* marker = sSpellMgr->GetSpellInfo(SPELL_AVENGING_WRATH_MARKER);
    uint32 const now = getMSTime();
    int32 const toWhirl = std::max(static_cast<int32>(NextWhirlNeedMs(*st, now) - now), 0);
    return marker && toWhirl < marker->GetMaxDuration() && BubbleReadyBy(bot, static_cast<uint32>(toWhirl));
}

bool IsBqlPersonalSaved(PlayerbotAI* botAI, uint32 spellId)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !OnWhirlSaveDuty(*st, bot) || !IsWhirlAhead(*st) || bot->GetHealthPct() < BQL_LAST_RESORT_PCT)
        return false;

    uint32 const now = getMSTime();
    return static_cast<int32>(NextWhirlNeedMs(*st, now) - now) < EncounterHelpers::SpellCooldownMs(bot, spellId);
}

uint32 GetBqlTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || (!tank && RoleOf(*st, bot) != TankRole::Mirror))
        return 0;

    bool const held = queen->GetVictim() == bot;
    bool const linked = bot->HasAura(SPELL_BQL_BLOOD_MIRROR_LINK);
    bool const low = bot->GetHealthPct() < BQL_TANK_DEFENSIVE_PCT;
    bool const end = EndWindow(*st, getMSTime()) && (held || linked);
    if (!low && !end)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    if (!tank)
        return NextPhysicalDefensive(botAI, bot, noteKind, 0);

    return NextTankDefensive(botAI, bot, noteKind, held);
}

bool IsBqlTankDefensiveHeld(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && botAI->GetBot()->GetHealthPct() >= BQL_LAST_RESORT_PCT && !EndWindow(*st, getMSTime());
}
}
