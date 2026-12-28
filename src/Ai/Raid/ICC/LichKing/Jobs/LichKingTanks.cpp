/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingTanks.h"

#include <algorithm>
#include <iterator>
#include <string_view>
#include <tuple>
#include <unordered_set>
#include <vector>

#include "AiFactory.h"
#include "Creature.h"
#include "DBCStores.h"
#include "ICCSharedHelpers.h"
#include "LichKingClock.h"
#include "LichKingControl.h"
#include "LichKingMoments.h"
#include "LichKingPredict.h"
#include "LichKingRedirects.h"
#include "LichKingSaves.h"
#include "LichKingSpirits.h"
#include "LichKingStands.h"
#include "LichKingVile.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidHumanTankCall.h"
#include "RaidObs.h"
#include "RaidRedirectThreat.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr uint32 HUMAN_MOMENT_LEAD_MS = 2500;
constexpr uint32 FORECAST_STALE_MS = 100;
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;
constexpr float HOLDER_SPLASH_LEAD = 40000.0f;
constexpr float AOE_TAUNT_RADIUS = 10.0f;
constexpr float AOE_TAUNT_SLACK = 2.0f;
constexpr size_t AOE_TAUNT_MIN = 2;
constexpr uint32 SPELL_CHALLENGING_SHOUT = 1161;
constexpr uint32 SPELL_CHALLENGING_ROAR = 5209;
constexpr float TANK_LOW_PCT = 40.0f;
constexpr float HOLDER_LOW_PCT = 70.0f;
constexpr float RETURN_PCT = 70.0f;
constexpr float TANK_LAST_RESORT_PCT = 25.0f;
constexpr uint32 SHAMBLING_EMERGE_MS = 5000;
constexpr uint32 TAUNT_AURA_MS = 3000;
constexpr uint32 EMERGE_TAUNT_LEAD_MS = 1500;
static_assert(EMERGE_TAUNT_LEAD_MS < TAUNT_AURA_MS);
constexpr uint32 SHAMBLING_LATE_MS = 3000;
constexpr uint32 SPIRIT_TAUNT_MS = 2000;
constexpr uint32 SHAMBLING_CAST_MS = 1000;
constexpr uint32 SPIRIT_PERIOD_FIRST_MS = 20000;
constexpr uint32 SPIRIT_PERIOD_SECOND_MS = 15000;
constexpr uint32 THROW_KEPT_MS = 6000;
constexpr uint32 TAUNT_COOLDOWN_MS = 8000;
constexpr uint32 REDIRECT_TAIL_MS = 10000;
constexpr char const* TAUNT_REAPER = "reaper";
constexpr int32 REAPER_FIRST_MS = 40000;
constexpr int32 REAPER_EVERY_MS = 30500;
constexpr int32 REAPER_RETURN_MS = 7000;
constexpr int32 REAPER_LEAD_MS = 5000;
constexpr int32 REAPER_EARLY_MS = 500;
constexpr int32 REAPER_LATE_MS = 10000;
constexpr int32 REAPER_TAUNT_KEEP_MS = static_cast<int32>(TAUNT_COOLDOWN_MS);
constexpr uint32 PICKUP_WAVE_MS = 2500;
constexpr float PICKUP_SELF_REACH = 7.0f;
constexpr float PICKUP_WALK_SHORT = 4.0f;

enum class PickupAim : uint8
{
    Ground,
    Unit,
    Friend,
    Self
};

struct PickupRule
{
    uint8 cls;
    char const* rule;
    char const* spell;
    PickupAim aim;
    float reach;
};

constexpr PickupRule PICKUP_RULES[] = {
    {CLASS_DEATH_KNIGHT, "dnd", "death and decay", PickupAim::Ground, 30.0f},
    {CLASS_DEATH_KNIGHT, "boil", "blood boil", PickupAim::Self, PICKUP_SELF_REACH},
    {CLASS_DEATH_KNIGHT, "grip", "death grip", PickupAim::Unit, 30.0f},
    {CLASS_PALADIN, "shield", "avenger's shield", PickupAim::Unit, 30.0f},
    {CLASS_PALADIN, "defense", "righteous defense", PickupAim::Friend, 40.0f},
    {CLASS_WARRIOR, "clap", "thunder clap", PickupAim::Self, PICKUP_SELF_REACH},
    {CLASS_WARRIOR, "throw", "heroic throw", PickupAim::Unit, 30.0f},
    {CLASS_DRUID, "swipe", "swipe (bear)", PickupAim::Self, PICKUP_SELF_REACH},
    {CLASS_DRUID, "faerie", "faerie fire (feral)", PickupAim::Unit, 30.0f},
};

struct SpiritThrow
{
    uint8 cls;
    char const* spell;
};

constexpr SpiritThrow SPIRIT_THROWS[] = {
    {CLASS_WARRIOR, "heroic throw"},
    {CLASS_PALADIN, "judgement of light"},
    {CLASS_PALADIN, "judgement of wisdom"},
    {CLASS_PALADIN, "avenger's shield"},
    {CLASS_DEATH_KNIGHT, "icy touch"},
    {CLASS_DEATH_KNIGHT, "death coil"},
    {CLASS_DRUID, "faerie fire (feral)"},
};

int32 MsAfter(uint32 from, uint32 to) { return static_cast<int32>(to - from); }

bool IsFighting(IccLichKingPhaseId phase)
{
    return phase == IccLichKingPhaseId::One || phase == IccLichKingPhaseId::Two ||
           phase == IccLichKingPhaseId::Three;
}

bool ShamblingDue(LkState const& st, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One || !st.shamblingMs)
        return false;

    uint32 const since = getMSTimeDiff(st.shamblingMs, now);
    return since + TAUNT_COOLDOWN_MS >= SHAMBLING_PERIOD_MS + SHAMBLING_EMERGE_MS - EMERGE_TAUNT_LEAD_MS &&
           since < SHAMBLING_PERIOD_MS + SHAMBLING_LATE_MS;
}

