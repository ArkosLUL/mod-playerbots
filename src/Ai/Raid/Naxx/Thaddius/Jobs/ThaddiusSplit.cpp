/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusSplit.h"
#include "Creature.h"
#include "NaxxHold.h"
#include "NaxxSpellIds.h"
#include "NaxxTanks.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "ThaddiusState.h"
#include "Timer.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <tuple>

namespace NaxxThaddius
{
namespace
{
constexpr uint32 SPELL_POWER_SURGE_10 = 54529;
constexpr uint32 SPELL_POWER_SURGE_25 = 28134;
constexpr uint32 SURGE_TAIL_MS = 3000;

constexpr float OWN_ADD_YARDS = 40.0f;

constexpr float HOLD_WINDOW_PCT = 30.0f;
constexpr float HOLD_MARGIN_PCT = 5.0f;
constexpr float HOLD_RESUME_PCT = 2.0f;
constexpr float HOLD_FLOOR_PCT = 5.0f;
constexpr float BURN_BOTH_PCT = 8.0f;

enum Role : std::size_t
{
    HEALER,
    RANGED,
    MELEE,
    ROLES
};

struct Halves
{
    std::array<int, ROLES> stalagg{};
    std::array<int, ROLES> feugen{};

    void Book(Role role, Side side) { ++(side == Side::Stalagg ? stalagg : feugen)[role]; }

