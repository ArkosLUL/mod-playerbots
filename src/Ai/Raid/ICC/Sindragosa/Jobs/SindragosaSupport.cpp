/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaSupport.h"

#include <algorithm>
#include <cstdlib>
#include <string>
#include <tuple>
#include <unordered_set>
#include <utility>
#include <vector>

#include "BossAuraTriggers.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidTankDefensive.h"
#include "SindragosaHeals.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 COVER_FROM_MS = 18000;
constexpr uint32 COVER_BUFFET_STACKS = 5;
constexpr uint32 COVER_BARE_BUFFET_STACKS = 3;
constexpr float COVER_RANGE = 40.0f;
constexpr float COVER_LOW_PCT = 35.0f;
constexpr uint32 SPELL_SG_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_SG_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_SG_HAND_OF_SACRIFICE = 6940;
constexpr uint32 FREEDOM_AIR_MS = 6000;
constexpr uint32 FREEDOM_HOLDER_STACKS = 3;
constexpr float FREEDOM_RANGE = 30.0f;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 RAID_COVER_LEAD_MS = 3000;
constexpr int32 RAID_COVER_SAME_MS = 2000;
constexpr uint8 LAST_TOMBS_COVERED = 1;
constexpr uint8 LAST_TOMBS_HYMNED = 2;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr float SACRIFICE_CARRIER_MIN_PCT = 80.0f;
constexpr float SACRIFICE_DROP_PCT = 50.0f;
constexpr float SACRIFICE_DROP_LEAD_PCT = 20.0f;
constexpr float SACRIFICE_DROP_HOLDER_PCT = 50.0f;
constexpr float SPARE_MASTERY_PCT = 55.0f;
constexpr uint32 SPARE_MASTERY_MS = 3000;

enum class CoverTurn : uint8
{
    Healer,
    Retribution,
    Holy,
    RetributionCarrier
};

int32 MsUntil(uint32 at, uint32 now) { return static_cast<int32>(at - now); }

char const* MissingPreHeal(PlayerbotAI* botAI, Player* member, std::vector<char const*> const& names)
{
    for (char const* name : names)
    {
        bool const shield = std::string(name) == "power word: shield";
        if (shield && (member->HasAura(SPELL_WEAKENED_SOUL) || botAI->HasAura(name, member)))
            continue;

        if (!shield && botAI->HasAura(name, member, false, true))
            continue;

        if (botAI->CanCastSpell(name, member))
            return name;
    }

    return nullptr;
}

bool NextRaidHit(SgState const& st, std::vector<Player*> const& members, Creature* boss, uint32 now, uint32& landMs,
                 bool& tomb)
{
    tomb = false;
    if (!boss->IsInCombat() || st.phase == IccSindragosaPhaseId::Ground)
        return false;

    for (Player* member : members)
        if (Aura const* beacon = member->GetAura(SPELL_SG_FROST_BEACON))
        {
            uint32 const land = now + static_cast<uint32>(std::max(beacon->GetDuration(), 0));
            if (!tomb || MsUntil(land, landMs) < 0)
                landMs = land;

            tomb = true;
        }

    bool found = tomb;
    if (!found && st.phase == IccSindragosaPhaseId::Last)
        if (Spell* cold = ColdCast(boss))
        {
            landMs = now + static_cast<uint32>(std::max(cold->GetCastTimeRemaining(), 0));
            found = true;
        }

    return found && MsUntil(landMs, now) <= static_cast<int32>(RAID_COVER_LEAD_MS);
}

bool RaidCoverReady(Player* member, RaidCover cover)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(member);
    uint8 const playerClass = cover == RaidCover::DivineHymn ? CLASS_PRIEST : CLASS_PALADIN;
    if (!ai || !IsDutyBot(member) || member->getClass() != playerClass || IsTombed(member) ||
        CarriesUnchained(member))
        return false;

    uint32 const spellId = RaidCoverSpellId(ai, cover);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || member->GetSpellHistory()->HasCooldown(spellId) ||
        info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
        return false;

    if (info->PowerType == POWER_MANA &&
        static_cast<int32>(member->GetPower(POWER_MANA)) < info->CalcPowerCost(member, info->GetSchoolMask()))
        return false;

    switch (cover)
    {
        case RaidCover::AuraMastery:
            return member->GetAuraOfRankedSpell(SPELL_FROST_RESISTANCE_AURA_RANK_1, member->GetGUID()) != nullptr;
        case RaidCover::DivineSacrifice:
            return RaidHasDivineGuardian(member) && member->GetHealthPct() >= SACRIFICE_MIN_PCT;
        case RaidCover::DivineHymn:
            return !IsBeaconed(member);
        default:
            return false;
    }
}

