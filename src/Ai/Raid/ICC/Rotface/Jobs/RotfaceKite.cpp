/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceKite.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_map>
#include <unordered_set>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "PaladinHelper.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RotfaceCarriers.h"
#include "RotfaceHazards.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccRotface
{
namespace
{
constexpr float KITE_GO = 15.0f;
constexpr float KITE_MIN_LEAD = 16.0f;
constexpr float KITE_OFF_RING = 3.0f;
constexpr int8 KITE_LEG_STEPS[] = {2, 3, 1, 4};
constexpr int8 WADE_LEG_STEPS[] = {4, 3, 2, 1};
static_assert(std::size(KITE_LEG_STEPS) == std::size(WADE_LEG_STEPS), "both leg orders walk the same steps");
constexpr float KITE_FLOOD_CLEARANCE = RF_FLOOD_RADIUS + 3.0f;
constexpr float KITE_STICKY_CLEARANCE = RF_STICKY_RADIUS + 2.5f;
constexpr float TAUNT_RANGE = 30.0f;
constexpr float FREEDOM_OOZE_NEAR = 20.0f;
constexpr float FREEDOM_RANGE = 30.0f;
constexpr float FREER_WALK_REACHES[] = {25.0f, 28.0f};
constexpr int32 NEAR_ROOT_SLOW_PCT = 50;
constexpr uint64 FREEDOM_MECHANICS = (1ULL << MECHANIC_SNARE) | (1ULL << MECHANIC_ROOT);
constexpr uint32 SPELL_RF_HAND_OF_FREEDOM = 1044;
constexpr uint32 SPELL_RF_EVERY_MAN_FOR_HIMSELF = 59752;
constexpr uint32 SPELL_RF_ESCAPE_ARTIST = 20589;
constexpr uint32 SPELL_RF_ANTI_MAGIC_SHELL = 48707;
constexpr float DPS_PICKUP_STANDOFF = 20.0f;
constexpr float DPS_PICKUP_REACH = 25.0f;
constexpr float DPS_MERGE_GO = 9.0f;
constexpr uint32 TAKE_AFTER_MS = 2000;
constexpr float KITE_RUSH_MARGIN = 1.0f;

Position KitePoint(int32 index)
{
    int32 const wrapped = ((index % RF_KITE_POINTS) + RF_KITE_POINTS) % RF_KITE_POINTS;
    return RingPoint(RF_KITE_RADIUS, wrapped * 360.0f / RF_KITE_POINTS);
}

bool CanKiteAsDps(Player* member)
{
    uint8 const cls = member->getClass();
    return IsRaidDpsBot(member) && (cls == CLASS_DEATH_KNIGHT || cls == CLASS_PALADIN);
}

bool Towing(Player* kiter, RfState const& st)
{
    std::vector<Creature*> const oozes = Resolve(kiter, st.bigOozes);
    return std::any_of(oozes.begin(), oozes.end(), [kiter](Creature* ooze) { return ooze->GetVictim() == kiter; });
}

uint8 KiterRank(Player* member)
{
    if (!IsTankPlayer(member))
        return member->getClass() == CLASS_DEATH_KNIGHT ? 3 : 4;

    if (PlayerbotAI::IsAssistTank(member))
        return 0;

    return PlayerbotAI::IsMainTank(member) ? 2 : 1;
}

float KiteGo(Player* kiter, RfState const& st)
{
    if (IsTankPlayer(kiter))
        return KITE_GO;

    for (Creature* little : Resolve(kiter, st.littleOozes))
        if (LittleOozeVictim(little) == kiter)
            return DPS_MERGE_GO;

    return KITE_GO;
}

bool DpsPickupWalk(Player* kiter, Creature* ooze, Position& spot)
{
    float const distance = ooze->GetExactDist2d(kiter);
    if (distance <= DPS_PICKUP_REACH)
        return false;

    float const scale = DPS_PICKUP_STANDOFF / distance;
    spot = Position(ooze->GetPositionX() + (kiter->GetPositionX() - ooze->GetPositionX()) * scale,
                    ooze->GetPositionY() + (kiter->GetPositionY() - ooze->GetPositionY()) * scale,
                    ICC_RF_CENTER.GetPositionZ());
    return spot.GetExactDist2d(ICC_RF_CENTER) <= RF_ROOM_RADIUS;
}

bool KiterFlooded(RfState const& st, Player* kiter)
{
    return std::any_of(st.wet.begin(), st.wet.end(), [kiter](Wet const& wet)
                       { return wet.flooding && wet.at.GetExactDist2d(kiter) < RF_FLOOD_RADIUS + DODGE_TRIGGER; });
}

bool NearRoot(Player* kiter)
{
    if (kiter->HasAuraWithMechanic(1ULL << MECHANIC_ROOT))
        return true;

    int32 const slow = kiter->GetMaxNegativeAuraModifier(
        SPELL_AURA_MOD_DECREASE_SPEED, [](AuraEffect const* effect)
        { return (effect->GetSpellInfo()->GetAllEffectsMechanicMask() & FREEDOM_MECHANICS) != 0; });
    return -slow >= NEAR_ROOT_SLOW_PCT;
}

void KiterBind(RfState const& st, Player* kiter, Creature* ooze, bool& impaired, bool& stuck, bool& wading)
{
    bool const slowed = !kiter->HasAura(SPELL_RF_HAND_OF_FREEDOM) && kiter->HasAuraWithMechanic(FREEDOM_MECHANICS);
    stuck = slowed && NearRoot(kiter);
    impaired = slowed && (stuck || ooze->GetExactDist2d(kiter) <= FREEDOM_OOZE_NEAR);
    wading = kiter->getClass() == CLASS_DEATH_KNIGHT && KiterFlooded(st, kiter);
}

bool CanSelfCast(PlayerbotAI* botAI, Player* bot, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && botAI->CanCastSpell(spellId, bot) && IcecrownHelpers::CanPayFor(bot, info);
}

uint32 SelfFreedom(PlayerbotAI* kiterAI, Player* kiter, bool impaired, bool wading)
{
    if (impaired)
        for (uint32 spellId : {SPELL_RF_HAND_OF_FREEDOM, SPELL_RF_EVERY_MAN_FOR_HIMSELF, SPELL_RF_ESCAPE_ARTIST})
            if (CanSelfCast(kiterAI, kiter, spellId))
                return spellId;

    return wading && CanSelfCast(kiterAI, kiter, SPELL_RF_ANTI_MAGIC_SHELL) ? SPELL_RF_ANTI_MAGIC_SHELL : 0;
}

bool HandOfFreedomReady(Player* paladin)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_RF_HAND_OF_FREEDOM);
    return info && paladin->HasSpell(SPELL_RF_HAND_OF_FREEDOM) &&
           !paladin->GetSpellHistory()->HasCooldown(SPELL_RF_HAND_OF_FREEDOM) &&
           !paladin->HasUnitFlag(UNIT_FLAG_SILENCED) && IcecrownHelpers::CanPayFor(paladin, info);
}

