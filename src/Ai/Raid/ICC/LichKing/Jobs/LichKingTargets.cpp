/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingTargets.h"

#include <functional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "LichKingHelp.h"
#include "LichKingRedirects.h"
#include "LichKingSight.h"
#include "LichKingSpirits.h"
#include "LichKingStands.h"
#include "LichKingState.h"
#include "LichKingTanks.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float VILE_SHOOT_RANGE = 20.0f;
constexpr int SIPHONERS_BEFORE_HIM = 12;
constexpr float SIPHONER_LOW_PCT = 10.0f;
constexpr float WALKBACK_MIN = 2.0f;
constexpr float GHOUL_BY_HIM = 15.0f;
constexpr float SPHERE_DUE = 18.0f;
constexpr float SPHERE_DUE_25H = 28.0f;
constexpr float SPHERE_ANY = 1000.0f;

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

struct LatePick
{
    Unit* pick = nullptr;
    char const* rule = nullptr;
};

struct LateTargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, LatePick> picks;
};

bool IsSkullUnit(Unit* unit)
{
    if (!unit)
        return false;

    switch (unit->GetEntry())
    {
        case NPC_THE_LICH_KING:
        case NPC_LK_DRUDGE_GHOUL:
        case NPC_LK_SHAMBLING_HORROR:
        case NPC_LK_RAGING_SPIRIT:
        case NPC_LK_ICE_SPHERE:
        case NPC_LK_VALKYR:
        case NPC_LK_VILE_SPIRIT:
        case NPC_LK_WICKED_SPIRIT:
        case NPC_LK_SPIRIT_WARDEN:
            return true;
        default:
            return false;
    }
}

template <typename Info>
Info const* Lowest(std::vector<Info> const& list, std::function<bool(Info const&)> const& wanted)
{
    Info const* best = nullptr;
    for (Info const& info : list)
        if (wanted(info) && (!best || info.healthPct < best->healthPct))
            best = &info;

    return best;
}

Unit* OwedShambling(Player* bot, LkState const& st, char const*& rule)
{
    ShamblingWork const work = ShamblingsFor(st, bot);
    AddInfo const* rising = RisingShambling(st, bot, getMSTime());
    Unit* loose = work.loose ? FoeOf(bot, work.loose->guid) : nullptr;
    if (loose && (!work.own || bot->IsWithinMeleeRange(loose)))
    {
        rule = "loose";
        return loose;
    }

    if (Unit* unit = rising ? FoeOf(bot, rising->guid) : nullptr)
    {
        rule = "emerge";
        return unit;
    }

    Unit* own = work.own ? FoeOf(bot, work.own->guid) : nullptr;
    rule = own ? "leftover" : rule;
    return own;
}