uint32 AoeTauntSpell(Player* tank, Creature* boss)
{
    uint32 const spellId = tank->getClass() == CLASS_WARRIOR ? SPELL_CHALLENGING_SHOUT
                           : tank->getClass() == CLASS_DRUID ? SPELL_CHALLENGING_ROAR
                                                             : 0;
    if (!spellId || !KnownReady(tank, spellId))
        return 0;

    return boss->IsWithinDist3d(tank->GetPositionX(), tank->GetPositionY(), tank->GetPositionZ(),
                                AOE_TAUNT_RADIUS + AOE_TAUNT_SLACK)
               ? 0
               : spellId;
}

bool HoldsShambling(LkState const& st, ObjectGuid const& tank)
{
    return std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                       { return add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged && add.victim == tank; });
}

bool ShamblingTauntHeld(LkState const& st, Player* bot, AddInfo const& add)
{
    bool const one = st.phase == IccLichKingPhaseId::One;
    if ((!one && st.phase != IccLichKingPhaseId::Two) || add.entry != NPC_LK_SHAMBLING_HORROR)
        return false;

    Creature* unit = CreatureOf(bot, add.guid);
    return unit && (Shockwaving(unit) || (one && TauntTurnsOnCamp(st, bot, add, bot->GetPosition())));
}

bool AoeTauntHeld(LkState const& st, Player* bot)
{
    return std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                       {
                           return add.victim != bot->GetGUID() &&
                                  bot->GetExactDist2d(add.pos) <= AOE_TAUNT_RADIUS + AOE_TAUNT_SLACK &&
                                  ShamblingTauntHeld(st, bot, add);
                       });
}

char const* SaveCallText(std::string_view why)
{
    return why == "death"    ? "the next hit could kill you"
           : why == "frenzy" ? "a Frenzied Shambling is on you"
                             : "Plague Siphon is high";
}

Player* PreferredHolder(Player* bot, std::vector<Player*> const& tanks)
{
    Player* main = GetGroupMainTank(bot);
    Player* best = nullptr;
    auto const rank = [main](Player* tank)
    { return std::make_tuple(tank->getClass() == CLASS_PALADIN, tank != main, tank->GetGUID()); };
    for (Player* tank : tanks)
        if (!best || rank(tank) < rank(best))
            best = tank;

    return best;
}

bool RunesReady(Player* bot, SpellInfo const* info)
{
    SpellRuneCostEntry const* cost =
        info->PowerType == POWER_RUNE ? sSpellRuneCostStore.LookupEntry(info->RuneCostID) : nullptr;
    if (!cost)
        return true;

    int32 ready[NUM_RUNE_TYPES] = {};
    for (uint8 i = 0; i < MAX_RUNES; ++i)
        if (!bot->GetRuneCooldown(i))
            ++ready[bot->GetCurrentRune(i)];

    int32 death = ready[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        death -= std::max(0, static_cast<int32>(cost->RuneCost[type]) - ready[type]);

    return death >= 0;
}

AddInfo const* EmergingShambling(LkState const& st, uint32 now)
{
    AddInfo const* pick = nullptr;
    for (AddInfo const& add : st.adds)
    {
        uint32 const age = getMSTimeDiff(add.seenMs, now);
        if (add.entry == NPC_LK_SHAMBLING_HORROR && age + EMERGE_TAUNT_LEAD_MS >= SHAMBLING_EMERGE_MS &&
            age < SHAMBLING_EMERGE_MS + REDIRECT_TAIL_MS && (!pick || age < getMSTimeDiff(pick->seenMs, now)))
            pick = &add;
    }

    return pick;
}

bool IsUnsettledSpirit(LkState const& st, ObjectGuid const& tank, SpiritInfo const& spirit)
{
    auto const itr = st.spiritTank.find(spirit.guid);
    return !spirit.passive && !spirit.settled && itr != st.spiritTank.end() && itr->second == tank;
}

bool SpiritThrowDue(LkState const& st, Creature* boss, uint32 now)
{
    if (st.quake)
        return false;

    if (!st.spiritMs || static_cast<int32>(st.spiritMs - st.winterMs) < 0)
        return IccBossCastingRemorselessWinter(boss) || IccBossHasRemorselessWinter(boss);

    uint32 const period = st.phase == IccLichKingPhaseId::Winter1 ? SPIRIT_PERIOD_FIRST_MS : SPIRIT_PERIOD_SECOND_MS;
    return getMSTimeDiff(st.spiritMs, now) + THROW_KEPT_MS >= period + SPIRIT_TAUNT_MS;
}

bool ThrowKept(LkState const& st, Player* tank, Creature* boss, uint32 now)
{
    ObjectGuid const own = tank->GetGUID();
    if (st.phase == IccLichKingPhaseId::One)
        return own == st.freeTank &&
               (NextShamblingInMs(st, now) + SHAMBLING_CAST_MS + SHAMBLING_EMERGE_MS <= THROW_KEPT_MS ||
                std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                            {
                                return (add.entry == NPC_LK_SHAMBLING_HORROR && !add.emerged) ||
                                       IsFreshShambling(st, own, add);
                            }));

    return IsWinter(st.phase) && IsSpiritTank(st, own) &&
           (SpiritThrowDue(st, boss, now) ||
            std::any_of(st.spirits.begin(), st.spirits.end(),
                        [&](SpiritInfo const& spirit) { return IsUnsettledSpirit(st, own, spirit); }));
}

uint32 HumanWindowHitMs(LkState const& st, Player* member, Creature* boss, bool& window)
{
    window = false;
    if (Aura const* reaper = member->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_REAPER, boss)))
    {
        window = true;
        return reaper->GetDuration() > 0 ? static_cast<uint32>(reaper->GetDuration()) : 0;
    }

    window = SiphonHigh(st, member, boss);
    return 0;
}

bool TakesReaper(LkState const& st, Player* bot)
{
    auto const itr = st.taunts.find(bot->GetGUID());
    return itr != st.taunts.end() && itr->second.rule && std::string_view(itr->second.rule) == TAUNT_REAPER;
}

bool EarlyTauntDue(Player* bot, SpiritInfo const& spirit, ObjectGuid const& tank, uint32 now)
{
    return spirit.hates && spirit.hates != tank && !HumanTankHolds(bot, spirit.hates) &&
           getMSTimeDiff(spirit.seenMs, now) >= SPIRIT_TAUNT_MS;
}

