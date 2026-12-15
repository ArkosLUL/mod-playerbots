/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideTanks.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDefensive.h"
#include "RaidHumanTankCall.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr int32 PLAGUE_PERIOD_MS = 10000;
constexpr int32 SWAP_LEAD_MS = 1200;
constexpr int32 SHARE_LEAD_MS = 2500;
constexpr uint8 HOLD_APPLICATIONS = 2;
constexpr uint8 STACK_CEILING = 3;
constexpr float TAUNT_RANGE = 30.0f;
constexpr float SHARER_MIN_HEALTH_PCT = 80.0f;
constexpr uint8 SHARER_MAX_STACKS = 1;
constexpr uint32 SHARE_WINDOW_MS = static_cast<uint32>(SWAP_LEAD_MS) + 600;
constexpr uint32 SHARE_HEALTH_STEP = 5;
constexpr uint32 HOLD_DEFENSIVE_MS = 4000;
constexpr float HAND_RANGE = 30.0f;
constexpr float SUPPRESS_RANGE = 40.0f;

Player* SwapTaunter(PpState const& st, Player* bot, Creature* boss, char const*& kind);

uint32 ReadyHand(Player* paladin)
{
    PlayerbotAI* paladinAI = GET_PLAYERBOT_AI(paladin);
    uint32 const spellId =
        paladinAI ? paladinAI->GetAiObjectContext()->GetValue<uint32>("spell id", "hand of protection")->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !paladin->HasSpell(spellId) || paladin->GetSpellHistory()->HasCooldown(spellId) ||
        !IcecrownHelpers::CanPayFor(paladin, info))
        return 0;

    return spellId;
}

bool Handed(Player* member) { return member->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL); }

bool FreeCaster(PpState const& st, Player* caster, Player* sharer, float range)
{
    return IsDutyBot(caster) && !IsHolder(caster, st) && !RiddenAbomination(caster) &&
           !caster->HasUnitState(UNIT_STATE_LOST_CONTROL) && !caster->HasUnitFlag(UNIT_FLAG_SILENCED) &&
           caster->GetExactDist(sharer) <= range && caster->IsWithinLOSInMap(sharer);
}

Player* HandProtector(PpState const& st, Player* sharer, std::vector<Player*> const& members)
{
    if (sharer->HasAura(SPELL_PP_FORBEARANCE) || sharer->HasAura(SPELL_PP_AVENGING_WRATH_MARKER))
        return nullptr;

    Player* best = nullptr;
    for (Player* paladin : members)
    {
        if (paladin->getClass() != CLASS_PALADIN || !FreeCaster(st, paladin, sharer, HAND_RANGE) ||
            !ReadyHand(paladin))
            continue;

        auto const rank = [sharer](Player* player)
        {
            return std::make_tuple(player == sharer, IsTankPlayer(player), player->GetExactDist(sharer),
                                   player->GetGUID());
        };
        if (!best || rank(paladin) < rank(best))
            best = paladin;
    }

    return best;
}

uint32 ReadySuppression(Player* priest)
{
    PlayerbotAI* priestAI = GET_PLAYERBOT_AI(priest);
    uint32 const spellId =
        priestAI ? priestAI->GetAiObjectContext()->GetValue<uint32>("spell id", "pain suppression")->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !priest->HasSpell(spellId) || priest->GetSpellHistory()->HasCooldown(spellId) ||
        !IcecrownHelpers::CanPayFor(priest, info))
        return 0;

    return spellId;
}

bool Suppressed(Player* member) { return member->HasAura(SPELL_PP_PAIN_SUPPRESSION); }

Player* PainProtector(PpState const& st, Player* sharer, std::vector<Player*> const& members)
{
    if (Suppressed(sharer))
        return nullptr;

    Player* best = nullptr;
    for (Player* priest : members)
    {
        if (priest == sharer || priest->getClass() != CLASS_PRIEST ||
            !FreeCaster(st, priest, sharer, SUPPRESS_RANGE) || !ReadySuppression(priest))
            continue;

        auto const rank = [sharer](Player* player)
        { return std::make_tuple(player->GetExactDist(sharer), player->GetGUID()); };
        if (!best || rank(priest) < rank(best))
            best = priest;
    }

    return best;
}