Unit* WinterPick(Player* bot, LkState const& st, Creature* boss, char const*& rule)
{
    rule = "winter";
    bool const ranged = IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot);
    auto const inReach = [&](Position const& pos) { return !ranged || bot->GetExactDist2d(pos) <= RANGED_REACH; };

    if (IsSpiritTank(st, bot->GetGUID()))
    {
        ObjectGuid const own = bot->GetGUID();
        bool const shamblings = own == ShamblingTank(st);
        if (Unit* unit = shamblings ? OwedShambling(bot, st, rule) : nullptr)
            return unit;

        auto const mine = [&](SpiritInfo const& spirit)
        {
            auto const itr = st.spiritTank.find(spirit.guid);
            return spirit.inCombat && itr != st.spiritTank.end() && itr->second == own;
        };

        SpiritInfo const* onMe =
            Lowest<SpiritInfo>(st.spirits, [&](SpiritInfo const& s) { return mine(s) && s.victim == own; });
        SpiritInfo const* any = onMe ? onMe : Lowest<SpiritInfo>(st.spirits, mine);
        if (any)
            if (Unit* unit = FoeOf(bot, any->guid))
            {
                rule = "spirit";
                return unit;
            }

        AddInfo const* ghoul =
            shamblings ? Lowest<AddInfo>(st.adds, [](AddInfo const& a)
                                         { return a.entry == NPC_LK_DRUDGE_GHOUL && a.inCombat; })
                       : nullptr;
        if (Unit* unit = ghoul ? FoeOf(bot, ghoul->guid) : nullptr)
        {
            rule = "leftover";
            return unit;
        }

        return nullptr;
    }

    if (!IsRaidDpsBot(bot))
        return nullptr;

    if (!st.quake && boss->HasReactState(REACT_PASSIVE) && !IccBossHasRemorselessWinter(boss) &&
        boss->GetExactDist2d(LK_CENTER) > WALKBACK_MIN && InReach(bot, boss))
    {
        rule = "walkback";
        return boss;
    }

    if (Unit* unit = RedirectPick(st, bot))
    {
        rule = "redirect";
        return unit;
    }

    LkBotState const* bs = BotOf(st, bot);
    auto const braked = [&](ObjectGuid const& guid) { return bs && bs->brakedAdds.count(guid); };
    auto const take = [&](ObjectGuid const& guid, char const* as) -> Unit*
    {
        Unit* unit = guid ? FoeOf(bot, guid) : nullptr;
        rule = unit ? as : rule;
        return unit;
    };
    auto const sphere = [&](float within) -> Unit*
    {
        SphereInfo const* nearest = nullptr;
        for (SphereInfo const& info : st.spheres)
            if (info.inCombat && info.toVictim <= within && inReach(info.pos) &&
                (!nearest || info.toVictim < nearest->toVictim) && InSight(bot, bot->GetPosition(), info.pos))
                nearest = &info;

        return nearest ? take(nearest->guid, "sphere") : nullptr;
    };
    auto const shambling = [&]() -> Unit*
    {
        AddInfo const* add = Lowest<AddInfo>(
            st.adds, [&](AddInfo const& a) { return KillableShambling(a) && inReach(a.pos) && !braked(a.guid); });
        return add ? take(add->guid, "leftover") : nullptr;
    };
    auto const spirit = [&]() -> Unit*
    {
        SpiritInfo const* info = Lowest<SpiritInfo>(
            st.spirits, [&](SpiritInfo const& s) { return s.inCombat && inReach(s.pos) && !braked(s.guid); });
        return info ? take(info->guid, "spirit") : nullptr;
    };
    auto const ghoul = [&]() -> Unit*
    {
        AddInfo const* add = Lowest<AddInfo>(st.adds, [&](AddInfo const& a)
                                             { return a.entry == NPC_LK_DRUDGE_GHOUL && a.inCombat && inReach(a.pos); });
        return add ? take(add->guid, "leftover") : nullptr;
    };

    if (!ranged)
    {
        SpiritInfo const* heldSpirit = HeldSpirit(st, bot);
        AddInfo const* heldAdd = HeldLeftover(st, bot);
        for (auto const& held : {std::make_pair(heldSpirit ? heldSpirit->guid : ObjectGuid::Empty, "spirit"),
                                 std::make_pair(heldAdd ? heldAdd->guid : ObjectGuid::Empty, "leftover")})
        {
            if (held.first && braked(held.first))
            {
                rule = "spiritbrake";
                return nullptr;
            }

            if (Unit* unit = take(held.first, held.second))
                return unit;
        }
    }

    bool const walkIn = st.quake && !st.quakeSecond;
    bool const shamblingFirst = ranged && st.phase == IccLichKingPhaseId::Winter1 && !IsSphereGuard(st, bot);
    float const sphereDue = st.heroic && boss->GetMap()->Is25ManRaid() ? SPHERE_DUE_25H : SPHERE_DUE;
    if (ranged)
        if (Unit* unit = sphere(shamblingFirst && !walkIn ? sphereDue : SPHERE_ANY))
            return unit;

    if (shamblingFirst)
        if (Unit* unit = shambling())
            return unit;

    if (Unit* unit = spirit())
        return unit;

    if (Unit* unit = shambling())
        return unit;

    if (Unit* unit = ghoul())
        return unit;

    if (shamblingFirst)
        if (Unit* unit = sphere(SPHERE_ANY))
            return unit;

    if (bs && !bs->brakedAdds.empty())
        rule = "spiritbrake";

    return nullptr;
}