bool ReaperSwapDue(LkState const& st, Player* holder, Creature* boss)
{
    return holder && st.phase != IccLichKingPhaseId::One && IsFighting(st.phase) && !IsLkSoaking(st, holder) &&
           !boss->HasReactState(REACT_PASSIVE) && boss->GetVictim() == holder && HasReaper(holder, boss);
}

bool ReaperWithin(LkState const& st, uint32 now, int32 leadMs)
{
    int32 dueIn = 0;
    return LkReaperDueIn(st, now, dueIn) && dueIn <= leadMs && dueIn >= -REAPER_LATE_MS;
}

bool ReaperKept(LkState const& st, Player* tank, uint32 now, int32 leadMs)
{
    return tank && LkReaperTaker(st, tank) == tank && !IsLkSoaking(st, tank) && ReaperWithin(st, now, leadMs);
}
}

float LkLowPct(LkState const& st, Player* tank)
{
    return tank->GetGUID() == st.holder ? HOLDER_LOW_PCT : TANK_LOW_PCT;
}

bool LkReaperDueIn(LkState const& st, uint32 now, int32& dueInMs)
{
    if ((st.phase != IccLichKingPhaseId::Two && st.phase != IccLichKingPhaseId::Three) || !st.quakeMs)
        return false;

    uint32 from = st.quakeMs;
    int32 lead = REAPER_FIRST_MS;
    if (st.reaperMs && MsAfter(from, st.reaperMs) > 0)
    {
        from = st.reaperMs;
        lead = REAPER_EVERY_MS;
    }

    if (st.returnMs && MsAfter(from, st.returnMs) > 0)
    {
        from = st.returnMs;
        lead = REAPER_RETURN_MS;
    }

    dueInMs = lead - MsAfter(from, now);
    while (dueInMs < -REAPER_LATE_MS)
        dueInMs += REAPER_EVERY_MS;

    return true;
}

Player* LkReaperTaker(LkState const& st, Player* bot)
{
    if (Player* freeTank = PlayerOf(bot, st.freeTank))
        return freeTank;

    for (Player* member : LkMembersOnMap(bot))
        if (member->GetGUID() != st.holder && IsLkTankPlayer(member) && !UnableToAct(member))
            return member;

    return nullptr;
}

void UpdateReaper(LkState& st, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    uint32 const spellId = sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_REAPER, boss);
    Aura const* fresh = nullptr;
    for (Player* member : members)
        if (Aura const* aura = member->GetAura(spellId); aura && (!fresh || aura->GetDuration() > fresh->GetDuration()))
            fresh = aura;

    int32 dueInMs = 0;
    bool const holderDead = st.holder && std::none_of(members.begin(), members.end(), [&](Player* member)
                                                      { return member->GetGUID() == st.holder; });
    if (fresh && !st.reaperOn)
        st.reaperMs = now - static_cast<uint32>(std::max(0, fresh->GetMaxDuration() - fresh->GetDuration()));
    else if (!fresh && holderDead && LkReaperDueIn(st, now, dueInMs) && dueInMs <= REAPER_EARLY_MS &&
             dueInMs >= -REAPER_STRIKE_LATE_MS)
        st.reaperMs = now;

    st.reaperOn = fresh != nullptr;
}

bool IsReaperDue(LkState const& st, uint32 now) { return ReaperWithin(st, now, REAPER_LEAD_MS); }

void AssignTanks(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss)
{
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : members)
        roster.insert(member->GetGUID());

    auto const holds = [&](Player* player)
    { return player && roster.count(player->GetGUID()) && IsLkTankPlayer(player) && !UnableToAct(player); };

    std::vector<Player*> botTanks;
    for (Player* member : members)
        if (IsLkDutyBot(member) && IsLkTankPlayer(member))
            botTanks.push_back(member);

    std::sort(botTanks.begin(), botTanks.end(), IccGuidLess());

    bool const one = st.phase == IccLichKingPhaseId::One;
    ObjectGuid const wasFree = st.freeTank;
    bool const wasBoth = wasFree && wasFree == st.holder;
    if (one && st.holder && !st.lostTank && !wasBoth && !roster.count(st.holder))
        st.lostTank = st.holder;

    Unit* victim = boss->IsInCombat() ? boss->GetVictim() : nullptr;
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holds(holder))
        holder = PlayerOf(bot, st.holder);
    if (!holds(holder))
    {
        std::vector<Player*> tanks;
        for (Player* member : members)
            if (holds(member))
                tanks.push_back(member);

        holder = PreferredHolder(bot, tanks);
    }

    st.holder = holds(holder) ? holder->GetGUID() : ObjectGuid::Empty;
    if (!one || st.lostTank == st.holder)
        st.lostTank.Clear();

    st.freeTank.Clear();
    for (Player* tank : botTanks)
        if (tank->GetGUID() != st.holder && tank->GetGUID() != st.lostTank && holds(tank))
        {
            st.freeTank = tank->GetGUID();
            break;
        }

    if (one && !st.freeTank && st.holder && st.holder == wasFree &&
        (wasBoth || roster.count(st.lostTank) || HoldsShambling(st, st.holder)))
        st.freeTank = st.holder;

    AssignGhoulTank(st, members);

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.tank)
        if (entry.first != st.holder && entry.first != st.freeTank && entry.first != st.ghoulTank)
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.tank.erase(guid);

    if (st.holder)
        st.tank[st.holder] = static_cast<uint8>(LkTankRole::Holder);
    if (st.freeTank && st.freeTank != st.holder)
        st.tank[st.freeTank] = static_cast<uint8>(LkTankRole::Free);
    if (st.ghoulTank)
        st.tank[st.ghoulTank] = static_cast<uint8>(LkTankRole::Ghouls);
}