bool ReadyToFree(Player* member, Player* target)
{
    bool const paladinBot = member != target && member->getClass() == CLASS_PALADIN && IsDutyBot(member);
    return paladinBot && member->IsAlive() && !member->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
           !ai::paladin::HasAnyPaladinHandFromCaster(target, member) && HandOfFreedomReady(member);
}

bool CanFree(Player* member, Player* target)
{
    return ReadyToFree(member, target) && member->GetExactDist(target) <= FREEDOM_RANGE &&
           member->IsWithinLOSInMap(target);
}

Player* FreedomPaladin(Player* target, std::vector<Player*> const& members,
                       std::unordered_set<ObjectGuid> const& busy = {})
{
    Player* best = nullptr;
    for (Player* member : members)
        if (!busy.count(member->GetGUID()) && CanFree(member, target) &&
            (!best || member->GetExactDist(target) < best->GetExactDist(target)))
            best = member;

    return best;
}

Player* FreedomWalker(RfState const& st, Player* kiter, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    for (Player* member : members)
        if (!IsTankPlayer(member) && !IsCarrierBot(member, st) && !st.cureWalk.count(member->GetGUID()) &&
            ReadyToFree(member, kiter) &&
            (!best || member->GetExactDist(kiter) < best->GetExactDist(kiter)))
            best = member;

    return best;
}