bool TauntUsable(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    char const* taunt = nullptr;
    switch (member->getClass())
    {
        case CLASS_PALADIN:
            taunt = "hand of reckoning";
            break;
        case CLASS_DEATH_KNIGHT:
            taunt = "dark command";
            break;
        case CLASS_DRUID:
            taunt = "growl";
            break;
        case CLASS_WARRIOR:
            taunt = "taunt";
            break;
        default:
            break;
    }

    uint32 const spellId =
        memberAI && taunt ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", taunt)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !member->GetSpellHistory()->HasCooldown(spellId) &&
           info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

uint8 Stacks(PpState const& st, Player* member)
{
    auto const itr = st.mutated.find(member->GetGUID());
    return itr != st.mutated.end() ? itr->second : 0;
}

bool CanTaunt(Player* member, Creature* boss)
{
    return IsDutyBot(member) && !RiddenAbomination(member) && member->GetExactDist(boss) <= TAUNT_RANGE &&
           member->IsWithinLOSInMap(boss) && TauntUsable(member);
}

uint8 PhysicalCutPct(uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info)
        return 0;

    int32 cut = 0;
    for (SpellEffectInfo const& effect : info->Effects)
        if (effect.ApplyAuraName == SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN &&
            (effect.MiscValue & SPELL_SCHOOL_MASK_NORMAL))
            cut -= effect.CalcValue();

    return static_cast<uint8>(std::clamp(cut, 0, 100));
}

float ShareHealthLeftPct(Player* member, Creature* boss, uint8 cutPct, Player* noter)
{
    float const swing =
        (boss->GetFloatValue(UNIT_FIELD_MINDAMAGE) + boss->GetFloatValue(UNIT_FIELD_MAXDAMAGE)) / 2.0f;
    uint32 const armored =
        Unit::CalcArmorReducedDamage(boss, member, static_cast<uint32>(swing), nullptr, 0, BASE_ATTACK);
    float const taken =
        member->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_NORMAL);
    float const perSwing = armored * taken * (100 - cutPct) / 100.0f;
    uint32 const attackMs = std::max<uint32>(boss->GetAttackTime(BASE_ATTACK), 500);
    float const swings = std::ceil(static_cast<float>(SHARE_WINDOW_MS) / attackMs);
    float const left = static_cast<float>(member->GetHealth()) - swings * perSwing;
    float const pct = std::max(0.0f, left * 100.0f / std::max<uint32>(member->GetMaxHealth(), 1));
    if (noter == member && RaidObs::Active())
    {
        uint32 const step = static_cast<uint32>(pct) / SHARE_HEALTH_STEP * SHARE_HEALTH_STEP;
        NoteDerived(member, "pp.sharehp", std::to_string(step));
    }

    return pct;
}

bool CanShare(Player* member, PpState const& st, Creature* boss, int32 nextMs, Player* noter,
              std::vector<Player*> const& members)
{
    if (!GET_PLAYERBOT_AI(member) || !IsTauntDps(member) || member->GetHealthPct() < SHARER_MIN_HEALTH_PCT ||
        Stacks(st, member) > SHARER_MAX_STACKS || IsCarrier(st, member))
        return false;

    if (Handed(member) || HandProtector(st, member, members))
        return true;

    bool const running = RunningTankDefensive(member, true, 0) != nullptr;
    uint32 const button = running ? 0 : ReadyTankDefensiveSpell(member, true, 0, 0);
    uint32 const own = running || nextMs <= SWAP_LEAD_MS ? 0 : PhysicalCutPct(button);
    bool const painDue = nextMs > SWAP_LEAD_MS && PainProtector(st, member, members);
    uint32 const pain = painDue ? PhysicalCutPct(SPELL_PP_PAIN_SUPPRESSION) : 0;
    uint8 const cut = static_cast<uint8>(100 - (100 - own) * (100 - pain) / 100);
    return ShareHealthLeftPct(member, boss, cut, noter) >= RAID_DEFENSIVE_FLOOR_PCT;
}

bool HoldDue(PpState const& st, Player* holder, Creature* boss)
{
    uint8 const held = Stacks(st, holder);
    if (held >= st.holderStart + HOLD_APPLICATIONS)
        return true;

    return held >= STACK_CEILING && held > st.holderStart &&
           boss->GetDiminishing(DIMINISHING_TAUNT) < DIMINISHING_LEVEL_3;
}

bool TauntPending(Creature* boss, Unit* victim)
{
    Unit::AuraEffectList const& taunts = boss->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);
    return std::any_of(taunts.begin(), taunts.end(), [victim](AuraEffect const* effect)
                       { return effect->GetCasterGUID() != victim->GetGUID(); });
}