void AssignGhoulTank(LkState& st, std::vector<Player*> const& members)
{
    ObjectGuid const previous = st.ghoulTank;
    st.ghoulTank.Clear();
    if (st.phase != IccLichKingPhaseId::One)
        return;

    bool const addTank = std::any_of(members.begin(), members.end(), [&](Player* member)
                                     { return IsLkTankPlayer(member) && member->GetGUID() != st.holder; });
    auto const rank = [&](Player* member)
    {
        bool const dk = member->getClass() == CLASS_DEATH_KNIGHT;
        return std::make_tuple(!dk, member->GetGUID() != previous,
                               dk && AiFactory::GetPlayerSpecTab(member) != DEATH_KNIGHT_TAB_UNHOLY, member->GetGUID());
    };

    Player* best = nullptr;
    for (Player* member : members)
    {
        uint8 const cls = member->getClass();
        if (!IsLkDutyBot(member) || !IsRaidDpsBot(member) || UnableToAct(member) ||
            (cls != CLASS_DEATH_KNIGHT && (cls != CLASS_PALADIN || addTank)))
            continue;

        if (!best || rank(member) < rank(best))
            best = member;
    }

    if (best)
        st.ghoulTank = best->GetGUID();
}

Player* LkMainTank(Player* bot, std::vector<Player*> const& members)
{
    if (LkState const* st = LkStateOf(bot))
        if (Player* holder = PlayerOf(bot, st->holder))
            return holder;

    std::vector<Player*> tanks;
    for (Player* member : members)
        if (IsLkTankPlayer(member) && member->IsAlive())
            tanks.push_back(member);

    return PreferredHolder(bot, tanks);
}

void AssignTaunts(LkState& st, Player* bot, Creature* boss, uint32 now)
{
    st.taunts.clear();
    if (!boss->IsInCombat() || st.phase == IccLichKingPhaseId::Outro ||
        st.phase == IccLichKingPhaseId::Frostmourne)
        return;

    Player* holder = PlayerOf(bot, st.holder);
    Player* freeTank = PlayerOf(bot, st.freeTank);
    auto const elect = [&](Player* tank, char const* rule, ObjectGuid const& unit, bool aoe)
    {
        if (tank && IsLkDutyBot(tank) && !st.taunts.count(tank->GetGUID()))
            st.taunts[tank->GetGUID()] = {rule, unit, aoe};
    };

    Unit* victim = boss->GetVictim();
    bool const aggressive = !boss->HasReactState(REACT_PASSIVE) && IsFighting(st.phase);

    if (freeTank && ReaperSwapDue(st, holder, boss))
        elect(freeTank, TAUNT_REAPER, boss->GetGUID(), false);

    if (aggressive && holder && victim && victim != holder)
    {
        Player* held = victim->ToPlayer();
        if (!(held && IsLkTankPlayer(held)))
            elect(holder, "back", boss->GetGUID(), false);
    }

    Player* returning = PlayerOf(bot, st.lostTank);
    if (aggressive && returning && !UnableToAct(returning) && returning->GetHealthPct() >= RETURN_PCT)
        elect(returning, "return", boss->GetGUID(), false);

    bool const two = st.phase == IccLichKingPhaseId::Two;
    Player* leftoverTank = IsWinter(st.phase) ? PlayerOf(bot, ShamblingTank(st)) : two ? freeTank : nullptr;
    ShamblingWork const work = leftoverTank ? ShamblingsFor(st, leftoverTank) : ShamblingWork();
    bool const kept = two && ReaperKept(st, leftoverTank, now, REAPER_TAUNT_KEEP_MS);
    bool const owed = work.loose || work.rising || (work.coming && !IsAside(st, now));
    auto const loose = [&](Player* tank, AddInfo const& add)
    {
        return add.emerged && add.inCombat && add.victim != tank->GetGUID() &&
               !(st.ghoulTank && add.entry == NPC_LK_DRUDGE_GHOUL) &&
               !(leftoverTank && HumanTankHolds(bot, add.victim));
    };
    auto const crowded = [&](Player* tank)
    {
        size_t const close =
            std::count_if(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                          { return loose(tank, add) && tank->GetExactDist2d(add.pos) <= AOE_TAUNT_RADIUS; });
        return close >= AOE_TAUNT_MIN && AoeTauntSpell(tank, boss);
    };
    if (work.loose && !kept)
        elect(leftoverTank, "add", work.loose->guid, crowded(leftoverTank));
    else if (AddInfo const* rising = work.rising && !kept ? RisingShambling(st, leftoverTank, now) : nullptr)
        elect(leftoverTank, "emerge", rising->guid, false);

    for (SpiritInfo const& spirit : st.spirits)
    {
        auto const itr = st.spiritTank.find(spirit.guid);
        if (spirit.passive || itr == st.spiritTank.end() || spirit.victim == itr->second ||
            (spirit.rooted && !EarlyTauntDue(bot, spirit, itr->second, now)) ||
            (owed && itr->second == leftoverTank->GetGUID()))
            continue;

        Player* taker = PlayerOf(bot, itr->second);
        if (!ReaperKept(st, taker, now, REAPER_TAUNT_KEEP_MS))
            elect(taker, "spirit", spirit.guid, false);
    }

    if (ObjectGuid const passing = freeTank ? PassingVile(st, freeTank) : ObjectGuid::Empty)
        elect(freeTank, "vile", passing, false);

    if (Player* ghoulTank = PlayerOf(bot, st.ghoulTank))
    {
        AddInfo const* nearest = nullptr;
        for (AddInfo const& add : st.adds)
            if (add.entry == NPC_LK_DRUDGE_GHOUL && add.emerged && add.inCombat && add.victim != st.ghoulTank &&
                (!nearest || ghoulTank->GetExactDist2d(add.pos) < ghoulTank->GetExactDist2d(nearest->pos)))
                nearest = &add;

        if (nearest)
            elect(ghoulTank, "add", nearest->guid, false);
    }

    Player* addTank = st.phase == IccLichKingPhaseId::One ? freeTank : nullptr;
    if (addTank)
    {
        AddInfo const* nearest = nullptr;
        AddInfo const* shambling = nullptr;
        AddInfo const* rising = RisingShambling(st, addTank, now);
        bool saveTaunt = ShamblingDue(st, now);
        auto const nearer = [&](AddInfo const& add, AddInfo const* than)
        { return !than || addTank->GetExactDist2d(add.pos) < addTank->GetExactDist2d(than->pos); };

        for (AddInfo const& add : st.adds)
        {
            saveTaunt = saveTaunt || (add.entry == NPC_LK_SHAMBLING_HORROR && !add.emerged);
            if (!loose(addTank, add))
                continue;

            if (nearer(add, nearest))
                nearest = &add;

            if (add.entry == NPC_LK_SHAMBLING_HORROR && nearer(add, shambling))
                shambling = &add;
        }

        if (!shambling && rising)
            elect(addTank, "emerge", rising->guid, false);
        else if (AddInfo const* pick = shambling ? shambling : saveTaunt ? nullptr : nearest)
            elect(addTank, "add", pick->guid, crowded(addTank));
    }
}