Player* PickRaidCover(std::vector<Player*> const& members, RaidCover cover)
{
    auto const rank = [cover](Player* member)
    { return std::make_pair(cover == RaidCover::DivineHymn && !IsHealer(member), member->GetGUID()); };

    Player* best = nullptr;
    for (Player* member : members)
        if (RaidCoverReady(member, cover) && (!best || rank(member) < rank(best)))
            best = member;

    return best;
}

bool RaidCoverDealt(SgState const& st, bool hymn)
{
    for (auto const& entry : st.raidCover)
        if ((static_cast<RaidCover>(entry.second) == RaidCover::DivineHymn) == hymn)
            return true;

    return false;
}

float RaidHealthPct(std::vector<Player*> const& members)
{
    float sum = 0.0f;
    uint32 count = 0;
    for (Player* member : members)
        if (member->IsAlive() && !IsTombed(member))
        {
            sum += member->GetHealthPct();
            ++count;
        }

    return count ? sum / static_cast<float>(count) : 100.0f;
}

bool IsRetributionCover(Player* member)
{
    return member->getClass() == CLASS_PALADIN && !IsHealer(member) && !IsTankPlayer(member);
}

bool Covered(Player* holder)
{
    return holder->HasAura(SPELL_SG_PAIN_SUPPRESSION) || holder->HasAura(SPELL_SG_GUARDIAN_SPIRIT) ||
           holder->HasAura(SPELL_SG_HAND_OF_SACRIFICE);
}

uint32 CoverStacks(Player* holder)
{
    bool const soft = holder->getClass() == CLASS_WARRIOR || holder->getClass() == CLASS_DRUID;
    bool const bare = !ReadyTankDefensiveSpell(holder, false, 0, 0) && !RunningTankDefensive(holder, false, 0);
    return soft && bare ? COVER_BARE_BUFFET_STACKS : COVER_BUFFET_STACKS;
}

bool GripLoad(SgState const* st, Player* bot)
{
    if (!st || !st->gripStop || st->phase != IccSindragosaPhaseId::Ground)
        return false;

    auto const duty = st->healer.find(bot->GetGUID());
    SgBotState const* bs = BotOf(*st, bot);
    return duty != st->healer.end() && static_cast<HealDuty>(duty->second) == HealDuty::Tanks &&
           !(bs && bs->unchainedHeld);
}

bool ReadyAfterGlobal(Player* bot, uint32 spellId, SpellInfo const* info)
{
    SpellHistory const* history = bot->GetSpellHistory();
    return bot->HasSpell(spellId) && history->HasGlobalCooldown(info) && !history->HasCooldown(spellId) &&
           !bot->HasUnitState(UNIT_STATE_LOST_CONTROL) && !bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
}

float SacrificeMinPct(Player* paladin)
{
    return CarriesUnchained(paladin) ? SACRIFICE_CARRIER_MIN_PCT : SACRIFICE_MIN_PCT;
}

char const* CoverSpell(Player* healer, Unit* holder, bool afterGlobal = false)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(healer);
    if (!ai)
        return nullptr;

    std::vector<char const*> names;
    if (healer->getClass() == CLASS_PRIEST)
        names = {"pain suppression", "guardian spirit"};
    else if (healer->getClass() == CLASS_PALADIN && healer->GetHealthPct() >= SacrificeMinPct(healer))
        names = {"hand of sacrifice"};

    for (char const* name : names)
    {
        uint32 const spellId = ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && healer->IsWithinCombatRange(holder, healer->GetSpellMaxRangeForTarget(holder, info)) &&
            (ai->CanCastSpell(spellId, holder) || (afterGlobal && ReadyAfterGlobal(healer, spellId, info))))
            return name;
    }

    return nullptr;
}

CoverTurn TurnOf(SgState const& st, Player* member)
{
    bool const carries = CarriesUnchained(member);
    if (IsRetributionCover(member))
        return carries ? CoverTurn::RetributionCarrier : CoverTurn::Retribution;

    return member->getClass() == CLASS_PALADIN && (carries || !st.coverLow) ? CoverTurn::Holy : CoverTurn::Healer;
}