Unit* PhaseOnePick(Player* bot, LkState const& st, Creature* boss, char const*& rule)
{
    rule = "boss";
    if (bot->GetGUID() == st.freeTank)
    {
        ObjectGuid const own = bot->GetGUID();
        AddInfo const* loose = nullptr;
        AddInfo const* looseShambling = nullptr;
        auto const nearer = [&](AddInfo const& add, AddInfo const* than)
        { return !than || bot->GetExactDist2d(add.pos) < bot->GetExactDist2d(than->pos); };

        for (AddInfo const& add : st.adds)
        {
            if (!add.emerged || !add.inCombat || add.victim == own ||
                (st.ghoulTank && add.entry == NPC_LK_DRUDGE_GHOUL))
                continue;

            if (nearer(add, loose))
                loose = &add;

            if (add.entry == NPC_LK_SHAMBLING_HORROR && nearer(add, looseShambling))
                looseShambling = &add;
        }

        AddInfo const* ownShambling = Lowest<AddInfo>(
            st.adds, [&](AddInfo const& a)
            { return a.entry == NPC_LK_SHAMBLING_HORROR && a.inCombat && a.victim == own; });

        AddInfo const* fresh =
            ownShambling && ownShambling->firm
                ? Lowest<AddInfo>(st.adds, [&](AddInfo const& a) { return IsFreshShambling(st, own, a); })
                : nullptr;

        AddInfo const* rising = RisingShambling(st, bot, getMSTime());
        AddInfo const* pick = rising         ? rising
                              : fresh        ? fresh
                              : ownShambling ? ownShambling
                              : looseShambling ? looseShambling
                                               : loose;
        if (!pick)
            pick = Lowest<AddInfo>(st.adds, [&](AddInfo const& a) { return a.inCombat && a.victim == own; });

        if (pick)
            if (Unit* unit = FoeOf(bot, pick->guid))
            {
                rule = pick == rising ? "emerge" : pick->victim == own ? "add" : "loose";
                return unit;
            }
    }
    else if (bot->GetGUID() != st.holder && IsRaidDpsBot(bot))
    {
        if (bot->GetGUID() == st.ghoulTank)
        {
            AddInfo const* loose = nullptr;
            for (AddInfo const& add : st.adds)
                if (add.entry == NPC_LK_DRUDGE_GHOUL && add.emerged && add.inCombat &&
                    add.victim != bot->GetGUID() && add.pos.GetExactDist2d(*boss) <= GHOUL_BY_HIM &&
                    (!loose || bot->GetExactDist2d(add.pos) < bot->GetExactDist2d(loose->pos)))
                    loose = &add;

            if (Unit* unit = loose ? FoeOf(bot, loose->guid) : nullptr)
            {
                rule = "loose";
                return unit;
            }
        }

        LkBotState const* bs = BotOf(st, bot);
        if (Unit* weak = HelpTarget(st, bs, bot))
        {
            rule = "help";
            return weak;
        }

        auto const braked = [&](AddInfo const& a) { return bs && bs->brakedAdds.count(a.guid); };
        if (st.heroic && PlayerbotAI::IsMelee(bot))
            if (AddInfo const* add = Lowest<AddInfo>(
                    st.adds, [&](AddInfo const& a) { return a.frenzied && a.inCombat && !braked(a); }))
                if (Unit* unit = FoeOf(bot, add->guid))
                {
                    rule = "frenzy";
                    return unit;
                }
    }

    return boss;
}

Unit* LatePhasePick(Player* bot, LkState const& st, Creature* boss, char const*& rule)
{
    rule = "boss";
    ObjectGuid const own = bot->GetGUID();
    if (own == st.holder)
        return boss;

    if (own == st.freeTank)
    {
        if (Unit* unit = st.phase == IccLichKingPhaseId::Two ? OwedShambling(bot, st, rule) : nullptr)
            return unit;

        SpiritInfo const* loose = nullptr;
        for (SpiritInfo const& spirit : st.spirits)
            if (spirit.inCombat && !spirit.passive && spirit.victim != own &&
                (!loose || bot->GetExactDist2d(spirit.pos) < bot->GetExactDist2d(loose->pos)))
                loose = &spirit;

        SpiritInfo const* pick =
            loose ? loose
                  : Lowest<SpiritInfo>(st.spirits, [&](SpiritInfo const& s) { return s.inCombat && s.victim == own; });
        if (pick)
            if (Unit* unit = FoeOf(bot, pick->guid))
            {
                rule = "spirit";
                return unit;
            }

        return boss;
    }

    if (!IsRaidDpsBot(bot))
        return boss;

    bool const ranged = PlayerbotAI::IsRanged(bot);
    if (ranged)
    {
        SphereInfo const* nearest = nullptr;
        for (SphereInfo const& sphere : st.spheres)
            if (sphere.inCombat && (!nearest || sphere.toVictim < nearest->toVictim))
                nearest = &sphere;

        if (nearest)
            if (Unit* unit = FoeOf(bot, nearest->guid))
            {
                rule = "sphere";
                return unit;
            }
    }

    LkBotState const* bs = BotOf(st, bot);
    Player* away = ranged                      ? nullptr
                   : IsAside(st, getMSTime()) ? PlayerOf(bot, st.freeTank)
                   : IsLkSoaking(st, bot)     ? LkReaperTaker(st, bot)
                                              : nullptr;
    if (AddInfo const* add = Lowest<AddInfo>(
            st.adds, [&](AddInfo const& a)
            {
                return a.entry == NPC_LK_SHAMBLING_HORROR && a.inCombat && !(bs && bs->brakedAdds.count(a.guid)) &&
                       !(away && a.victim == away->GetGUID()) &&
                       (!ranged || bot->GetExactDist2d(a.pos) <= RANGED_REACH);
            }))
        if (Unit* unit = FoeOf(bot, add->guid))
        {
            rule = "leftover";
            return unit;
        }

    if (SpiritInfo const* spirit = Lowest<SpiritInfo>(
            st.spirits, [&](SpiritInfo const& s)
            {
                return s.inCombat && !(bs && bs->brakedAdds.count(s.guid)) &&
                       !(away && s.victim == away->GetGUID()) &&
                       (!ranged || bot->GetExactDist2d(s.pos) <= RANGED_REACH);
            }))
        if (Unit* unit = FoeOf(bot, spirit->guid))
        {
            rule = "spirit";
            return unit;
        }

    return boss;
}