bool Carrying(Player* member, RfState const& st, Creature* boss)
{
    if (Infected(member, boss))
        return true;

    std::vector<Creature*> const littles = Resolve(member, st.littleOozes);
    return std::any_of(littles.begin(), littles.end(),
                       [member](Creature* little) { return LittleOozeVictim(little) == member; });
}

bool CarrierSlowed(Player* carrier, RfState const& st, Creature* boss)
{
    if (!carrier->IsAlive() || IsKiterBot(carrier, st) || carrier->HasAura(SPELL_RF_HAND_OF_FREEDOM) ||
        !carrier->HasAuraWithMechanic(FREEDOM_MECHANICS) || !Carrying(carrier, st, boss))
        return false;

    bool big = false;
    Creature* target = CarrierTarget(carrier, st, big);
    return target && target->GetExactDist2d(carrier) > RF_MERGE_TOUCH;
}

void UpdateCarrierFreedom(RfState& st, Creature* boss, std::vector<Player*> const& members)
{
    std::unordered_set<ObjectGuid> busy{st.kiter.Get(), st.freer.Get()};
    std::unordered_map<ObjectGuid, ObjectGuid> wanted;
    for (Player* carrier : members)
    {
        if (!CarrierSlowed(carrier, st, boss))
            continue;

        PlayerbotAI* carrierAI = IsDutyBot(carrier) ? GET_PLAYERBOT_AI(carrier) : nullptr;
        if (carrierAI && SelfFreedom(carrierAI, carrier, true, false))
        {
            wanted[carrier->GetGUID()] = carrier->GetGUID();
            continue;
        }

        auto const held = st.carrierFreer.find(carrier->GetGUID());
        auto const kept = held == st.carrierFreer.end()
                              ? members.end()
                              : std::find_if(members.begin(), members.end(),
                                             [&](Player* member) { return member->GetGUID() == held->second; });
        Player* paladin = kept != members.end() && !busy.count((*kept)->GetGUID()) && CanFree(*kept, carrier)
                              ? *kept
                              : FreedomPaladin(carrier, members, busy);
        if (!paladin)
            continue;

        wanted[carrier->GetGUID()] = paladin->GetGUID();
        busy.insert(paladin->GetGUID());
    }

    std::vector<ObjectGuid> released;
    for (auto const& duty : st.carrierFreer)
        if (!wanted.count(duty.first))
            released.push_back(duty.first);

    for (ObjectGuid const& carrier : released)
        st.carrierFreer.erase(carrier);

    for (auto const& [carrier, freer] : wanted)
        st.carrierFreer[carrier] = freer;
}

Player* CarrierToFree(PlayerbotAI* botAI, RfState const& st, Creature* boss, uint32& spellId)
{
    Player* bot = botAI->GetBot();
    for (auto const& [carrierGuid, freerGuid] : st.carrierFreer)
    {
        Player* carrier = freerGuid == bot->GetGUID() ? ObjectAccessor::FindPlayer(carrierGuid) : nullptr;
        if (!carrier || !IccSameInstance(bot, carrier) || !CarrierSlowed(carrier, st, boss))
            continue;

        spellId = carrier == bot ? SelfFreedom(botAI, bot, true, false) : SPELL_RF_HAND_OF_FREEDOM;
        if (spellId && (carrier == bot || botAI->CanCastSpell(spellId, carrier)))
            return carrier;
    }

    return nullptr;
}