Player* SwapTaunter(PpState const& st, Player* bot, Creature* boss, char const*& kind)
{
    kind = nullptr;
    Unit* victim = boss->GetVictim();
    if (!victim || st.passive || TauntPending(boss, victim) ||
        boss->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_TAUNT_IMMUNE)
        return nullptr;

    std::vector<Player*> const members = MembersOnMap(bot);
    Player* holder = victim->ToPlayer();
    int32 const nextMs = st.sinceAppMs < 0 ? PLAGUE_PERIOD_MS : PLAGUE_PERIOD_MS - st.sinceAppMs;
    auto const tankPick = [&](uint8 below) -> Player*
    {
        Player* pick = nullptr;
        for (Player* member : members)
        {
            if (member == holder || !IsTankPlayer(member) || !CanTaunt(member, boss) || Stacks(st, member) >= below)
                continue;

            auto const rank = [&st](Player* player)
            {
                return std::make_tuple(player->GetGUID() == st.driver.Get(), Stacks(st, player),
                                       !PlayerbotAI::IsMainTank(player), player->GetGUID());
            };
            if (!pick || rank(member) < rank(pick))
                pick = member;
        }

        return pick;
    };

    if (!holder || !IsTankPlayer(holder))
    {
        bool const share = holder && st.phase == 3 && IsRaidDpsBot(holder);
        if (share && Stacks(st, holder) > st.holderStart)
        {
            kind = "back";
            return tankPick(255);
        }

        if (share && st.sinceAppMs >= 0 && nextMs <= SHARE_LEAD_MS + SWAP_LEAD_MS)
            return nullptr;

        kind = "pickup";
        if (Player* tank = tankPick(255))
            return tank;

        bool const tankAlive =
            std::any_of(members.begin(), members.end(), [](Player* member) { return IsTankPlayer(member); });
        if (tankAlive || (holder && IsDutyBot(holder) && IsTauntDps(holder)))
            return nullptr;

        Player* guard = nullptr;
        for (Player* member : members)
        {
            if (member == holder || !IsTauntDps(member) || !CanTaunt(member, boss))
                continue;

            auto const rank = [&st](Player* player)
            {
                return std::make_tuple(player->GetGUID() == st.driver.Get(), player->getClass() != CLASS_DEATH_KNIGHT,
                                       -player->GetHealthPct(), player->GetGUID());
            };
            if (!guard || rank(member) < rank(guard))
                guard = member;
        }

        return guard;
    }

    if (st.phase != 3 || st.sinceAppMs < 0 || !HoldDue(st, holder, boss) || nextMs > SHARE_LEAD_MS)
        return nullptr;

    uint8 const held = Stacks(st, holder);
    Player* tank = tankPick(held);
    uint8 const tankStacks = tank ? Stacks(st, tank) : held;
    Player* sharer = nullptr;
    for (Player* member : members)
    {
        if (member == holder || IsTankPlayer(member) || Stacks(st, member) >= tankStacks ||
            !CanShare(member, st, boss, nextMs, bot, members) || !CanTaunt(member, boss))
            continue;

        auto const rank = [&st](Player* player) { return std::make_tuple(Stacks(st, player), player->GetGUID()); };
        if (!sharer || rank(member) < rank(sharer))
            sharer = member;
    }

    if (sharer)
    {
        kind = "share";
        return sharer;
    }

    if (tank && nextMs <= SWAP_LEAD_MS)
    {
        kind = "take";
        return tank;
    }

    return nullptr;
}
}

void UpdateHolder(PpState& st, Creature* boss, uint32 now)
{
    Unit* victim = boss->GetVictim();
    ObjectGuid const guid = victim && victim->IsPlayer() ? victim->GetGUID() : ObjectGuid::Empty;
    if (!guid.IsEmpty() && IsTankPlayer(victim->ToPlayer()))
        st.lastTank = guid;

    if (guid == st.holder)
        return;

    st.holder = guid;
    auto const stacks = st.mutated.find(guid);
    st.holderStart = stacks != st.mutated.end() ? stacks->second : 0;
    st.holderSinceMs = now;
}

void UpdateWaiter(PpState& st, std::vector<Player*> const& members)
{
    ObjectGuid waiter;
    if (st.phase == 3 && (st.passive || st.holder.IsEmpty()))
        for (Player* member : members)
            if (member->GetGUID() == st.lastTank && member->IsAlive() && !RiddenAbomination(member))
                waiter = member->GetGUID();

    st.waiter = waiter;
}