Player* PickCover(SgState const& st, std::vector<Player*> const& members, Player* holder, bool afterGlobal)
{
    Player* best = nullptr;
    std::tuple<CoverTurn, bool, bool, bool, float> bestKey;
    for (Player* member : members)
    {
        auto const bs = st.bots.find(member->GetGUID());
        bool const held = bs != st.bots.end() && bs->second.unchainedHeld;
        if (!IsDutyBot(member) || (!IsHealer(member) && !IsRetributionCover(member)) || IsTombed(member) ||
            (held && !st.coverLow))
            continue;

        CoverTurn const turn = TurnOf(st, member);
        float const distance = member->GetExactDist(holder);
        std::tuple<CoverTurn, bool, bool, bool, float> const key(
            turn, held, st.coverLow && member->IsNonMeleeSpellCast(false),
            st.coverLow && member->getClass() == CLASS_PALADIN, distance);
        if (distance > COVER_RANGE || (best && key >= bestKey) || !member->IsWithinLOSInMap(holder) ||
            !CoverSpell(member, holder, afterGlobal || turn == CoverTurn::Retribution))
            continue;

        best = member;
        bestKey = key;
    }

    return best;
}
}

void AssignFreedom(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    st.freedom.clear();
    if (!boss->IsInCombat())
        return;

    uint32 const breathId = sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_FROST_BREATH, boss);
    std::vector<Player*> wanted;
    if (st.phase == IccSindragosaPhaseId::Air)
    {
        if (getMSTimeDiff(st.airStartMs, now) <= FREEDOM_AIR_MS)
            for (Player* member : members)
                if (IsTankPlayer(member) && member->HasAura(breathId) && !IsTombed(member))
                    wanted.push_back(member);
    }
    else if (Player* holder = PlayerOf(bot, st.holder))
    {
        if (holder->GetAuraCount(breathId) >= FREEDOM_HOLDER_STACKS)
            wanted.push_back(holder);
    }

    std::unordered_set<ObjectGuid> busy;
    for (Player* target : wanted)
    {
        if (target->HasAura(SPELL_SG_HAND_OF_FREEDOM))
            continue;

        Player* best = nullptr;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || member->getClass() != CLASS_PALADIN || busy.count(member->GetGUID()) ||
                IsTombed(member) || !member->HasSpell(SPELL_SG_HAND_OF_FREEDOM) ||
                member->GetSpellHistory()->HasCooldown(SPELL_SG_HAND_OF_FREEDOM))
                continue;

            float const distance = member->GetExactDist(target);
            if (distance <= FREEDOM_RANGE && (!best || distance < bestDistance))
            {
                best = member;
                bestDistance = distance;
            }
        }

        if (best)
        {
            busy.insert(best->GetGUID());
            st.freedom[best->GetGUID()] = target->GetGUID();
        }
    }
}

void AssignCover(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    st.coverBy.Clear();
    st.coverLow = false;
    Player* holder = PlayerOf(bot, st.holder);
    if (!holder || !holder->IsAlive() || !boss->IsInCombat() || Covered(holder))
        return;

    bool const swapDue = st.swapper && !st.swapMissed;
    bool const window =
        BreathCast(boss) || (st.lastBreathMs && getMSTimeDiff(st.lastBreathMs, now) >= COVER_FROM_MS);
    bool const last = st.phase == IccSindragosaPhaseId::Last && !swapDue && window &&
                      BuffetStacks(holder, boss) >= CoverStacks(holder);
    st.coverLow = st.phase == IccSindragosaPhaseId::Last && holder->GetHealthPct() < COVER_LOW_PCT;
    if (!last && !st.coverLow && !ColdCoverDue(st, holder, boss, now) && !FirstLanding(st, now))
        return;

    Player* best = PickCover(st, members, holder, false);
    if (!best)
        best = PickCover(st, members, holder, true);

    if (best)
        st.coverBy = best->GetGUID();
}

void DropCostlyHand(SgState const& st, Player* bot)
{
    Player* holder = PlayerOf(bot, st.holder);
    if (!holder || !IsDutyBot(holder) || holder->GetHealthPct() < SACRIFICE_DROP_HOLDER_PCT)
        return;

    Aura const* hand = holder->GetAura(SPELL_SG_HAND_OF_SACRIFICE);
    Player* paladin = hand ? PlayerOf(bot, hand->GetCasterGUID()) : nullptr;
    if (paladin && IsDutyBot(paladin) && paladin->IsAlive() && paladin->GetHealthPct() < SACRIFICE_DROP_PCT &&
        holder->GetHealthPct() >= paladin->GetHealthPct() + SACRIFICE_DROP_LEAD_PCT)
        holder->RemoveAurasDueToSpell(SPELL_SG_HAND_OF_SACRIFICE, paladin->GetGUID());
}

