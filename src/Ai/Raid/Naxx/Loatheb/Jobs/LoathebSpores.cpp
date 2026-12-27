/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebSpores.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "NaxxHold.h"
#include "NaxxTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "Timer.h"
#include <algorithm>
#include <array>
#include <set>
#include <string>
#include <tuple>

namespace NaxxLoatheb
{
namespace
{
constexpr Point GROUP_A = {2917.2f, -4000.0f};
constexpr Point GROUP_B = {2902.8f, -4000.0f};
constexpr Point GROUP_C = {2909.0f, -3982.0f};
constexpr std::array<SeatGroup, 3> GROUPS = {SeatGroup::A, SeatGroup::B, SeatGroup::C};
constexpr std::ptrdiff_t SEATS = 5;

constexpr uint32 SPELL_FUNGAL_CREEP = 29232;
constexpr uint32 SPELL_DEATH_GRIP = 49576;
constexpr uint32 SPELL_DISTRACTING_SHOT = 20736;
constexpr uint32 SPELL_RIGHTEOUS_DEFENSE = 31789;

constexpr float KILL_YARDS = 3.0f;
constexpr float GATHER_YARDS = 8.0f;
constexpr float TANK_CLEAR_YARDS = 11.0f;
constexpr float LEAD_PAST_YARDS = 12.0f;
constexpr float LEAD_FIXED_YARDS = 6.0f;
constexpr float CATCH_YARDS = 26.0f;
constexpr float MEET_YARDS = 12.0f;
constexpr float IN_PLACE_YARDS = 4.0f;
constexpr float BOUNCE_YARDS = 14.0f;

constexpr uint32 UNLED_LATE_MS = 25000;
constexpr uint32 LED_LATE_MS = 33000;
constexpr uint32 GIVE_UP_MS = 45000;
constexpr std::ptrdiff_t LATE_GATHERED = 2;

SeatGroup FreeSeat(LoathebEncounterState const& state, Player* dealer)
{
    if (TenPlayers(dealer))
        return SeatGroup::A;

    for (SeatGroup const group : GROUPS)
    {
        bool const allowed = group != SeatGroup::C || StandsOff(dealer);
        std::ptrdiff_t const taken = std::count_if(state.seats.begin(), state.seats.end(),
                                                   [group](auto const& seat) { return seat.second == group; });
        if (allowed && taken < SEATS)
            return group;
    }
    return SeatGroup::None;
}

SeatGroup NextDue(LoathebEncounterState const& state, Player* bot, Creature* spore)
{
    bool const fromNorth = At(spore).y >= At(ViewOf(bot).boss).y;
    auto const takes = [&](SeatGroup group)
    {
        return (group != SeatGroup::C || fromNorth) &&
               std::any_of(state.seats.begin(), state.seats.end(),
                           [group](auto const& seat) { return seat.second == group; });
    };
    auto const lastSpore = [&state](SeatGroup group)
    {
        auto const last = state.lastSpore.find(group);
        return last == state.lastSpore.end() ? 0 : last->second;
    };
    SeatGroup next = SeatGroup::None;
    for (SeatGroup const group : GROUPS)
        if (takes(group) && (next == SeatGroup::None || lastSpore(group) < lastSpore(next)))
            next = group;

    return next == SeatGroup::None ? SeatGroup::A : next;
}

Creature* SporeOf(Player* bot, SporeTrack const& track)
{
    std::vector<Creature*> const& spores = ViewOf(bot).spores;
    auto const spore = std::find_if(spores.begin(), spores.end(),
                                    [&](Creature* creature) { return creature->GetGUID() == track.guid; });
    return spore == spores.end() ? nullptr : *spore;
}

SporeTrack const* LedBy(Player* bot)
{
    if (!Fighting(bot))
        return nullptr;

    std::vector<SporeTrack> const& spores = LoathebStateOf(bot).spores;
    auto const led = std::find_if(spores.begin(), spores.end(),
                                  [bot](SporeTrack const& track) { return track.leader == bot->GetGUID(); });
    return led == spores.end() ? nullptr : &*led;
}

std::vector<Player*> BotsOf(LoathebEncounterState const& state, Player* bot, SeatGroup group)
{
    std::vector<Player*> members = LivingRaiders(bot);
    std::erase_if(members,
                  [&](Player* member)
                  {
                      auto const seat = state.seats.find(member->GetGUID());
                      return !IsDutyBot(member) || seat == state.seats.end() || seat->second != group;
                  });
    return members;
}

bool CanCall(Player* member, Creature* spore, uint8 playerClass, uint32 spellId)
{
    return member->getClass() == playerClass && member->HasSpell(spellId) &&
           !member->GetSpellHistory()->HasCooldown(spellId) &&
           EncounterHelpers::IsInSpellReach(member, spore, spellId) && member->IsWithinLOSInMap(spore);
}

bool TankTurns(Player* tank, Creature* spore, Player* bot)
{
    Player* victim = HeldBy(spore);
    return tank->getClass() != CLASS_PALADIN || (victim && victim != BossTank(bot));
}

Player* LeaderOf(SporeTrack const& track, Creature* spore, std::vector<Player*> const& due, Player* bot)
{
    Player* victim = HeldBy(spore);
    bool const playersTank = victim && !IsDutyBot(victim) && PlayerbotAI::IsTank(victim);
    if (victim && victim != BossTank(bot) && (playersTank || victim->GetGUID() == track.leader))
        return victim;

    Point const place = GroupPlace(track.due);
    auto const grips = [&](Player* member)
    {
        return Distance(At(member), place) <= IN_PLACE_YARDS &&
               CanCall(member, spore, CLASS_DEATH_KNIGHT, SPELL_DEATH_GRIP);
    };
    auto const distracts = [&](Player* member)
    { return CanCall(member, spore, CLASS_HUNTER, SPELL_DISTRACTING_SHOT); };

    if (auto const gripper = std::find_if(due.begin(), due.end(), grips); gripper != due.end())
        return *gripper;
    if (Player* tank = FreeTank(bot); tank && TankTurns(tank, spore, bot))
        return tank;

    auto const hunter = std::find_if(due.begin(), due.end(), distracts);
    return hunter == due.end() ? nullptr : *hunter;
}

bool Late(SporeTrack const& track, uint32 now)
{
    return getMSTimeDiff(track.seenMs, now) >= (track.leader ? LED_LATE_MS : UNLED_LATE_MS);
}

bool AtBossTank(Player* bot, Creature* spore)
{
    Player* tank = BossTank(bot);
    return tank && Distance(At(tank), At(spore)) <= TANK_CLEAR_YARDS;
}

bool HeldByGroup(SporeTrack const& track, Creature* spore)
{
    Player* holder = HeldBy(spore);
    return holder && !PlayerbotAI::IsTank(holder) && !spore->isMoving() &&
           Distance(At(spore), GroupPlace(track.due)) <= MEET_YARDS;
}

bool MayDie(SporeTrack const& track, Creature* spore, std::vector<Player*> const& due, Player* bot, uint32 now)
{
    if (AtBossTank(bot, spore))
        return false;

    std::ptrdiff_t const gathered =
        std::count_if(due.begin(), due.end(),
                      [spore](Player* member) { return Distance(At(member), At(spore)) <= GATHER_YARDS; });
    if (Late(track, now) && (gathered >= LATE_GATHERED || getMSTimeDiff(track.seenMs, now) >= GIVE_UP_MS))
        return true;

    bool const inPlace = Distance(At(spore), GroupPlace(track.due)) <= KILL_YARDS || HeldByGroup(track, spore);
    return inPlace && gathered == std::ssize(due);
}

// Hand of Reckoning also hits for damage here, and one hit kills a spore
bool TurnsByDefense(Player* bot) { return PlayerbotAI::IsTank(bot) && bot->getClass() == CLASS_PALADIN; }

Unit* CallAim(Player* bot, Unit* spore) { return TurnsByDefense(bot) ? HeldBy(spore) : spore; }

uint32 CallOf(Player* bot, Unit* spore)
{
    if (PlayerbotAI::IsTank(bot) && !TurnsByDefense(bot))
        return ReadyTaunt(bot, spore);

    uint32 const call = TurnsByDefense(bot)                    ? SPELL_RIGHTEOUS_DEFENSE
                        : bot->getClass() == CLASS_DEATH_KNIGHT ? SPELL_DEATH_GRIP
                                                                : SPELL_DISTRACTING_SHOT;
    Unit* aim = CallAim(bot, spore);
    return aim && AiOf(bot)->CanCastSpell(call, aim) ? call : 0;
}

bool SpreadsTo(Player* bot, Action* action, Creature* spore)
{
    static std::set<std::string> const bursts = {"living bomb", "starfall"};
    static std::set<std::string> const bounces = {"avenger's shield", "hammer of the righteous", "revenge", "maul",
                                                  "heart strike", "pestilence"};

    std::string const name = action->getName();
    if (bursts.contains(name))
        return true;

    Unit* aimed = bounces.contains(name) ? action->GetTarget() : nullptr;
    return aimed && std::min(Distance(At(bot), At(spore)), Distance(At(aimed), At(spore))) <= BOUNCE_YARDS;
}

bool StaysOnGround(Player* bot, Action* action, RaidSplashCache& splash)
{
    SpellInfo const* spell = SpellOf(bot, action, splash);
    return splash.Of(action).summon ||
           (spell && !spell->IsPositive() && spell->HasEffect(SPELL_EFFECT_PERSISTENT_AREA_AURA));
}
}

Point GroupPlace(SeatGroup group)
{
    return group == SeatGroup::C ? GROUP_C : group == SeatGroup::B ? GROUP_B : GROUP_A;
}

Creature* OpenSporeOf(Player* bot)
{
    SeatGroup const group = Fighting(bot) ? SeatOf(bot, bot) : SeatGroup::None;
    if (group == SeatGroup::None)
        return nullptr;

    for (SporeTrack const& track : LoathebStateOf(bot).spores)
        if (Creature* spore = track.open && track.due == group ? SporeOf(bot, track) : nullptr)
            return spore;

    return nullptr;
}

Creature* SporeToMeet(Player* bot)
{
    SeatGroup const group = Fighting(bot) ? SeatOf(bot, bot) : SeatGroup::None;
    if (group == SeatGroup::None)
        return nullptr;

    for (SporeTrack const& track : LoathebStateOf(bot).spores)
    {
        Creature* spore = !track.open && track.due == group ? SporeOf(bot, track) : nullptr;
        if (!spore || AtBossTank(bot, spore))
            continue;

        bool const unled = !track.leader || Late(track, getMSTime());
        if (HeldByGroup(track, spore) || (unled && Distance(At(spore), GroupPlace(group)) <= MEET_YARDS))
            return spore;
    }
    return nullptr;
}

Unit* SporeToCatch(Player* bot)
{
    SporeTrack const* track = LedBy(bot);
    Creature* spore = track && !track->open ? SporeOf(bot, *track) : nullptr;
    return spore && HeldBy(spore) != bot && CallOf(bot, spore) ? spore : nullptr;
}

bool CatchSpore(Player* bot)
{
    Unit* spore = SporeToCatch(bot);
    return spore && AiOf(bot)->CastSpell(CallOf(bot, spore), CallAim(bot, spore));
}

std::optional<Stand> LeadStand(Player* bot)
{
    SporeTrack const* track = LedBy(bot);
    Creature* spore = track ? SporeOf(bot, *track) : nullptr;
    if (!spore)
        return std::nullopt;

    bool const outOfReach = HeldBy(spore) != bot && Distance(At(bot), At(spore)) > CATCH_YARDS;
    Point const at = outOfReach ? Ahead(At(spore), Bearing(At(spore), At(bot)), CATCH_YARDS) : track->lead;
    return Stand{at, STAND_TOLERANCE, false, FLOOR_Z};
}

bool VetoSporeHit(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!Fighting(bot) || ViewOf(bot).spores.empty())
        return false;