void AssignPickup(LkState& st, Player* bot, Creature* boss, uint32 now)
{
    st.pickups.clear();
    ObjectGuid const taker = st.ghoulTank ? st.ghoulTank : st.freeTank;
    Player* tank = PlayerOf(bot, taker);
    PlayerbotAI* ai = tank && IsLkDutyBot(tank) && !UnableToAct(tank) ? GET_PLAYERBOT_AI(tank) : nullptr;
    if (!ai || !boss->IsInCombat() || st.phase != IccLichKingPhaseId::One)
        return;

    auto const shambling = [&](ObjectGuid const& guid)
    {
        return std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                           { return add.guid == guid && add.entry == NPC_LK_SHAMBLING_HORROR; });
    };

    auto const duty = st.taunts.find(tank->GetGUID());
    if (duty != st.taunts.end() && (duty->second.unit == boss->GetGUID() || shambling(duty->second.unit)))
        return;

    std::vector<AddInfo const*> loose;
    float sumX = 0.0f;
    float sumY = 0.0f;
    uint32 oldest = 0;
    Unit* const struck = boss->GetVictim();
    std::unordered_map<ObjectGuid, size_t> attacked;
    for (AddInfo const& add : st.adds)
    {
        if (add.entry != NPC_LK_DRUDGE_GHOUL || add.victim == taker)
            continue;

        loose.push_back(&add);
        sumX += add.pos.GetPositionX();
        sumY += add.pos.GetPositionY();
        oldest = std::max(oldest, getMSTimeDiff(add.seenMs, now));
        Player* victim = add.emerged ? PlayerOf(bot, add.victim) : nullptr;
        if (victim && victim != struck && !IsLkTankPlayer(victim))
            ++attacked[add.victim];
    }

    if (loose.empty() || oldest < PICKUP_WAVE_MS)
        return;

    float const count = static_cast<float>(loose.size());
    Position const centre(sumX / count, sumY / count, FLOOR_Z);
    float const apart = tank->GetExactDist2d(centre);
    AddInfo const* aimed = nullptr;
    for (AddInfo const* add : loose)
        if (!aimed || add->pos.GetExactDist2d(centre) < aimed->pos.GetExactDist2d(centre))
            aimed = add;

    float walkReach = 0.0f;
    uint32 walkSpell = 0;
    char const* walkRule = nullptr;
    bool const throwKept = tank->getClass() != CLASS_DEATH_KNIGHT && ThrowKept(st, tank, boss, now);
    for (PickupRule const& rule : PICKUP_RULES)
    {
        if (throwKept && rule.aim == PickupAim::Unit)
            continue;

        uint32 const spellId = rule.cls == tank->getClass() ? SpellIdOf(ai, rule.spell) : 0;
        SpellInfo const* info = KnownReady(tank, spellId);
        if (!info || !RunesReady(tank, info))
            continue;

        PickupDuty pick{rule.rule, spellId, ObjectGuid::Empty, centre, rule.aim == PickupAim::Ground, false};
        bool fits = false;
        switch (rule.aim)
        {
            case PickupAim::Ground:
            case PickupAim::Self:
                fits = apart <= rule.reach;
                break;
            case PickupAim::Unit:
                pick.unit = aimed->guid;
                fits = tank->GetExactDist2d(aimed->pos) <= rule.reach;
                break;
            case PickupAim::Friend:
            {
                auto const most = std::max_element(attacked.begin(), attacked.end(), [](auto const& a, auto const& b)
                                                   { return a.second < b.second; });
                Player* friendly = most != attacked.end() ? PlayerOf(bot, most->first) : nullptr;
                pick.unit = friendly ? friendly->GetGUID() : ObjectGuid::Empty;
                fits = friendly && tank->GetExactDist2d(friendly) <= rule.reach;
                break;
            }
        }

        if (fits)
        {
            st.pickups[tank->GetGUID()] = pick;
            return;
        }

        if (rule.aim != PickupAim::Friend && rule.reach > walkReach)
        {
            walkReach = rule.reach;
            walkSpell = spellId;
            walkRule = rule.rule;
        }
    }

    bool const holding = std::any_of(st.adds.begin(), st.adds.end(), [&](AddInfo const& add)
                                     { return add.entry == NPC_LK_SHAMBLING_HORROR && add.victim == st.freeTank; });
    if (!walkRule || holding || throwKept || st.ghoulTank || ShamblingDue(st, now) || RisingShambling(st, tank, now))
        return;

    Position const spot = Toward(centre, tank->GetPosition(), walkReach - PICKUP_WALK_SHORT);
    st.pickups[tank->GetGUID()] = {walkRule, walkSpell, ObjectGuid::Empty,
                                   Position(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z), false, true};
}

AddInfo const* RisingShambling(LkState const& st, Player* tank, uint32 now)
{
    AddInfo const* rising = nullptr;
    for (AddInfo const& add : st.adds)
        if (add.entry == NPC_LK_SHAMBLING_HORROR && !add.emerged &&
            getMSTimeDiff(add.seenMs, now) >= SHAMBLING_EMERGE_MS - EMERGE_TAUNT_LEAD_MS &&
            (!rising || tank->GetExactDist2d(add.pos) < tank->GetExactDist2d(rising->pos)))
            rising = &add;

    return rising;
}

bool KillableShambling(AddInfo const& add)
{
    return add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged && add.inCombat && add.held && add.settled;
}

bool IsFreshShambling(LkState const& st, ObjectGuid const& tank, AddInfo const& add)
{
    return st.phase == IccLichKingPhaseId::One && tank == st.freeTank && add.entry == NPC_LK_SHAMBLING_HORROR &&
           add.emerged && add.inCombat && add.victim == tank && !add.firm;
}