void AssignRaidCover(SgState& st, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    uint32 landMs = 0;
    bool tomb = false;
    bool const due = NextRaidHit(st, members, boss, now, landMs, tomb);
    if (st.raidCoverOpen && (!due || std::abs(MsUntil(landMs, st.raidCoverLandMs)) > RAID_COVER_SAME_MS))
    {
        std::vector<ObjectGuid> holders;
        for (auto const& entry : st.raidCover)
            holders.push_back(entry.first);

        for (ObjectGuid const& guid : holders)
            st.raidCover.erase(guid);

        st.raidCoverOpen = false;
    }

    if (!due)
        return;

    if (!st.raidCoverOpen)
    {
        st.raidCoverOpen = true;
        st.raidCoverLandMs = landMs;
        st.raidCoverPaladin = st.phase == IccSindragosaPhaseId::Air;
        st.raidCoverHymn = false;
        if (st.phase == IccSindragosaPhaseId::Last)
        {
            uint8 const count = ++(tomb ? st.lastTombs : st.lastColds);
            st.raidCoverPaladin = !tomb || count <= LAST_TOMBS_COVERED;
            st.raidCoverHymn = tomb && count <= LAST_TOMBS_HYMNED;
        }
    }

    if (st.raidCoverPaladin && !RaidCoverDealt(st, false))
        for (RaidCover const cover : {RaidCover::AuraMastery, RaidCover::DivineSacrifice})
            if (Player* best = PickRaidCover(members, cover))
            {
                st.raidCover.Set(best->GetGUID(), static_cast<uint8>(cover));
                break;
            }

    if (st.raidCoverHymn && !RaidCoverDealt(st, true))
        if (Player* best = PickRaidCover(members, RaidCover::DivineHymn))
            st.raidCover.Set(best->GetGUID(), static_cast<uint8>(RaidCover::DivineHymn));
}

void AssignSpareMastery(SgState& st, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    if (boss->IsInCombat())
        st.spare = st.spare.Get();

    if (st.spareBy)
    {
        auto const itr = st.raidCover.find(st.spareBy);
        bool const dealt = itr != st.raidCover.end() && static_cast<RaidCover>(itr->second) == RaidCover::AuraMastery;
        if (dealt && getMSTimeDiff(st.spareMs, now) <= SPARE_MASTERY_MS)
            return;

        if (dealt && !st.raidCoverOpen)
            st.raidCover.erase(st.spareBy);

        st.spareBy.Clear();
    }

    if (st.spare.Get() || !boss->IsInCombat() || st.phase != IccSindragosaPhaseId::Last || st.raidCoverOpen ||
        RaidHealthPct(members) >= SPARE_MASTERY_PCT)
        return;

    Player* paladin = PickRaidCover(members, RaidCover::AuraMastery);
    if (!paladin)
        return;

    st.raidCover.Set(paladin->GetGUID(), static_cast<uint8>(RaidCover::AuraMastery));
    st.spareBy = paladin->GetGUID();
    st.spareMs = now;
    st.spare = st.spare.Get() + 1;
}

RaidCover GetSgRaidCover(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || (!st->raidCoverOpen && st->spareBy != bot->GetGUID()) || IsTombed(bot))
        return RaidCover::None;

    auto const itr = st->raidCover.find(bot->GetGUID());
    RaidCover const cover = itr != st->raidCover.end() ? static_cast<RaidCover>(itr->second) : RaidCover::None;
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    Spell const* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    SgBotState const* bs = BotOf(*st, bot);
    if (!spellId || bot->GetSpellHistory()->HasCooldown(spellId) ||
        (channel && channel->GetSpellInfo()->Id == spellId) || (IsRaidCoverChannel(cover) && bs && bs->splash))
        return RaidCover::None;

    return cover;
}

bool IsSgHymnSaved(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    return st && (st->lastTombs < LAST_TOMBS_HYMNED || st->raidCoverOpen);
}

Unit* GetSgCoverTarget(PlayerbotAI* botAI, std::string& spell)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || (!IsHealer(bot) && !IsRetributionCover(bot)) || !IsDutyBot(bot))
        return nullptr;

    SgBotState const* bs = BotOf(*st, bot);
    bool const held = bs && bs->unchainedHeld;
    Player* holder =
        st->coverBy == bot->GetGUID() && (!held || st->coverLow) ? PlayerOf(bot, st->holder) : nullptr;
    char const* name = holder && !Covered(holder) ? CoverSpell(bot, holder) : nullptr;
    NoteDerived(bot, "sg.cover", name ? name : "none");
    if (!name)
        return nullptr;

    spell = name;
    return holder;
}