bool PlanKiteLeg(Player* kiter, RfState const& st, Creature* ooze, bool wade, Position& spot, int8& dir)
{
    float const step = 360.0f / RF_KITE_POINTS;
    int32 const from = static_cast<int32>(std::lround(BearingDeg(kiter->GetPosition()) / step));
    Position const here = kiter->GetPosition();
    bool const inReach = ooze->GetExactDist2d(here) < RF_RADIATING_RADIUS + 1.0f;
    int8 const* legs = wade ? WADE_LEG_STEPS : KITE_LEG_STEPS;

    for (int8 const way : {st.kiteDir, static_cast<int8>(-st.kiteDir)})
        for (size_t leg = 0; leg < std::size(KITE_LEG_STEPS); ++leg)
        {
            Position const point = KitePoint(from + way * legs[leg]);
            float const lead = ooze->GetExactDist2d(point);
            if (lead < KITE_MIN_LEAD || StickyAt(st, point, KITE_STICKY_CLEARANCE) ||
                (!wade && WetAt(st, point, KITE_FLOOD_CLEARANCE)))
                continue;

            if (inReach ? lead <= ooze->GetExactDist2d(here)
                        : SegmentCrossesCircle(here, point, {ooze->GetPosition(), RF_RADIATING_RADIUS + 1.0f}))
                continue;

            bool const floods = !wade && std::any_of(st.wet.begin(), st.wet.end(),
                                                     [&](Wet const& wet)
                                                     {
                                                         return wet.at.GetExactDist2d(here) >= RF_FLOOD_RADIUS &&
                                                                SegmentCrossesCircle(here, point,
                                                                                     {wet.at, RF_FLOOD_RADIUS});
                                                     });
            if (floods)
                continue;

            spot = point;
            dir = way;
            return true;
        }

    return false;
}
}

Player* ElectTaker(RfState const& st, std::vector<Player*> const& members, uint32 now)
{
    Player* tank = nullptr;
    for (Player* member : members)
    {
        if (!IsTankPlayer(member))
            continue;

        if (tank)
            return nullptr;

        tank = member;
    }

    if (!tank || !IsDutyBot(tank))
        return nullptr;

    if (tank->GetGUID() == st.taker.Get())
        return tank;

    bool const dpsKiter = std::any_of(members.begin(), members.end(),
                                      [](Player* member) { return IsDutyBot(member) && CanKiteAsDps(member); });
    return dpsKiter && getMSTimeDiff(st.tankHeldMs, now) >= TAKE_AFTER_MS ? tank : nullptr;
}

Player* ElectKiter(RfState const& st, std::vector<Player*> const& members)
{
    ObjectGuid const current = st.kiter;
    Player* kept = nullptr;
    Player* best = nullptr;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || member->GetGUID() == st.holder || member->GetGUID() == st.taker.Get() ||
            (!IsTankPlayer(member) && !CanKiteAsDps(member)))
            continue;

        if (member->GetGUID() == current)
            kept = member;

        uint8 const rank = KiterRank(member);
        if (!best || rank < KiterRank(best) || (rank == KiterRank(best) && member->GetGUID() < best->GetGUID()))
            best = member;
    }

    bool const tankFree = best && IsTankPlayer(best) && !PlayerbotAI::IsMainTank(best);
    if (!kept || !tankFree)
        return kept ? kept : best;

    bool const yields = !IsTankPlayer(kept) || (PlayerbotAI::IsMainTank(kept) && !Towing(kept, st));
    return yields ? best : kept;
}

void UpdateOozeSpot(RfState& st)
{
    bool const needed = !st.bigOozes.empty() || !st.littleOozes.empty() || !st.carriers.empty();
    st.oozeSpot = needed ? static_cast<uint8>(WantedOozeQuadrant(st) + 1) : 0;
}

Creature* DutyOoze(Player* kiter, RfState const& st)
{
    std::vector<Creature*> oozes = Resolve(kiter, st.bigOozes);
    oozes.erase(std::remove_if(oozes.begin(), oozes.end(), &Bursting), oozes.end());
    std::vector<Creature*> loose;
    for (Creature* ooze : oozes)
        if (ooze->GetVictim() != kiter)
            loose.push_back(ooze);

    return Nearest(kiter->GetPosition(), loose.empty() ? oozes : loose);
}

std::vector<Creature*> TowedOozes(Player* kiter, RfState const& st)
{
    std::vector<Creature*> towed;
    for (Creature* ooze : Resolve(kiter, st.bigOozes))
        if (!Bursting(ooze) && ooze->GetVictim() == kiter)
            towed.push_back(ooze);

    return towed;
}