bool HolderMayFlip(Player* holder, AddInfo const& add)
{
    if (add.entry != NPC_LK_SHAMBLING_HORROR || add.victim == holder->GetGUID())
        return false;

    if (!KillableShambling(add))
        return true;

    Creature* unit = CreatureOf(holder, add.guid);
    Unit* victim = unit ? unit->GetVictim() : nullptr;
    if (!victim)
        return true;

    return unit->GetThreatMgr().GetThreat(victim) - unit->GetThreatMgr().GetThreat(holder) < HOLDER_SPLASH_LEAD;
}

void UpdateBrake(LkState& st, LkBotState& bs, Player* bot, Creature* boss)
{
    bool hold = false;
    Player* holder = PlayerOf(bot, st.holder);
    if (boss->IsInCombat() && IsFighting(st.phase) && !boss->HasReactState(REACT_PASSIVE) && holder &&
        holder != bot)
    {
        float const top = boss->GetThreatMgr().GetThreat(holder);
        float const own = boss->GetThreatMgr().GetThreat(bot);
        float const share = st.brake.count(bot->GetGUID()) ? BRAKE_RELEASE : BRAKE_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        st.brake.insert(bot->GetGUID());
    else
        st.brake.erase(bot->GetGUID());

    std::unordered_set<ObjectGuid> braked;
    bool shambling = false;
    bool spirit = false;
    bool waiting = false;
    if (IsRaidDpsBot(bot))
    {
        ObjectGuid const redirected = OpenRedirectOn(st, bot);
        auto const over = [&](ObjectGuid const& guid)
        {
            Creature* unit = CreatureOf(bot, guid);
            Unit* victim = unit ? unit->GetVictim() : nullptr;
            if (!victim || !IsLkTankPlayer(victim->ToPlayer()))
                return false;

            float const top = unit->GetThreatMgr().GetThreat(victim);
            float const own = unit->GetThreatMgr().GetThreat(bot);
            float const share = bs.brakedAdds.count(guid) ? BRAKE_RELEASE : BRAKE_CAP;
            return top > 0.0f && own > 0.0f && own >= share * top;
        };

        for (AddInfo const& add : st.adds)
            if (add.guid != redirected && KillableShambling(add) && over(add.guid))
            {
                braked.insert(add.guid);
                shambling = true;
            }

        bool const taker = IsWinter(st.phase) ? !st.spiritTanks.empty() : static_cast<bool>(st.freeTank);
        for (SpiritInfo const& info : st.spirits)
        {
            if (!info.inCombat || info.guid == redirected)
                continue;

            if (over(info.guid))
            {
                braked.insert(info.guid);
                spirit = true;
            }
            else if (taker && !info.settled)
            {
                braked.insert(info.guid);
                waiting = true;
            }
        }
    }

    bs.brakedAdds.swap(braked);
    if (shambling)
        st.addBrake.insert(bot->GetGUID());
    else
        st.addBrake.erase(bot->GetGUID());

    if (spirit)
        st.spiritBrake.insert(bot->GetGUID());
    else
        st.spiritBrake.erase(bot->GetGUID());

    if (waiting)
        st.spiritWait.insert(bot->GetGUID());
    else
        st.spiritWait.erase(bot->GetGUID());
}

bool BrakedOnBoss(LkState const& st, Player* bot)
{
    bool const winter = st.phase == IccLichKingPhaseId::Winter2 && !st.quake;
    return st.brake.count(bot->GetGUID()) || ((winter || st.infestStop.Get()) && IsRaidDpsBot(bot));
}

void CallHumanTank(LkState& st, Player* sender, Creature* boss, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    if (!boss->IsInCombat())
        return;

    Player* taker = ReaperSwapDue(st, PlayerOf(sender, st.holder), boss) ? LkReaperTaker(st, sender) : nullptr;
    std::vector<Player*> const members = LkMembersOnMap(sender);
    std::vector<TankMoment> const moments = st.phase == IccLichKingPhaseId::Three
                                                ? LkTankMoments(st, members, boss, now, HUMAN_MOMENT_LEAD_MS)
                                                : std::vector<TankMoment>();
    for (Player* member : members)
    {
        if (IsLkDutyBot(member) || !IsLkTankPlayer(member))
            continue;

        if (PredictsSaves(st.phase))
        {
            char const* need = HumanSaveCall(st, member, boss, now);
            bool const physical = !ReaperKills(st, member, boss, FORECAST_STALE_MS);
            if (uint32 const spellId = need ? ReadyTankDefensiveSpell(member, physical, 0, 0) : 0)
                CallHumanTankDefensive(sender, member, spellId, 0, SaveCallText(need), "lk.humancall");

            continue;
        }

        bool window = false;
        uint32 const hitInMs = HumanWindowHitMs(st, member, boss, window);
        bool const low = member->GetHealthPct() < LkLowPct(st, member);
        bool const frenzy = FrenzyOn(st, member);
        bool const taking = member == taker;
        auto const due = [&](LkMoment kind)
        {
            return std::any_of(moments.begin(), moments.end(), [&](TankMoment const& moment)
                               { return moment.kind == kind && moment.tank == member; });
        };
        bool const struck = due(LkMoment::Strike);
        bool const soaking = due(LkMoment::Landing);
        bool const hasted = due(LkMoment::Haste);
        if (!low && !window && !frenzy && !taking && !struck && !soaking && !hasted)
            continue;

        bool const reaper = member->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_REAPER, boss));
        char const* why = low       ? "you are low"
                          : hitInMs ? "Soul Reaper lands"
                          : window  ? "Plague Siphon is high"
                          : taking  ? "Soul Reaper swap"
                          : struck  ? "Soul Reaper strikes"
                          : soaking ? "you take the Vile Spirits"
                          : hasted  ? "he hits faster"
                                    : "a Frenzied Shambling is on you";
        if (uint32 const spellId = ReadyTankDefensiveSpell(member, !reaper && !struck && !soaking, 0, hitInMs))
            CallHumanTankDefensive(sender, member, spellId, hitInMs, why, "lk.humancall");
    }
}