Player* GetSgCoveredHolder(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* holder =
        st && st->phase == IccSindragosaPhaseId::Last ? PlayerOf(botAI->GetBot(), st->holder) : nullptr;
    return holder && Covered(holder) ? holder : nullptr;
}

bool IsSgSpiritSaved(PlayerbotAI* botAI, Unit* target)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    return st && (st->phase == IccSindragosaPhaseId::Last || boss->GetHealthPct() <= LAST_PHASE_SAVE_PCT) &&
           st->holder && target && target->GetGUID() != st->holder;
}

Unit* GetSgFreedomTarget(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!st || (bs && bs->unchainedHeld) || IsTombed(bot))
        return nullptr;

    auto const itr = st->freedom.find(bot->GetGUID());
    Player* target = itr != st->freedom.end() ? PlayerOf(bot, itr->second) : nullptr;
    if (!target || target->HasAura(SPELL_SG_HAND_OF_FREEDOM) || bot->GetExactDist(target) > FREEDOM_RANGE ||
        !bot->IsWithinLOSInMap(target))
        return nullptr;

    return botAI->CanCastSpell("hand of freedom", target) ? target : nullptr;
}

Unit* GetSgBeaconHealTarget(PlayerbotAI* botAI, std::string& spell)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->beaconed.empty() || !IsDutyBot(bot) || !IsHealer(bot) || IsTombed(bot))
        return nullptr;

    SgBotState const* bs = BotOf(*st, bot);
    if ((bs && bs->unchainedHeld) || GetSgHealFirst(botAI))
        return nullptr;

    std::vector<char const*> names;
    switch (bot->getClass())
    {
        case CLASS_PRIEST:
            names = {"renew", "power word: shield"};
            break;
        case CLASS_DRUID:
            names = {"rejuvenation"};
            break;
        case CLASS_SHAMAN:
            names = {"riptide"};
            break;
        default:
            return nullptr;
    }

    for (ObjectGuid const& guid : st->beaconed)
    {
        Player* member = PlayerOf(bot, guid);
        if (!member || IsTombed(member) || bot->GetExactDist(member) > HEAL_REACH || !bot->IsWithinLOSInMap(member))
            continue;

        if (char const* name = MissingPreHeal(botAI, member, names))
        {
            spell = name;
            return member;
        }
    }

    return nullptr;
}

Unit* GetSgFlyInShieldTarget(PlayerbotAI* botAI, std::string& spell)
{
    Creature* boss = GetSgBoss(botAI);
    Player* bot = botAI->GetBot();
    if (!boss || !IsDutyBot(bot) || !IsHealer(bot) || !bot->IsAlive() || IsTombed(bot))
        return nullptr;

    SgState const* st = StateOf(botAI);
    bool const flyIn = !boss->IsInCombat() && boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    if (!flyIn && !GripLoad(st, bot))
        return nullptr;

    std::vector<char const*> names;
    switch (bot->getClass())
    {
        case CLASS_PRIEST:
            names = {"power word: shield", "renew"};
            break;
        case CLASS_DRUID:
            names = {"rejuvenation", "lifebloom"};
            break;
        case CLASS_SHAMAN:
            names = {"riptide"};
            break;
        case CLASS_PALADIN:
            names = {"sacred shield"};
            break;
        default:
            return nullptr;
    }

    Player* holder = st ? PlayerOf(bot, st->holder) : nullptr;
    std::vector<Player*> tanks;
    for (Player* member : MembersOnMap(bot))
        if (IsTankPlayer(member) && member->IsAlive() && (flyIn || member == holder) && !IsTombed(member) &&
            bot->GetExactDist(member) <= HEAL_REACH && bot->IsWithinLOSInMap(member))
            tanks.push_back(member);

    std::stable_partition(tanks.begin(), tanks.end(), [&](Player* tank) { return tank == holder; });
    bool const sacredShieldMovesOnRecast = bot->getClass() == CLASS_PALADIN;
    for (Player* tank : tanks)
    {
        if (sacredShieldMovesOnRecast && tank != tanks.front())
            break;

        if (char const* name = MissingPreHeal(botAI, tank, names))
        {
            spell = name;
            return tank;
        }
    }

    return nullptr;
}
}