bool IsPpSwapTaunter(PlayerbotAI* botAI, uint32& defensive, bool& taunt)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    defensive = 0;
    taunt = false;
    if (!st || !IsDutyBot(bot))
        return false;

    if (!IsTankPlayer(bot) && !IsTauntDps(bot))
        return false;

    char const* kind = nullptr;
    bool const elected = SwapTaunter(*st, bot, boss, kind) == bot;
    NoteDerived(bot, "pp.swap", elected ? kind : "none");
    if (!elected)
        return false;

    taunt = true;
    if (std::string(kind) != "share")
        return true;

    bool const handed = Handed(bot);
    bool const handDue = !handed && HandProtector(*st, bot, MembersOnMap(bot));
    if (!handed && !handDue && !RunningTankDefensive(bot, true, 0))
        defensive = NextPhysicalDefensive(botAI, bot, "pp.sharedefensive", 0);

    taunt = !handDue && st->sinceAppMs >= 0 && PLAGUE_PERIOD_MS - st->sinceAppMs <= SWAP_LEAD_MS;
    return true;
}

Player* GetPpHandTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || st->phase != 3 || !IsDutyBot(bot) || bot->getClass() != CLASS_PALADIN)
        return nullptr;

    char const* kind = nullptr;
    Player* sharer = SwapTaunter(*st, bot, boss, kind);
    if (!sharer || !kind || std::string(kind) != "share" || Handed(sharer))
        return nullptr;

    return HandProtector(*st, sharer, MembersOnMap(bot)) == bot ? sharer : nullptr;
}

Player* GetPpPainTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || st->phase != 3 || !IsDutyBot(bot) || bot->getClass() != CLASS_PRIEST)
        return nullptr;

    char const* kind = nullptr;
    Player* sharer = SwapTaunter(*st, bot, boss, kind);
    if (!sharer || !kind || std::string(kind) != "share" || Handed(sharer))
        return nullptr;

    std::vector<Player*> const members = MembersOnMap(bot);
    if (HandProtector(*st, sharer, members))
        return nullptr;

    return PainProtector(*st, sharer, members) == bot ? sharer : nullptr;
}

uint32 GetPpTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || !IsTankPlayer(bot) || RiddenAbomination(bot))
        return 0;

    uint32 const now = getMSTime();
    uint32 const since = std::max(st->holderSinceMs, st->phase3Ms);
    bool const low = bot->GetHealthPct() < PP_TANK_DEFENSIVE_PCT;
    bool const hold =
        st->phase == 3 && st->phase3Ms && IsHolder(bot, *st) && getMSTimeDiff(since, now) < HOLD_DEFENSIVE_MS;
    if (!low && !hold)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, !low);
}

bool IsPpTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsPpLive(botAI) && botAI->GetBot()->GetHealthPct() >= PP_TANK_LAST_RESORT_PCT;
}

void CallHumanTank(PpState& st, Player* sender, Creature* boss, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !IsTankPlayer(holder))
        return;

    if (!IsDutyBot(holder))
    {
        uint32 const since = std::max(st.holderSinceMs, st.phase3Ms);
        bool const hold = st.phase == 3 && st.phase3Ms && getMSTimeDiff(since, now) < HOLD_DEFENSIVE_MS;
        bool const low = holder->GetHealthPct() < PP_TANK_DEFENSIVE_PCT;
        if (!hold && !low)
            return;

        uint32 const spellId = ReadyTankDefensiveSpell(holder, true, 0, 0);
        if (spellId)
            CallHumanTankDefensive(sender, holder, spellId, 0, low ? "you are low" : "Mutated Strength hits hard",
                                   "pp.humancall");
        return;
    }

    char const* kind = nullptr;
    if (st.phase != 3 || st.sinceAppMs < 0 || PLAGUE_PERIOD_MS - st.sinceAppMs > SWAP_LEAD_MS ||
        !HoldDue(st, holder, boss) || SwapTaunter(st, sender, boss, kind))
        return;

    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || member == holder || !IsTankPlayer(member) || Stacks(st, member) >= Stacks(st, holder))
            continue;

        uint32 taunt = 0;
        switch (member->getClass())
        {
            case CLASS_PALADIN:
                taunt = SPELL_TAUNT_PALADIN;
                break;
            case CLASS_DEATH_KNIGHT:
                taunt = SPELL_TAUNT_DK;
                break;
            case CLASS_DRUID:
                taunt = SPELL_TAUNT_DRUID;
                break;
            case CLASS_WARRIOR:
                taunt = SPELL_TAUNT_WARRIOR;
                break;
            default:
                break;
        }

        if (taunt && member->HasSpell(taunt) && !member->GetSpellHistory()->HasCooldown(taunt))
        {
            CallHumanTankDefensive(sender, member, taunt, static_cast<uint32>(PLAGUE_PERIOD_MS - st.sinceAppMs),
                                   "take him before the next Mutated Plague", "pp.humancall");
            return;
        }
    }
}
}