LkTankRole GetLkTankRole(PlayerbotAI* botAI, Player* player)
{
    LkState const* st = player ? StateOf(botAI) : nullptr;
    if (!st)
        return LkTankRole::None;

    auto const itr = st->tank.find(player->GetGUID());
    return itr != st->tank.end() ? static_cast<LkTankRole>(itr->second) : LkTankRole::None;
}

Player* GetLkHolder(PlayerbotAI* botAI)
{
    LkState const* st = StateOf(botAI);
    return st ? PlayerOf(botAI->GetBot(), st->holder) : nullptr;
}

Player* GetLkFreeTank(PlayerbotAI* botAI)
{
    LkState const* st = StateOf(botAI);
    return st ? PlayerOf(botAI->GetBot(), st->freeTank) : nullptr;
}

bool IsLkTankDefensiveHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    return IsLkLive(botAI) && (bot->GetHealthPct() >= TANK_LAST_RESORT_PCT ||
                               (st && BooksSaves(st->phase) && (IsSaved(bot) || st->saves.count(bot->GetGUID()))));
}

uint32 GetLkTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !boss->IsInCombat() || !IsLkDutyBot(bot) || !IsLkTankPlayer(bot) || UnableToAct(bot))
        return 0;

    if (BooksSaves(st->phase))
    {
        uint32 const button = OwnSave(*st, bot);
        if (noteKind)
            NoteDerived(bot, noteKind, button ? std::to_string(button) : "idle");

        return button && botAI->CanCastSpell(button, bot) ? button : 0;
    }

    bool const low = bot->GetHealthPct() < LkLowPct(*st, bot);
    bool const reaper = HasReaper(bot, boss);
    bool const siphon = SiphonHigh(*st, bot, boss);
    bool enrage = false;
    if (st->freeTank == bot->GetGUID())
        for (AddInfo const& add : st->adds)
            if (Unit* unit = add.enraged && add.victim == bot->GetGUID() ? FoeOf(bot, add.guid) : nullptr)
                enrage = enrage || !IsLkEnrageAnswered(*st, unit);

    bool const aside = st->freeTank == bot->GetGUID() && IsAside(*st, getMSTime()) &&
                       (!st->quakeSecond || ReadyTankDefensiveCount(bot, true) > 1) &&
                       std::any_of(st->spirits.begin(), st->spirits.end(),
                                   [&](SpiritInfo const& spirit) { return spirit.victim == bot->GetGUID(); });
    bool const frenzy = FrenzyOn(*st, bot);
    if (!low && !reaper && !siphon && !enrage && !frenzy && !aside)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, !reaper);
}

bool IsLkTankFormDue(PlayerbotAI* botAI)
{
    Creature* boss = GetLkBoss(botAI);
    return boss && (IsLive(boss) || IsIntro(boss));
}

char const* GetLkTankStance(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsLkDutyBot(bot) || !IsLkTankPlayer(bot) || UnableToAct(bot) || !IsLkTankFormDue(botAI))
        return nullptr;

    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (bot->getClass() == CLASS_WARRIOR)
        return form != FORM_DEFENSIVESTANCE && botAI->CanCastSpell("defensive stance", bot) ? "defensive stance"
                                                                                             : nullptr;

    if (bot->getClass() != CLASS_DRUID || form == FORM_BEAR || form == FORM_DIREBEAR)
        return nullptr;

    for (char const* spell : {"dire bear form", "bear form"})
        if (botAI->CanCastSpell(spell, bot))
            return spell;

    return nullptr;
}

Unit* GetLkTauntTarget(PlayerbotAI* botAI, uint32& aoeSpell)
{
    aoeSpell = 0;
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot) || (!IsLkTankPlayer(bot) && st->ghoulTank != bot->GetGUID()) || UnableToAct(bot))
        return nullptr;

    auto const itr = st->taunts.find(bot->GetGUID());
    if (itr == st->taunts.end())
        return nullptr;

    Unit* unit = itr->second.unit == boss->GetGUID() ? boss : ObjectAccessor::GetCreature(*bot, itr->second.unit);
    if (!unit || !unit->IsAlive() || !bot->IsValidAttackTarget(unit))
        return nullptr;

    if (itr->second.aoe && bot->GetExactDist2d(unit) <= AOE_TAUNT_RADIUS && !AoeTauntHeld(*st, bot))
        if (uint32 const spellId = AoeTauntSpell(bot, boss))
        {
            aoeSpell = spellId;
            return unit;
        }

    if (!ClassTauntReady(botAI) || bot->GetExactDist(unit) > TAUNT_RANGE || !bot->IsWithinLOSInMap(unit) ||
        unit->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_TAUNT_IMMUNE)
        return nullptr;

    bool const held = std::any_of(st->adds.begin(), st->adds.end(), [&](AddInfo const& add)
                                  { return add.guid == unit->GetGUID() && ShamblingTauntHeld(*st, bot, add); });
    return held ? nullptr : unit;
}

bool IsLkVileTauntDue(PlayerbotAI* botAI)
{
    uint32 aoeSpell = 0;
    Unit* unit = GetLkTauntTarget(botAI, aoeSpell);
    return unit && unit->GetEntry() == NPC_LK_VILE_SPIRIT;
}

bool GetLkPickup(PlayerbotAI* botAI, PickupDuty& duty, Unit*& target)
{
    target = nullptr;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || UnableToAct(bot))
        return false;

    auto const itr = st->pickups.find(bot->GetGUID());
    if (itr == st->pickups.end() || itr->second.walk)
        return false;

    duty = itr->second;
    Position const& at = duty.spot;
    if (duty.ground)
        return botAI->CanCastSpell(duty.spell, at.GetPositionX(), at.GetPositionY(), at.GetPositionZ());

    target = duty.unit.IsEmpty() ? bot : ObjectAccessor::GetUnit(*bot, duty.unit);
    if (!target || !target->IsAlive() ||
        (target != bot && std::any_of(st->adds.begin(), st->adds.end(), [&](AddInfo const& add)
                                      { return add.victim == duty.unit && ShamblingTauntHeld(*st, bot, add); })))
        return false;

    return botAI->CanCastSpell(duty.spell, target);
}