    for (SporeTrack const& track : LoathebStateOf(bot).spores)
        if (Creature* spore = track.open ? nullptr : SporeOf(bot, track))
            if (DamagesHeld(bot, action, splash, spore) || SpreadsTo(bot, action, spore) ||
                StaysOnGround(bot, action, splash))
                return true;

    return false;
}

void UpdateSeats(LoathebEncounterState& state, Player* bot)
{
    std::vector<Player*> dealers = LivingRaiders(bot);
    std::erase_if(dealers, [](Player* member) { return !IsRaidDpsBot(member); });
    std::erase_if(state.seats,
                  [&dealers](auto const& seat)
                  {
                      return std::none_of(dealers.begin(), dealers.end(),
                                          [&seat](Player* dealer) { return dealer->GetGUID() == seat.first; });
                  });

    auto const meleeFirst = [](Player* member) { return std::make_pair(StandsOff(member), member->GetGUID()); };
    std::sort(dealers.begin(), dealers.end(),
              [&](Player* lhs, Player* rhs) { return meleeFirst(lhs) < meleeFirst(rhs); });
    for (Player* dealer : dealers)
    {
        if (state.seats.count(dealer->GetGUID()))
            continue;
        if (SeatGroup const group = FreeSeat(state, dealer); group != SeatGroup::None)
            state.seats[dealer->GetGUID()] = group;
    }
}