namespace
{
KiteMode TowMode(Player* kiter, RfState const& st)
{
    return IsTankPlayer(kiter) && st.carriers.count(kiter->GetGUID()) ? KiteMode::Hold : KiteMode::Run;
}
}

KiteMode ModeOf(Player* kiter, RfState const& st, Creature*& ooze)
{
    ooze = DutyOoze(kiter, st);
    if (!ooze)
        return st.carriers.empty() && st.littleOozes.empty() ? KiteMode::None : KiteMode::Spot;

    if (ooze->GetVictim() == kiter)
        return TowMode(kiter, st);

    Creature* towed = Nearest(kiter->GetPosition(), TowedOozes(kiter, st));
    if (!towed || towed->GetExactDist2d(kiter) >= KiteGo(kiter, st) || TowMode(kiter, st) != KiteMode::Run)
        return KiteMode::Pickup;

    ooze = towed;
    return KiteMode::Run;
}

char const* ModeName(KiteMode mode, bool wading)
{
    switch (mode)
    {
        case KiteMode::Spot:
            return "spot";
        case KiteMode::Pickup:
            return "pickup";
        case KiteMode::Hold:
            return "hold";
        case KiteMode::Run:
            return wading ? "wade" : "kite";
        default:
            return "none";
    }
}

bool KiterWet(RfState const& st, Player* kiter)
{
    return WetAt(st, kiter->GetPosition(), RF_FLOOD_RADIUS + DODGE_TRIGGER);
}

void UpdateFreedom(RfState& st, Player* bot, Creature* boss, std::vector<Player*> const& members)
{
    ObjectGuid freer;
    Player* kiter = KiterOf(bot, st);
    PlayerbotAI* kiterAI = kiter ? GET_PLAYERBOT_AI(kiter) : nullptr;
    Creature* ooze = nullptr;
    if (kiterAI && ModeOf(kiter, st, ooze) == KiteMode::Run)
    {
        bool impaired = false;
        bool stuck = false;
        bool wading = false;
        KiterBind(st, kiter, ooze, impaired, stuck, wading);
        if (SelfFreedom(kiterAI, kiter, impaired, wading))
            freer = kiter->GetGUID();
        else if (Player* paladin = impaired ? FreedomPaladin(kiter, members) : nullptr)
            freer = paladin->GetGUID();
        else if (Player* walker = stuck ? FreedomWalker(st, kiter, members) : nullptr)
            freer = walker->GetGUID();
    }

    st.freer = freer;
    UpdateCarrierFreedom(st, boss, members);
}

Unit* GetRfOozeToTaunt(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsKiterBot(bot, *st))
        return nullptr;

    Creature* ooze = DutyOoze(bot, *st);
    if (!ooze || ooze->GetVictim() == bot || bot->GetExactDist(ooze) > TAUNT_RANGE || !bot->IsWithinLOSInMap(ooze) ||
        !ClassTauntReady(botAI))
        return nullptr;

    return ooze->GetDiminishing(DIMINISHING_TAUNT) < DIMINISHING_LEVEL_TAUNT_IMMUNE ? ooze : nullptr;
}

bool GetRfKiteWalk(PlayerbotAI* botAI, Position& spot, int8& dir, bool& wade)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    wade = false;
    if (!st || !IsKiterBot(bot, *st))
        return false;

    Creature* ooze = nullptr;
    KiteMode const mode = ModeOf(bot, *st, ooze);
    if (mode == KiteMode::Pickup && !IsTankPlayer(bot))
    {
        dir = st->kiteDir;
        return DpsPickupWalk(bot, ooze, spot);
    }

    if (mode != KiteMode::Run)
        return false;

    float const offRing = std::fabs(bot->GetExactDist2d(ICC_RF_CENTER) - RF_KITE_RADIUS);
    if (!KiterWet(*st, bot) && ooze->GetExactDist2d(bot) >= KiteGo(bot, *st) && offRing <= KITE_OFF_RING)
        return false;

    if (PlanKiteLeg(bot, *st, ooze, false, spot, dir))
        return true;

    wade = PlanKiteLeg(bot, *st, ooze, true, spot, dir);
    return wade;
}