    Side Lighter(Role role) const
    {
        if (stalagg[role] != feugen[role])
            return stalagg[role] < feugen[role] ? Side::Stalagg : Side::Feugen;

        if (role == HEALER)
            return Side::Feugen;

        return stalagg[RANGED] + stalagg[MELEE] <= feugen[RANGED] + feugen[MELEE] ? Side::Stalagg : Side::Feugen;
    }
};

Role RoleOf(Player* member)
{
    if (PlayerbotAI::IsHeal(member))
        return HEALER;

    return PlayerbotAI::IsTank(member) || !PlayerbotAI::IsRanged(member) ? MELEE : RANGED;
}

bool Stunned(Creature* add) { return add && add->HasUnitState(UNIT_STATE_STUNNED); }

bool Pulled(FightView const& view) { return Stunned(view.stalagg) && Stunned(view.feugen); }

Player* TankHolding(FightView const& view, Creature* add)
{
    Player* holder = add ? HeldBy(add) : nullptr;
    bool const tanks = holder && (PlayerbotAI::IsTank(holder) || TankSide(holder) != Side::None);
    return tanks && (Pulled(view) || Distance(At(holder), At(add)) <= OWN_ADD_YARDS) ? holder : nullptr;
}

Player* Replacement(ThaddiusEncounterState const& state, Player* bot, Side side, Player* otherTank)
{
    std::vector<Player*> const tanks = TanksOf(bot, nullptr);
    auto const free = std::find_if(tanks.begin(), tanks.end(), [=](Player* tank) { return tank != otherTank; });
    if (free != tanks.end())
        return *free;

    std::vector<Player*> half = LivingRaiders(bot);
    std::erase_if(half,
                  [&](Player* member)
                  {
                      auto const known = state.sides.find(member->GetGUID());
                      return member == otherTank || known == state.sides.end() || known->second != side;
                  });
    return StandInTank(half);
}

void UpdateTanks(ThaddiusEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    ObjectGuid const none;
    auto const guidOf = [&](Player* tank) { return tank ? tank->GetGUID() : none; };
    std::array<ObjectGuid, 2> owners = {state.stalaggTank.Get(), state.feugenTank.Get()};
    std::array<ObjectGuid, 2> const holders = {guidOf(TankHolding(view, view.stalagg)),
                                               guidOf(TankHolding(view, view.feugen))};

    if (holders[0] && holders[1] && holders[0] != holders[1])
        owners = holders;
    for (std::size_t own = 0; own < owners.size() && holders[0] != holders[1]; ++own)
    {
        Player* holder = ObjectAccessor::GetPlayer(*bot, holders[own]);
        if (!holder || IsDutyBot(holder) || owners[own] == holders[own])
            continue;

        if (owners[1 - own] == holders[own])
            owners[1 - own] = owners[own];
        owners[own] = holders[own];
    }

    for (std::size_t own = 0; own < owners.size(); ++own)
    {
        Player* tank = ObjectAccessor::GetPlayer(*bot, owners[own]);
        Player* other = ObjectAccessor::GetPlayer(*bot, owners[1 - own]);
        bool const keeps = tank && tank->IsAlive() && tank->IsInMap(bot) && tank != other;
        if (keeps && PlayerbotAI::IsTank(tank))
            continue;

        Player* next = Replacement(state, bot, own ? Side::Feugen : Side::Stalagg, other);
        if (!keeps || (next && PlayerbotAI::IsTank(next)))
            owners[own] = guidOf(next);
    }

    state.stalaggTank = owners[0];
    state.feugenTank = owners[1];
}

void UpdateSides(ThaddiusEncounterState& state, Player* bot)
{
    bool const latched = Fighting(bot);
    std::vector<Player*> raid = LivingRaiders(bot);
    std::erase_if(raid,
                  [&](Player* member) {
                      return PlayerbotAI::IsTank(member) && (member->GetGUID() == state.stalaggTank.Get() ||
                                                             member->GetGUID() == state.feugenTank.Get());
                  });
    std::sort(raid.begin(), raid.end(),
              [](Player* lhs, Player* rhs) {
                  return std::make_tuple(RoleOf(lhs), lhs->GetGUID()) < std::make_tuple(RoleOf(rhs), rhs->GetGUID());
              });

    Halves halves;
    std::vector<Player*> unplaced;
    for (Player* member : raid)
    {
        auto const known = state.sides.find(member->GetGUID());
        if (latched && known != state.sides.end())
            halves.Book(RoleOf(member), known->second);
        else
            unplaced.push_back(member);
    }

    for (Player* member : unplaced)
    {
        Role const role = RoleOf(member);
        Side const side = halves.Lighter(role);
        halves.Book(role, side);
        state.sides[member->GetGUID()] = side;
    }
}

void UpdateHold(ThaddiusEncounterState& state, FightView const& view)
{
    if (!view.stalagg || !view.feugen)
    {
        state.held = Side::None;
        return;
    }

    float const stalagg = view.stalagg->GetHealthPct();
    float const feugen = view.feugen->GetHealthPct();
    Side const lower = stalagg < feugen ? Side::Stalagg : Side::Feugen;
    float const low = std::min(stalagg, feugen);
    float const gap = std::abs(stalagg - feugen);
    bool const burnsBoth = std::max(stalagg, feugen) <= BURN_BOTH_PCT;
    float const margin = state.held.Get() == lower ? HOLD_RESUME_PCT : HOLD_MARGIN_PCT;
    bool const holds = low <= HOLD_WINDOW_PCT && !burnsBoth && (low <= HOLD_FLOOR_PCT || gap >= margin);
    state.held = holds ? lower : Side::None;
}

TankLead const& LeadOf(ThaddiusEncounterState const& state, Side side)
{
    return side == Side::Stalagg ? state.stalaggLead : state.feugenLead;
}

Creature* OwnAdd(Player* bot) { return InPhase(bot, Phase::Adds) ? AddOf(bot, SideOf(bot)) : nullptr; }

bool HealsBeforeLeads(Player* bot, Action* action, RaidSplashCache& splash)
{
    std::array<Side, 2> const sides = {Side::Stalagg, Side::Feugen};
    return std::any_of(sides.begin(), sides.end(),
                       [&](Side side)
                       {
                           Creature* add = AddOf(bot, side);
                           return add && HealsEarly(LeadOf(ThaddiusStateOf(bot), side), bot, action, splash, add);
                       });
}

void UpdateLeads(ThaddiusEncounterState& state, Player* bot)
{
    if (!InPhase(bot, Phase::Adds))
        return;

    uint32 const now = getMSTime();
    if (!state.addsMs)
        state.addsMs = now;

    uint32 const fightMs = getMSTimeDiff(state.addsMs, now);
    if (Creature* stalagg = AddOf(bot, Side::Stalagg))
        UpdateLead(state.stalaggLead, bot, stalagg, AddTank(bot, Side::Stalagg), fightMs);
    if (Creature* feugen = AddOf(bot, Side::Feugen))
        UpdateLead(state.feugenLead, bot, feugen, AddTank(bot, Side::Feugen), fightMs);
}
}

Side SideOf(Player* member)
{
    if (Side const own = TankSide(member); own != Side::None)
        return own;

    auto const& sides = ThaddiusStateOf(member).sides;
    auto const known = sides.find(member->GetGUID());
    return known == sides.end() ? Side::None : known->second;
}

Side TankSide(Player* member)
{
    ThaddiusEncounterState const& state = ThaddiusStateOf(member);
    if (state.stalaggTank.Get() == member->GetGUID())
        return Side::Stalagg;

    return state.feugenTank.Get() == member->GetGUID() ? Side::Feugen : Side::None;
}

Player* AddTank(Player* bot, Side side)
{
    ThaddiusEncounterState const& state = ThaddiusStateOf(bot);
    return ObjectAccessor::GetPlayer(*bot, side == Side::Stalagg ? state.stalaggTank.Get() : state.feugenTank.Get());
}

Unit* LooseAdd(Player* bot)
{
    Creature* add = InPhase(bot, Phase::Adds) ? AddOf(bot, TankSide(bot)) : nullptr;
    return add && !Pulled(ViewOf(bot)) && HeldBy(add) != bot && ReadyTaunt(bot, add) ? add : nullptr;
}

uint32 SurgeButton(Player* bot, char const* note)
{
    Creature* stalagg = TankSide(bot) == Side::Stalagg ? AddOf(bot, Side::Stalagg) : nullptr;
    Aura* surge = stalagg && HeldBy(stalagg) == bot
                      ? NaxxSpellIds::GetAnyAura(stalagg, {SPELL_POWER_SURGE_10, SPELL_POWER_SURGE_25})
                      : nullptr;
    if (!surge)
        return 0;

    uint32 const leftMs = static_cast<uint32>(std::max(0, surge->GetDuration()));
    return leftMs > SURGE_TAIL_MS ? NextPhysicalDefensive(AiOf(bot), bot, note, leftMs - SURGE_TAIL_MS) : 0;
}

Unit* HeldAdd(Player* bot)
{
    Side const held = ThaddiusStateOf(bot).held.Get();
    if (held == Side::None || PlayerbotAI::IsHeal(bot) || SideOf(bot) != held || !IsDutyBot(bot))
        return nullptr;

    Creature* add = AddOf(bot, held);
    return add && (TankSide(bot) != held || add->GetHealthPct() <= BURN_BOTH_PCT) ? add : nullptr;
}

bool AwaitsAddTank(Player* bot)
{
    return OwnAdd(bot) && AwaitsLead(LeadOf(ThaddiusStateOf(bot), SideOf(bot)), bot);
}

void KeepHold(Player* bot)
{
    if (Unit* add = HeldAdd(bot))
        StopDamage(bot, add);
    else if (Creature* own = OwnAdd(bot))
        KeepLead(LeadOf(ThaddiusStateOf(bot), SideOf(bot)), bot, own);
}

bool VetoHeldAdd(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (Unit* add = HeldAdd(bot))
        return DamagesHeld(bot, action, splash, add);

    Creature* own = OwnAdd(bot);
    if (!own)
        return false;

    return BreaksLead(LeadOf(ThaddiusStateOf(bot), SideOf(bot)), bot, action, splash, own) ||
           HealsBeforeLeads(bot, action, splash);
}

void UpdateSplit(ThaddiusEncounterState& state, Player* bot)
{
    if (!Fighting(bot) || InPhase(bot, Phase::Adds))
    {
        UpdateTanks(state, bot);
        UpdateSides(state, bot);
    }

    UpdateHold(state, ViewOf(bot));
    UpdateLeads(state, bot);
}
}