void UpdateSpores(LoathebEncounterState& state, Player* bot, uint32 now)
{
    for (Creature* spore : ViewOf(bot).spores)
    {
        bool const known = std::any_of(state.spores.begin(), state.spores.end(),
                                       [spore](SporeTrack const& track) { return track.guid == spore->GetGUID(); });
        if (known)
            continue;

        SeatGroup const due = NextDue(state, bot, spore);
        state.spores.push_back({spore->GetGUID(), due, now, ObjectGuid::Empty, At(spore), false});
        state.sporeCount = state.sporeCount.Get() + 1;
        state.lastSpore[due] = state.sporeCount.Get();
    }

    auto const gone = [bot](SporeTrack const& track) { return !SporeOf(bot, track); };
    state.feeds += std::count_if(state.spores.begin(), state.spores.end(),
                                 [&gone](SporeTrack const& track) { return track.open && gone(track); });
    std::erase_if(state.spores, gone);

    for (SporeTrack& track : state.spores)
    {
        Creature* spore = SporeOf(bot, track);
        Point const place = GroupPlace(track.due);
        std::vector<Player*> const due = BotsOf(state, bot, track.due);
        Player* leader = LeaderOf(track, spore, due, bot);
        track.leader = leader ? leader->GetGUID() : ObjectGuid::Empty;
        if (Distance(At(spore), place) > LEAD_FIXED_YARDS)
            track.lead = Ahead(place, Bearing(At(spore), place), LEAD_PAST_YARDS);
        track.open = track.open || MayDie(track, spore, due, bot, now);
    }

    SporeTrack const* first = state.spores.empty() ? nullptr : &state.spores.front();
    state.due = first ? first->due : SeatGroup::None;
    state.leader = first ? first->leader : ObjectGuid::Empty;
    state.open = first && first->open;

    for (Player* member : LivingRaiders(bot))
        if (member->HasAura(SPELL_FUNGAL_CREEP))
            state.buffed.insert(member->GetGUID());
}
}
