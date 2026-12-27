/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SapphironFlight.h"
#include "Action.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SapphironChill.h"
#include "SapphironState.h"
#include "Timer.h"
#include <algorithm>
#include <cmath>

namespace NaxxSapphiron
{
std::vector<std::string> const BOLT_BREAKERS = {
    "kick", "kick on enemy healer", "pummel", "pummel on enemy healer", "shield bash", "shield bash on enemy healer",
    "mind freeze", "strangulate", "counterspell", "counterspell on enemy healer", "wind shear",
    "wind shear on enemy healer", "spell lock", "silence", "silence on enemy healer", "silencing shot",
    "hammer of justice", "hammer of justice on enemy healer", "bash", "bash on enemy healer", "maim", "gouge",
    "cheap shot", "kidney shot", "concussion blow", "shockwave", "heroic throw", "intimidation", "shadowfury",
    "arcane torrent", "war stomp"};

namespace
{
constexpr uint32 GO_ICE_BLOCK = 181247;
constexpr uint32 SPELL_ICEBOLT_CAST = 28526;
constexpr float BLOCK_SEARCH = 100.0f;
constexpr std::size_t BLOCKS_10 = 2;
constexpr std::size_t BLOCKS = 3;
constexpr uint32 NO_MORE_BLOCKS_MS = 4000;
constexpr uint32 PASSIVE_AFTER_LANDING_MS = 3000;

constexpr float COVER_SIDE = 1.0f;
constexpr float COVER_FROM = 2.0f;
constexpr float COVER_TO = 200.0f;
constexpr float VICTIM_COVER_TO = 10.0f;
constexpr float VICTIM_YARDS = 10.0f;
constexpr float HIDE_FROM = 4.0f;
constexpr float HIDE_TO = 8.0f;
constexpr float HIDE_TOLERANCE = 0.75f;
constexpr float SAME_BLOCK_YARDS = 5.0f;
constexpr float LEAVES_EARLY_YARDS = 45.0f;

constexpr uint32 FIRST_FLIGHT_MS = 45000;
constexpr uint32 FLIGHT_PERIOD_MS = 80000;
constexpr uint32 BURST_TAIL_MS = 10000;
constexpr float LAST_FLIGHT_PCT = 11.0f;

std::vector<Point> HidePlaces(SapphironEncounterState const& state, Point him)
{
    std::vector<Point> places;
    for (IceBlock const& block : state.blocks)
        for (float yards = HIDE_FROM; yards <= HIDE_TO; yards += 1.0f)
            places.push_back(Ahead(block.at, Bearing(him, block.at), yards));

    return places;
}

bool InCover(SapphironEncounterState const& state, Point him, Point at)
{
    return std::any_of(state.blocks.begin(), state.blocks.end(),
                       [him, at](IceBlock const& block)
                       {
                           float const turn = Bearing(him, at) - Bearing(him, block.at);
                           float const reach = Distance(him, at);
                           float const behind = reach * std::cos(turn) - Distance(him, block.at);
                           return behind >= COVER_FROM && behind <= block.coversTo &&
                                  std::abs(reach * std::sin(turn)) <= COVER_SIDE;
                       });
}

std::optional<Stand> FindCover(Player* bot)
{
    SapphironEncounterState const& state = SapphironStateOf(bot);
    Creature* boss = ViewOf(bot).boss;
    if (!boss || state.blocks.empty() || !Hides(bot) || Frozen(bot))
        return std::nullopt;

    Point const here = At(bot);
    std::vector<Point> const places = HidePlaces(state, At(boss));
    auto const walk = [here](Point place) { return Distance(here, place); };
    auto const clear = [&state](Point place) { return !InChill(state, place); };
    std::optional<Point> place;
    if (InCover(state, At(boss), here))
    {
        if (!clear(here))
            place = CheapestStand(places, walk,
                                  [&](Point spot) { return clear(spot) && walk(spot) <= SAME_BLOCK_YARDS; });
    }
    else
    {
        place = CheapestStand(places, walk, clear);
        if (!place)
            place = CheapestStand(places, walk, [](Point) { return true; });
    }

    return place ? std::optional<Stand>({*place, HIDE_TOLERANCE, true, FLOOR_TOP_Z}) : std::nullopt;
}

bool LastBlockStands(SapphironEncounterState const& state, Player* bot, uint32 now)
{
    if (state.blocks.empty())
        return false;

    uint32 newestMs = state.blocks.front().seenMs;
    for (IceBlock const& block : state.blocks)
        if (getMSTimeDiff(newestMs, now) > getMSTimeDiff(block.seenMs, now))
            newestMs = block.seenMs;

    return state.blocks.size() >= (IsSmallRaid(bot) ? BLOCKS_10 : BLOCKS) ||
           getMSTimeDiff(newestMs, now) >= NO_MORE_BLOCKS_MS;
}

SapphironPhase PhaseNow(SapphironEncounterState const& state, Player* bot, uint32 now)
{
    Creature* boss = ViewOf(bot).boss;
    SapphironPhase const was = state.phase;
    if (boss->IsFlying())
    {
        if (was == SapphironPhase::Landing || (was == SapphironPhase::Hide && state.blocks.empty()))
            return SapphironPhase::Landing;

        bool const hides = was == SapphironPhase::Hide || LastBlockStands(state, bot, now);
        return hides ? SapphironPhase::Hide : SapphironPhase::Bolts;
    }

    bool const leaves = boss->HasReactState(REACT_PASSIVE) &&
                        (was == SapphironPhase::WalkHome ||
                         (was == SapphironPhase::Ground && getMSTimeDiff(state.phaseMs, now) > PASSIVE_AFTER_LANDING_MS));
    return leaves ? SapphironPhase::WalkHome : SapphironPhase::Ground;
}

IceBlock Measure(Player* bot, GameObject* block, uint32 now)
{
    IceBlock found{block->GetGUID(), At(block), now, COVER_TO};
    if (!VictimsGiveCover(bot))
        return found;

    found.coversTo = VICTIM_COVER_TO;
    Player* victim = Lowest(
        LivingRaiders(bot),
        [&found](Player* member) { return Frozen(member) && Distance(At(member), found.at) <= VICTIM_YARDS; },
        [&found](Player* member) { return Distance(At(member), found.at); });
    if (victim)
        found.at = At(victim);
    return found;
}

void UpdateBlocks(SapphironEncounterState& state, Player* bot, uint32 now)
{
    std::vector<IceBlock> blocks;
    Position const middle(ViewOf(bot).boss->GetPosition());
    for (ObjectGuid const& guid :
         EncounterHelpers::FindGameObjectGuidsAround(bot, middle, BLOCK_SEARCH, {GO_ICE_BLOCK}))
    {
        GameObject* block = bot->GetMap()->GetGameObject(guid);
        if (!block || !block->isSpawned())
            continue;

        auto const known = std::find_if(state.blocks.begin(), state.blocks.end(),
                                        [guid](IceBlock const& old) { return old.guid == guid; });
        blocks.push_back(known == state.blocks.end() ? Measure(bot, block, now) : *known);
    }
    state.blocks = std::move(blocks);
    state.blocksUp = static_cast<uint32>(state.blocks.size());
}

void EnterPhase(SapphironEncounterState& state, SapphironPhase phase, uint32 now)
{
    if (state.phase == phase)
        return;

    if (phase != SapphironPhase::Ground && (state.phase == SapphironPhase::Ground || !state.phaseMs))
    {
        state.flights = state.flights.Get() + 1;
        state.flightMs = now;
    }
    state.phase = phase;
    state.phaseMs = now;
    state.lastBoltCast = false;
    if (phase == SapphironPhase::Landing || phase == SapphironPhase::Ground)
    {
        state.leavesEarly.clear();
        state.raidSaver = ObjectGuid::Empty;
    }
}

void UpdateEarlyLeavers(SapphironEncounterState& state, Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    if (state.phase != SapphironPhase::Bolts || state.lastBoltCast || state.blocks.empty() ||
        state.blocks.size() + 1 < (IsSmallRaid(bot) ? BLOCKS_10 : BLOCKS) ||
        !boss->FindCurrentSpellBySpellId(SPELL_ICEBOLT_CAST))
        return;

    state.lastBoltCast = true;
    std::vector<Point> const places = HidePlaces(state, At(boss));
    for (Player* member : LivingRaiders(bot))
        if (std::all_of(places.begin(), places.end(),
                        [member](Point place) { return Distance(At(member), place) > LEAVES_EARLY_YARDS; }))
        {
            state.leavesEarly.insert(member->GetGUID());
            if (AiOf(member))
                member->InterruptNonMeleeSpells(true);
        }
}

void HoldAttacks(Player* bot, bool begins)
{
    for (Player* member : LivingRaiders(bot))
    {
        if (!AiOf(member))
            continue;

        if (begins)
            member->InterruptNonMeleeSpells(true);

        EncounterHelpers::StopAttackingAndChanneling(member);
        if (std::any_of(member->m_Controlled.begin(), member->m_Controlled.end(),
                        [](Unit* minion) { return minion->GetVictim() != nullptr; }))
            EncounterHelpers::CallBackPets(member);
    }
}

void NoteCover(SapphironEncounterState& state, Player* bot)
{
    Point const him = At(ViewOf(bot).boss);
    for (Player* member : LivingRaiders(bot))
    {
        BreathCover cover = InCover(state, him, At(member)) ? BreathCover::Hidden : BreathCover::Open;
        if (member->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
            cover = BreathCover::Attacking;
        if (Frozen(member))
            cover = BreathCover::Frozen;

        state.cover[member->GetGUID()] = cover;
    }
}

uint32 NextFlightInMs(SapphironEncounterState const& state, uint32 now)
{
    uint32 const since = getMSTimeDiff(state.flights.Get() ? state.flightMs : state.fightStartMs, now);
    uint32 const period = state.flights.Get() ? FLIGHT_PERIOD_MS : FIRST_FLIGHT_MS;
    return since < period ? period - since : 0;
}
}

bool Hides(Player* bot)
{
    SapphironEncounterState const& state = SapphironStateOf(bot);
    return Fighting(bot) && (state.phase == SapphironPhase::Hide || state.leavesEarly.count(bot->GetGUID()));
}

std::optional<Stand> HideStand(Player* bot)
{
    return Once(ViewOf(bot).hide, [bot] { return FindCover(bot); });
}

bool AttackHeld(Player* bot)
{
    SapphironPhase const phase = SapphironStateOf(bot).phase;
    return Fighting(bot) && (phase == SapphironPhase::Hide || phase == SapphironPhase::Landing);
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* SapphironTarget(Player* bot)
{
    bool const attacks = PicksTarget(bot) && !AttackHeld(bot) && !AwaitsLead(SapphironStateOf(bot).lead, bot);
    Unit* target = attacks ? ViewOf(bot).boss : nullptr;
    NoteDerivedUnit(bot, "sapphiron.target", "", target);
    return target;
}

bool VetoAttack(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    Unit* target = AttackHeld(bot) ? action->GetTarget() : nullptr;
    return target && bot->IsHostileTo(target);
}

bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash)
{
    return Fighting(bot) && BreaksLead(SapphironStateOf(bot).lead, bot, action, splash, ViewOf(bot).boss);
}

bool LeavesTaunts(Player* bot) { return Fighting(bot) && !IsBossTank(bot); }

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return SapphironStateOf(bot).burstHeld && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

void UpdateFlight(SapphironEncounterState& state, Player* bot, uint32 now)
{
    Creature* boss = ViewOf(bot).boss;
    if (boss->IsFlying() || !state.blocks.empty())
        UpdateBlocks(state, bot, now);

    SapphironPhase const was = state.phase;
    EnterPhase(state, PhaseNow(state, bot, now), now);
    UpdateEarlyLeavers(state, bot);

    bool const hides = state.phase == SapphironPhase::Hide;
    if (hides || state.phase == SapphironPhase::Landing)
        HoldAttacks(bot, hides && was != SapphironPhase::Hide);
    if (hides)
        NoteCover(state, bot);

    state.burstHeld = state.phase != SapphironPhase::Ground ||
                      (NextFlightInMs(state, now) < BURST_TAIL_MS && boss->GetHealthPct() > LAST_FLIGHT_PCT);
}
}