Unit* GetLkSpiritThrow(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || (st->spirits.empty() && st->adds.empty()) || !IsLkDutyBot(bot) || !IsLkTankPlayer(bot) ||
        UnableToAct(bot))
        return nullptr;

    ObjectGuid const own = bot->GetGUID();
    Creature* target = nullptr;
    auto const consider = [&](ObjectGuid const& guid)
    {
        Creature* unit = CreatureOf(bot, guid);
        if (unit && unit->IsAlive() && !bot->IsWithinMeleeRange(unit) && bot->IsValidAttackTarget(unit) &&
            (!target || bot->GetExactDist2d(unit) < bot->GetExactDist2d(target)))
            target = unit;
    };
    for (SpiritInfo const& spirit : st->spirits)
        if (IsUnsettledSpirit(*st, own, spirit) && (spirit.victim == own || spirit.hates == own))
            consider(spirit.guid);

    for (AddInfo const& add : st->adds)
        if (IsFreshShambling(*st, own, add))
            consider(add.guid);

    if (!target)
        return nullptr;

    for (SpiritThrow const& rule : SPIRIT_THROWS)
    {
        uint32 const id = rule.cls == bot->getClass() ? SpellIdOf(botAI, rule.spell) : 0;
        SpellInfo const* info = KnownReady(bot, id);
        if (info && RunesReady(bot, info) && botAI->CanCastSpell(id, target))
        {
            spellId = id;
            return target;
        }
    }

    return nullptr;
}

bool IsLkThrowHeld(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot) || !ThrowKept(*st, bot, boss, getMSTime()))
        return false;

    ObjectGuid const own = bot->GetGUID();
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    ObjectGuid const aimed = target ? target->GetGUID() : ObjectGuid::Empty;
    return std::none_of(st->adds.begin(), st->adds.end(), [&](AddInfo const& add)
                        { return add.guid == aimed && IsFreshShambling(*st, own, add); }) &&
           std::none_of(st->spirits.begin(), st->spirits.end(), [&](SpiritInfo const& spirit)
                        { return spirit.guid == aimed && IsUnsettledSpirit(*st, own, spirit); });
}

bool IsLkPickupSpellHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->phase == IccLichKingPhaseId::One &&
           (st->ghoulTank ? st->ghoulTank : st->freeTank) == botAI->GetBot()->GetGUID();
}

bool IsLkReaperTauntDue(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    uint32 aoeSpell = 0;
    return st && TakesReaper(*st, botAI->GetBot()) && GetLkTauntTarget(botAI, aoeSpell);
}

bool IsLkQuakeAside(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->quake && st->freeTank == botAI->GetBot()->GetGUID() && IsAside(*st, getMSTime());
}

bool IsLkMomentSaveDue(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->phase == IccLichKingPhaseId::Three && GetLkTankDefensive(botAI, "lk.defensive");
}

bool IsLkReaperTauntKept(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    return st && (TakesReaper(*st, bot) || ReaperKept(*st, bot, getMSTime(), REAPER_TAUNT_KEEP_MS));
}

Player* GetLkShamblingRedirectTank(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    uint8 const cls = bot->getClass();
    if (!st || st->phase != IccLichKingPhaseId::One || (cls != CLASS_HUNTER && cls != CLASS_ROGUE) ||
        !IsLkDutyBot(bot) || UnableToAct(bot) || !EmergingShambling(*st, getMSTime()))
        return nullptr;

    Player* tank = PlayerOf(bot, st->freeTank);
    if (!tank || tank == bot || UnableToAct(tank) ||
        (cls == CLASS_ROGUE && !bot->IsWithinDistInMap(tank, TRICKS_RANGE)))
        return nullptr;

    return tank;
}

Unit* GetLkShamblingDumpTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    AddInfo const* add = st && GetLkShamblingRedirectTank(botAI) ? EmergingShambling(*st, getMSTime()) : nullptr;
    Creature* unit = add && add->emerged ? CreatureOf(botAI->GetBot(), add->guid) : nullptr;
    return unit && unit->IsAlive() && botAI->GetBot()->IsValidAttackTarget(unit) ? unit : nullptr;
}

bool IsLkShamblingRedirectDue(PlayerbotAI* botAI)
{
    Player* tank = GetLkShamblingRedirectTank(botAI);
    if (!tank)
        return false;

    Player* bot = botAI->GetBot();
    if (bot->getClass() == CLASS_ROGUE)
        return botAI->CanCastSpell("tricks of the trade", tank);

    return botAI->CanCastSpell("misdirection", tank) ||
           (bot->HasAura(SPELL_MISDIRECTION_PROC) && GetLkShamblingDumpTarget(botAI));
}

bool IsLkBraked(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && BrakedOnBoss(*st, botAI->GetBot());
}

bool IsLkAddBraked(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    ObjectGuid const guid = botAI->GetBot()->GetGUID();
    return st && (st->addBrake.count(guid) || st->spiritBrake.count(guid) || st->spiritWait.count(guid));
}

bool IsLkBrakedOn(PlayerbotAI* botAI, Unit* unit)
{
    Creature* boss = nullptr;
    LkState const* st = unit ? LiveStateOf(botAI, &boss) : nullptr;
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    if (unit == boss)
        return BrakedOnBoss(*st, bot);

    LkBotState const* bs = BotOf(*st, bot);
    return bs && bs->brakedAdds.count(unit->GetGUID());
}

bool IsLkMinionBraked(PlayerbotAI* botAI, Unit* unit)
{
    LkState const* st = LiveStateOf(botAI);
    if (st && IsWinter(st->phase))
        return false;

    Creature* minion = unit ? unit->ToCreature() : nullptr;
    return minion && minion->IsAlive() && minion->GetCharmInfo() && IsLkBrakedOn(botAI, minion->GetVictim());
}

bool HasLkBrakedMinion(PlayerbotAI* botAI)
{
    Unit::ControlSet const& controlled = botAI->GetBot()->m_Controlled;
    return std::any_of(controlled.begin(), controlled.end(),
                       [botAI](Unit* unit) { return IsLkMinionBraked(botAI, unit); });
}
}