Unit* ResolveTarget(PlayerbotAI* botAI, LkState const& st, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const healer = IsLkHealer(bot);
    if (!healer && !IsLkTankPlayer(bot) && !IsRaidDpsBot(bot))
        return nullptr;

    bool const braked = BrakedOnBoss(st, bot);
    LkBotState const* bs = BotOf(st, bot);
    if (Unit* skull = healer ? nullptr : GetRaidHumanSkull(botAI, &IsSkullUnit))
        if (skull == boss ? !braked : !(bs && bs->brakedAdds.count(skull->GetGUID())))
        {
            if (RaidObs::Active())
                NoteDerived(bot, "lk.target", Tag("skull", skull));

            return skull;
        }

    if (st.phase == IccLichKingPhaseId::Outro)
    {
        bool const open = boss->IsLevitating() && bot->IsValidAttackTarget(boss);
        if (RaidObs::Active())
            NoteDerived(bot, "lk.target", open ? Tag("outro", boss) : std::string("outro"));

        return open ? boss : nullptr;
    }

    char const* lateRule = nullptr;
    Unit* late = GetLkLateTarget(botAI, lateRule);
    if (late || IccLichKingInFrostmourne(bot))
    {
        if (RaidObs::Active())
            NoteDerived(bot, "lk.target", late ? Tag(lateRule ? lateRule : "late", late) : std::string("frostmourne"));

        return late;
    }

    if (bot->GetVehicle() || HarvestStunned(bot))
    {
        NoteDerived(bot, "lk.target", "held");
        return nullptr;
    }

    char const* rule = "none";
    Unit* pick = nullptr;
    if (IsWinter(st.phase))
        pick = WinterPick(bot, st, boss, rule);
    else if (st.phase == IccLichKingPhaseId::One)
        pick = PhaseOnePick(bot, st, boss, rule);
    else if (st.phase == IccLichKingPhaseId::Two || st.phase == IccLichKingPhaseId::Three)
        pick = LatePhasePick(bot, st, boss, rule);

    if (pick == boss && (!boss->IsInCombat() || !bot->IsValidAttackTarget(boss)))
        pick = nullptr;

    if (pick == boss && braked)
    {
        NoteDerived(bot, "lk.target", st.infestStop.Get() && IsRaidDpsBot(bot) ? "infeststop" : "brake");
        return nullptr;
    }

    if (RaidObs::Active())
        NoteDerived(bot, "lk.target", pick ? Tag(rule, pick) : std::string(rule));

    return pick;
}

Unit* Pickable(Player* bot, Creature* unit)
{
    return unit && unit->IsAlive() && unit->IsInCombat() && !unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
                   bot->IsValidAttackTarget(unit)
               ? unit
               : nullptr;
}