bool IsRfKiteSpotSafe(PlayerbotAI* botAI, Position const& spot)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsKiterBot(bot, *st))
        return false;

    Creature* ooze = nullptr;
    KiteMode const mode = ModeOf(bot, *st, ooze);
    if (mode == KiteMode::Pickup && !IsTankPlayer(bot))
        return ooze->GetExactDist2d(bot) > DPS_PICKUP_REACH;

    if (mode != KiteMode::Run)
        return false;

    return (st->kiteWading || !WetAt(*st, spot, KITE_FLOOD_CLEARANCE)) && !StickyAt(*st, spot, KITE_STICKY_CLEARANCE) &&
           ooze->GetExactDist2d(spot) >= RF_RADIATING_RADIUS + 1.0f;
}

bool IsRfKiteUrgent(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsKiterBot(bot, *st))
        return false;

    Creature* ooze = nullptr;
    ModeOf(bot, *st, ooze);
    return ooze && (ooze->GetExactDist2d(bot) < RF_RADIATING_RADIUS || KiterWet(*st, bot));
}

bool IsRfKiteRush(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsKiterBot(bot, *st) || !botAI->CanMove())
        return false;

    Creature* ooze = nullptr;
    return ModeOf(bot, *st, ooze) == KiteMode::Run && ooze->GetVictim() == bot &&
           ooze->IsWithinMeleeRange(bot, KITE_RUSH_MARGIN);
}

bool IsRfKiter(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    return st && IsKiterBot(botAI->GetBot(), *st);
}

bool IsRfKiteHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsKiterBot(bot, *st))
        return false;

    Creature* ooze = nullptr;
    KiteMode const mode = ModeOf(bot, *st, ooze);
    return mode == KiteMode::Run || mode == KiteMode::Hold || (mode == KiteMode::Pickup && !IsTankPlayer(bot));
}

Unit* GetRfFreedom(PlayerbotAI* botAI, uint32& spellId)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (Player* carrier = st ? CarrierToFree(botAI, *st, boss, spellId) : nullptr)
        return carrier;

    ObjectGuid const freer = st ? st->freer.Get() : ObjectGuid::Empty;
    Player* kiter = !freer.IsEmpty() && freer == bot->GetGUID() ? KiterOf(bot, *st) : nullptr;
    if (!kiter)
        return nullptr;

    if (kiter != bot)
    {
        spellId = SPELL_RF_HAND_OF_FREEDOM;
        return !kiter->HasAura(SPELL_RF_HAND_OF_FREEDOM) && bot->GetExactDist(kiter) <= FREEDOM_RANGE &&
                       bot->IsWithinLOSInMap(kiter) && botAI->CanCastSpell(spellId, kiter)
                   ? kiter
                   : nullptr;
    }

    Creature* ooze = nullptr;
    if (ModeOf(bot, *st, ooze) != KiteMode::Run)
        return nullptr;

    bool impaired = false;
    bool stuck = false;
    bool wading = false;
    KiterBind(*st, bot, ooze, impaired, stuck, wading);
    spellId = SelfFreedom(botAI, bot, impaired, wading);
    return spellId ? bot : nullptr;
}

bool IsKiterFreeWalker(Player* bot, RfState const& st)
{
    ObjectGuid const freer = st.freer;
    return freer == bot->GetGUID() && !IsKiterBot(bot, st) && !IsTankPlayer(bot);
}

bool GetRfFreerWalk(PlayerbotAI* botAI, Position& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsKiterFreeWalker(bot, *st))
        return false;

    Player* kiter = KiterOf(bot, *st);
    if (!kiter || (bot->GetExactDist(kiter) <= FREEDOM_RANGE && bot->IsWithinLOSInMap(kiter)))
        return false;

    return std::any_of(std::begin(FREER_WALK_REACHES), std::end(FREER_WALK_REACHES),
                       [&](float reach) { return FindReachSpot(botAI, *st, boss, kiter, reach, spot); });
}

bool IsRfFreerWalkHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    return st && IsKiterFreeWalker(botAI->GetBot(), *st);
}
}