Unit* Resolve(PlayerbotAI* botAI, LateState const& st, Creature* boss, char const*& rule)
{
    Player* bot = botAI->GetBot();
    LateBot const* bs = BotOf(st, bot);
    bool const dps = IsRaidDpsBot(bot);
    if (!bs || (!dps && !IsLkTankPlayer(bot)) || !bot->IsAlive() || bot->GetVehicle() || HarvestStunned(bot, boss))
        return nullptr;

    bool const ranged = PlayerbotAI::IsRanged(bot);
    if (InFrostmourne(bot))
    {
        if (!IsHeroic(bot))
        {
            Unit* warden = Pickable(bot, CreatureOf(bot, st.warden));
            if (warden)
                rule = "warden";

            return warden;
        }

        if (!dps || !ranged)
            return nullptr;

        Player* leader = PlayerOf(bot, st.leader);
        Position const from = leader ? leader->GetPosition() : bot->GetPosition();
        Unit* best = nullptr;
        float bestDistance = 0.0f;
        for (LateSpiritInfo const& spirit : st.wicked)
        {
            if (!spirit.woken)
                continue;

            float const distance = from.GetExactDist2d(spirit.pos);
            if (best && distance >= bestDistance)
                continue;

            Unit* unit = Pickable(bot, CreatureOf(bot, spirit.guid));
            if (unit && bot->IsWithinCombatRange(unit, RANGED_REACH))
            {
                best = unit;
                bestDistance = distance;
            }
        }

        if (best)
            rule = "wicked";

        return best;
    }

    if (bs->phase == IccLichKingPhaseId::Two)
    {
        if (Unit* valkyr = Pickable(bot, FocusFor(st, bot)))
            if (InReach(bot, valkyr) || (bs->chase == valkyr->GetGUID() && (!ranged || bs->ledge)))
            {
                rule = "valkyr";
                return valkyr;
            }

        if (Unit* valkyr = Pickable(bot, EarlyFor(st, bot)); valkyr && InReach(bot, valkyr))
        {
            rule = "early";
            return valkyr;
        }

        if (!dps || !ranged || !IsHeroic(bot) || st.push)
            return nullptr;

        bool const crowded = std::count_if(st.valkyrs.begin(), st.valkyrs.end(), [](ValkyrInfo const& info)
                                           { return info.siphoner; }) > SIPHONERS_BEFORE_HIM;
        Unit* best = nullptr;
        for (ValkyrInfo const& info : st.valkyrs)
        {
            if (!info.siphoner || (!crowded && info.healthPct >= SIPHONER_LOW_PCT) ||
                (best && info.healthPct >= best->GetHealthPct()))
                continue;

            if (Unit* unit = Pickable(bot, CreatureOf(bot, info.guid)))
                best = unit;
        }

        if (best)
            rule = "siphon";

        return best;
    }

    if (bs->phase != IccLichKingPhaseId::Three || !dps || !ranged || !st.stackValid)
        return nullptr;

    Unit* best = nullptr;
    float bestDistance = 0.0f;
    for (LateSpiritInfo const& vile : st.viles)
    {
        float const distance = st.stackCentre.GetExactDist2d(vile.pos);
        if (!vile.woken || distance > VILE_SHOOT_RANGE || (best && distance >= bestDistance))
            continue;

        if (Unit* unit = Pickable(bot, CreatureOf(bot, vile.guid)))
        {
            best = unit;
            bestDistance = distance;
        }
    }

    if (best)
        rule = "vile";

    return best;
}
}

Unit* GetLkTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    LkState const* st = LiveStateOf(botAI, &boss);
    if (!st)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.picks.clear();
    }

    auto const cached = memo.picks.find(bot->GetGUID());
    if (cached != memo.picks.end())
        return cached->second;

    Unit* pick = ResolveTarget(botAI, *st, boss);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

bool IsLkTargetHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if ((!IsLkTankPlayer(bot) && !IsRaidDpsBot(bot)) || !IsLkLive(botAI))
        return false;

    if (bot->GetVehicle() || HarvestStunned(bot) || IsLkLateTargetHeld(botAI))
        return true;

    return (IsLkBraked(botAI) || IsLkAddBraked(botAI)) && !GetLkTarget(botAI);
}

bool IsLkAddDotHeld(PlayerbotAI* botAI) { return !IsLkTankPlayer(botAI->GetBot()) && IsLkLive(botAI); }

bool IsLkHealerTargetHeld(PlayerbotAI* botAI) { return IsLkHealer(botAI->GetBot()) && IsLkLive(botAI); }

bool IsLkArmyHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && (st->phase == IccLichKingPhaseId::One || IsWinter(st->phase));
}

bool IsLkChannelHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->phase == IccLichKingPhaseId::One;
}

Unit* GetLkLateTarget(PlayerbotAI* botAI, char const*& rule)
{
    rule = nullptr;
    Creature* boss = nullptr;
    LateState const* st = LiveLateStateOf(botAI, &boss);
    if (!st)
        return nullptr;

    thread_local LateTargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.picks.clear();
    }

    auto cached = memo.picks.find(bot->GetGUID());
    if (cached == memo.picks.end())
    {
        LatePick fresh;
        fresh.pick = Resolve(botAI, *st, boss, fresh.rule);
        cached = memo.picks.emplace(bot->GetGUID(), fresh).first;
    }

    rule = cached->second.rule;
    return cached->second.pick;
}

bool IsLkLateTargetHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if ((!IsLkTankPlayer(bot) && !IsRaidDpsBot(bot)) || !InFrostmourne(bot) || !LiveLateStateOf(botAI))
        return false;

    char const* rule = nullptr;
    return !GetLkLateTarget(botAI, rule);
}
}
