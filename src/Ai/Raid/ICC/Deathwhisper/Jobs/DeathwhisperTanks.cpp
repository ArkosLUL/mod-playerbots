/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperTanks.h"

#include <algorithm>
#include <iterator>
#include <limits>
#include <string>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTargets.h"
#include "DeathwhisperWaves.h"
#include "LastMovementValue.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidRedirectThreat.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_MD_UPDATE_MS = 200;
constexpr uint32 LDW_MD_DUTY_TIMEOUT_MS = 5000;
constexpr float LDW_MD_SHOT_REACH = 35.0f;
constexpr int32 LDW_MD_COOLDOWN_MS = 30000;
constexpr float LDW_STAND_BOOKED = 0.1f;

using IcecrownHelpers::PlayerOf;

uint8 TouchStacks(Unit* unit)
{
    Aura const* touch = unit->GetAura(SPELL_TOUCH_OF_INSIGNIFICANCE);
    return touch ? touch->GetStackAmount() : 0;
}

bool FromEntrance(Creature* add) { return add->GetHomePosition().GetExactDist2d(LDW_ENTRANCE_SPAWN) <= LDW_SPAWN_MATCH; }

bool MisdirectReady(Player* hunter)
{
    return hunter->HasSpell(SPELL_LDW_MISDIRECTION) && !hunter->GetSpellHistory()->HasCooldown(SPELL_LDW_MISDIRECTION);
}

bool Misdirecting(Player* hunter)
{
    return hunter->HasAura(SPELL_LDW_MISDIRECTION) || hunter->HasAura(SPELL_MISDIRECTION_PROC);
}

bool FitsEntrance(Player* tank, Creature* boss)
{
    return tank && !IsDominated(tank) && (boss->HasAura(SPELL_LDW_MANA_BARRIER) || boss->GetVictim() != tank);
}

size_t AddsOn(Player* bot, Player* tank, LdwState const& state, Unit const* skip)
{
    return static_cast<size_t>(std::count_if(state.adds.begin(), state.adds.end(),
                                             [bot, tank, skip](ObjectGuid guid)
                                             {
                                                 Creature* add = ObjectAccessor::GetCreature(*bot, guid);
                                                 return add && add != skip && add->IsAlive() &&
                                                        add->GetVictim() == tank;
                                             }));
}

Player* FewestAddsTank(Player* bot, std::vector<Player*> const& tanks, LdwState const& state, Unit* anchor)
{
    Player* pick = nullptr;
    size_t pickAdds = 0;
    for (Player* tank : tanks)
    {
        size_t const held = AddsOn(bot, tank, state, anchor);
        if (!pick || held < pickAdds ||
            (held == pickAdds && tank->GetExactDist2d(anchor) < pick->GetExactDist2d(anchor)))
        {
            pick = tank;
            pickAdds = held;
        }
    }

    return pick;
}

Player* EntranceTankPick(Player* bot, Creature* boss, LdwState const& state, Creature* add)
{
    std::vector<Player*> fitting;
    for (Player* tank : BotTanks(bot))
        if (FitsEntrance(tank, boss))
            fitting.push_back(tank);

    return FewestAddsTank(bot, fitting, state, add);
}

void TrackEntranceAdds(Player* bot, Creature* boss, LdwState& state, std::vector<Creature*> const& entrance)
{
    auto listed = [&entrance](ObjectGuid guid)
    { return std::any_of(entrance.begin(), entrance.end(), [guid](Creature* add) { return add->GetGUID() == guid; }); };

    for (auto it = state.entranceTank.begin(); it != state.entranceTank.end();)
        it = listed(it->first) ? std::next(it) : state.entranceTank.erase(it);
    for (auto it = state.entranceHeld.begin(); it != state.entranceHeld.end();)
        it = listed(*it) ? std::next(it) : state.entranceHeld.erase(it);

    for (Creature* add : entrance)
    {
        if (HeldByTank(add))
            state.entranceHeld.insert(add->GetGUID());

        auto const owner = state.entranceTank.find(add->GetGUID());
        if (owner != state.entranceTank.end() && FitsEntrance(PlayerOf(bot, owner->second), boss))
            continue;

        if (Player* tank = EntranceTankPick(bot, boss, state, add))
            state.entranceTank[add->GetGUID()] = tank->GetGUID();
        else
            state.entranceTank.erase(add->GetGUID());
    }
}

bool KeepsDuty(Player* holder, Player* tank, Creature* add, LdwState const& state, uint32 now, bool& timedOut)
{
    if (!holder || IsDominated(holder) || !tank || !add || !add->IsAlive() || LdwShadeLeadMs(holder, state).has_value())
        return false;

    if (Misdirecting(holder))
        return true;

    timedOut = getMSTimeDiff(state.mdSince, now) > LDW_MD_DUTY_TIMEOUT_MS;
    return !timedOut && !state.entranceHeld.count(add->GetGUID()) && MisdirectReady(holder);
}

bool PathClear(PlayerbotAI* botAI, Position const& spot)
{
    Position const from = botAI->GetBot()->GetPosition();
    std::vector<LdwHazard> const hazards = LdwHazardsFor(botAI);
    return std::none_of(hazards.begin(), hazards.end(),
                        [&from, &spot](LdwHazard const& hazard)
                        { return EncounterHelpers::SegmentCrossesCircle(from, spot, {hazard.pos, hazard.trigger}); });
}

void UpdateEntranceMisdirect(PlayerbotAI* botAI, Creature* boss, LdwState& state, uint32 now)
{
    Player* bot = botAI->GetBot();
    std::vector<Creature*> entrance;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (add && add->IsAlive() && FromEntrance(add))
            entrance.push_back(add);
    }

    TrackEntranceAdds(bot, boss, state, entrance);

    bool timedOut = false;
    ObjectGuid const holderGuid = state.mdDuty.empty() ? ObjectGuid::Empty : state.mdDuty.begin()->first;
    if (holderGuid)
    {
        Player* holder = PlayerOf(bot, holderGuid);
        Player* tank = PlayerOf(bot, state.mdDuty.begin()->second);
        if (KeepsDuty(holder, tank, ObjectAccessor::GetCreature(*bot, state.mdAdd), state, now, timedOut))
            return;

        state.mdDuty.erase(holderGuid);
        state.mdAdd.Clear();
    }

    Creature* add = nullptr;
    for (Creature* candidate : entrance)
        if (!state.entranceHeld.count(candidate->GetGUID()) && state.entranceTank.count(candidate->GetGUID()) &&
            (!add || candidate->GetGUID() < add->GetGUID()))
            add = candidate;

    if (!add)
        return;

    Player* hunter = nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        if (member->getClass() != CLASS_HUNTER || !IsDutyBot(member) || IsDominated(member) ||
            (timedOut && member->GetGUID() == holderGuid) || !MisdirectReady(member) ||
            state.mdSide.count(member->GetGUID()) || LdwShadeLeadMs(member, state).has_value())
            continue;

        if (!hunter || member->GetExactDist2d(add) < hunter->GetExactDist2d(add))
            hunter = member;
    }

    if (!hunter)
        return;

    state.mdDuty[hunter->GetGUID()] = state.entranceTank.find(add->GetGUID())->second;
    state.mdAdd = add->GetGUID();
    state.mdSince = now;
}

Player* EntranceReserve(Player* bot)
{
    if (!IsRaid25Man(bot))
        return nullptr;

    Player* reserve = nullptr;
    for (Player* member : MembersOnMap(bot))
        if (member->getClass() == CLASS_HUNTER && IsDutyBot(member) && !IsDominated(member) &&
            member->HasSpell(SPELL_LDW_MISDIRECTION) && (!reserve || member->GetGUID() < reserve->GetGUID()))
            reserve = member;

    return reserve;
}

bool MisdirectionKept(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = bot->getClass() == CLASS_HUNTER ? LiveState(botAI) : nullptr;
    if (!state || state->addTank.IsEmpty() || state->herTank.IsEmpty() || EntranceReserve(bot) != bot)
        return false;

    return LdwTwoFanaticsDue(*state, LDW_MD_COOLDOWN_MS) ||
           std::any_of(state->adds.begin(), state->adds.end(),
                       [bot, state](ObjectGuid guid)
                       { return LdwFreshFanatic(*state, ObjectAccessor::GetCreature(*bot, guid)); });
}

bool KeepsSideDuty(Player* bot, LdwState const& state, ObjectGuid hunterGuid, ObjectGuid tankGuid, uint32 now)
{
    Player* holder = PlayerOf(bot, hunterGuid);
    Player* tank = PlayerOf(bot, tankGuid);
    auto const add = state.mdSideAdd.find(hunterGuid);
    auto const since = state.mdSideSince.find(hunterGuid);
    Creature* unit = add != state.mdSideAdd.end() ? ObjectAccessor::GetCreature(*bot, add->second) : nullptr;
    if (!holder || IsDominated(holder) || !tank || IsDominated(tank) || !unit || !unit->IsAlive() ||
        since == state.mdSideSince.end())
        return false;

    if (Misdirecting(holder))
        return true;

    if (tankGuid == state.addTank && HeldByTank(unit))
        return false;

    return getMSTimeDiff(since->second, now) <= LDW_MD_DUTY_TIMEOUT_MS && MisdirectReady(holder);
}

bool NeedsAddTankMisdirect(Player* bot, LdwState const& state, Player* addTank, Creature* add)
{
    PlayerbotAI* addTankAI = GET_PLAYERBOT_AI(addTank);
    if (!addTankAI || add->GetEntry() != NPC_LDW_CULT_FANATIC || HeldByTank(add) || !LdwWaveAdd(state, add))
        return false;

    if (!LdwFreshFanatic(state, add))
        return true;

    auto const fanatics = std::count_if(state.adds.begin(), state.adds.end(),
                                        [bot, &state](ObjectGuid guid)
                                        {
                                            Creature* other = ObjectAccessor::GetCreature(*bot, guid);
                                            return other && other->IsAlive() &&
                                                   other->GetEntry() == NPC_LDW_CULT_FANATIC &&
                                                   LdwWaveAdd(state, other);
                                        });
    return fanatics > 1 && (!EncounterHelpers::ClassTauntReady(addTankAI) || CurrentTarget(addTankAI) != add);
}

void UpdateSideMisdirects(Player* bot, Creature* boss, LdwState& state, uint32 now)
{
    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    Player* const addTank = barrier ? nullptr : PlayerOf(bot, state.addTank);
    std::vector<ObjectGuid> done;
    for (auto const& [hunter, tank] : state.mdSide)
        if ((!barrier && tank != state.addTank) || !KeepsSideDuty(bot, state, hunter, tank, now))
            done.push_back(hunter);

    for (ObjectGuid const& hunter : done)
    {
        state.mdSide.erase(hunter);
        state.mdSideAdd.erase(hunter);
        state.mdSideSince.erase(hunter);
    }

    if (!barrier && !addTank)
        return;

    std::vector<Player*> const tanks = BotTanks(bot);
    auto sideTank = [boss, &tanks](Unit* victim)
    {
        Player* tank = victim && victim->IsPlayer() ? victim->ToPlayer() : nullptr;
        LdwTankJob const job = tank ? LdwJobOf(tank, boss, tanks) : LdwTankJob::Any;
        return job == LdwTankJob::Low || job == LdwTankJob::High ? tank : nullptr;
    };
    auto dutyOn = [&state](ObjectGuid add)
    {
        return std::any_of(state.mdSideAdd.begin(), state.mdSideAdd.end(),
                           [add](auto const& duty) { return duty.second == add; }) ||
               state.mdAdd == add;
    };

    Player* const reserve = barrier ? EntranceReserve(bot) : nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        if (member->getClass() != CLASS_HUNTER || member == reserve || !IsDutyBot(member) || IsDominated(member) ||
            state.mdDuty.count(member->GetGUID()) || state.mdSide.count(member->GetGUID()) ||
            !MisdirectReady(member) || LdwShadeLeadMs(member, state).has_value())
            continue;

        Creature* pick = nullptr;
        Player* pickTank = nullptr;
        float pickShare = -1.0f;
        for (ObjectGuid const& guid : state.adds)
        {
            Creature* add = ObjectAccessor::GetCreature(*bot, guid);
            if (!add || !add->IsAlive() || !LdwHitsHard(add))
                continue;

            Player* tank = barrier ? sideTank(add->GetVictim())
                                   : (NeedsAddTankMisdirect(bot, state, addTank, add) ? addTank : nullptr);
            if (!tank || dutyOn(guid) || member->GetExactDist2d(add) > LDW_MD_SHOT_REACH ||
                !member->IsWithinLOSInMap(add) || LdwCappedOnAdd(member, add, true))
                continue;

            float const share = LdwPullShare(add, tank);
            if (share > pickShare)
            {
                pick = add;
                pickTank = tank;
                pickShare = share;
            }
        }

        if (!pick)
            continue;

        state.mdSide[member->GetGUID()] = pickTank->GetGUID();
        state.mdSideAdd[member->GetGUID()] = pick->GetGUID();
        state.mdSideSince[member->GetGUID()] = now;
    }
}
}

void LdwUpdatePickup(Player* bot, Creature* boss, LdwState& state)
{
    Unit* victim = boss->GetVictim();
    if (boss->HasAura(SPELL_LDW_MANA_BARRIER) || (victim && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer())))
    {
        state.pickup = ObjectGuid::Empty;
        return;
    }

    std::vector<Player*> const tanks = BotTanks(bot);
    ObjectGuid const latched = state.pickup;
    if (std::any_of(tanks.begin(), tanks.end(), [latched](Player* tank) { return tank->GetGUID() == latched; }))
        return;

    Player* pick = LdwPickupCandidate(bot, boss, state);
    state.pickup = pick ? pick->GetGUID() : ObjectGuid::Empty;
}

Player* LdwPickupCandidate(Player* bot, Creature* boss, LdwState const& state)
{
    std::vector<Player*> const tanks = BotTanks(bot);
    return tanks.size() >= 3 ? tanks[2] : FewestAddsTank(bot, tanks, state, boss);
}

void LdwUpdateFanaticShare(Player* bot, Creature* boss, LdwState& state)
{
    std::vector<Player*> const tanks = BotTanks(bot);
    bool const sharing = boss->HasAura(SPELL_LDW_MANA_BARRIER) && tanks.size() >= 3;
    for (auto it = state.fanaticTank.begin(); it != state.fanaticTank.end();)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, it->first);
        bool const ownerFits = std::any_of(tanks.begin(), tanks.end(),
                                           [&it](Player* tank) { return tank->GetGUID() == it->second; });
        it = sharing && add && add->IsAlive() && ownerFits ? std::next(it) : state.fanaticTank.erase(it);
    }

    if (!sharing)
        return;

    auto fanaticsOf = [bot, &state](Player* tank)
    {
        size_t count = 0;
        for (ObjectGuid const& guid : state.adds)
        {
            Creature* add = ObjectAccessor::GetCreature(*bot, guid);
            if (!add || !add->IsAlive() || !LdwHitsHard(add))
                continue;

            auto const owner = state.fanaticTank.find(guid);
            bool const owned = owner != state.fanaticTank.end() && owner->second == tank->GetGUID() && !HeldByTank(add);
            if (add->GetVictim() == tank || owned)
                ++count;
        }
        return count;
    };

    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || !add->IsAlive() || add->GetEntry() != NPC_LDW_CULT_FANATIC || FromEntrance(add) ||
            state.fanaticTank.count(guid) || HeldByTank(add))
            continue;

        Player* sideTank = tanks[add->GetPositionY() < boss->GetPositionY() ? 0 : 1];
        Player* spare = tanks[2];
        state.fanaticTank[guid] = (fanaticsOf(spare) < fanaticsOf(sideTank) ? spare : sideTank)->GetGUID();
    }
}

ObjectGuid LdwFanaticOwner(LdwState const& state, ObjectGuid add)
{
    auto const owner = state.fanaticTank.find(add);
    return owner != state.fanaticTank.end() ? owner->second : ObjectGuid::Empty;
}

Unit* LdwLooseAddToTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsTankPlayer(bot))
        return nullptr;

    Unit* pick = LdwTarget(botAI);
    Creature* boss = LdwBoss(botAI);
    if (!pick || !boss || pick == boss || pick->GetVictim() == bot || LdwTankKeeps(pick, boss, BotTanks(bot)))
        return nullptr;

    return bot->GetExactDist2d(pick) <= LDW_TAUNT_RANGE && EncounterHelpers::ClassTauntReady(botAI) ? pick : nullptr;
}

bool LdwSwapTaunt(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || IsHeroic(bot) || boss->HasAura(SPELL_LDW_MANA_BARRIER) || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    Unit* victim = boss->GetVictim();
    if (!victim || victim == bot)
        return false;

    std::vector<Player*> const tanks = BotTanks(bot);
    bool const victimIsTank = victim->IsPlayer() && IsTankPlayer(victim->ToPlayer());
    bool const onAddTank = victimIsTank && LdwJobOf(victim->ToPlayer(), boss, tanks) == LdwTankJob::Adds;
    if (victimIsTank && !onAddTank && TouchStacks(victim) < LDW_SWAP_STACKS)
        return false;

    uint8 const maxStacks = !victimIsTank ? std::numeric_limits<uint8>::max()
                            : onAddTank   ? static_cast<uint8>(LDW_SWAP_STACKS - 1)
                                          : uint8(0);
    auto canTake = [boss, maxStacks, &tanks](Player* tank)
    {
        PlayerbotAI* tankAI = GET_PLAYERBOT_AI(tank);
        return tankAI && LdwJobOf(tank, boss, tanks) != LdwTankJob::Adds && TouchStacks(tank) <= maxStacks &&
               tank->GetExactDist2d(boss) <= LDW_TAUNT_RANGE && EncounterHelpers::ClassTauntReady(tankAI);
    };
    auto before = [](Player* a, Player* b)
    {
        uint8 const stacksA = TouchStacks(a);
        uint8 const stacksB = TouchStacks(b);
        return stacksA != stacksB ? stacksA < stacksB : a->GetGUID() < b->GetGUID();
    };

    if (!canTake(bot))
        return false;

    for (Player* tank : tanks)
        if (tank != bot && tank != victim && before(tank, bot) && canTake(tank))
            return false;

    return true;
}

Player* LdwRedirectTank(PlayerbotAI* botAI)
{
    Player* entranceTank = nullptr;
    if (LdwMisdirectDuty(botAI, entranceTank))
        return entranceTank;

    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || boss->HasAura(SPELL_LDW_MANA_BARRIER) || MisdirectionKept(botAI))
        return nullptr;

    Unit* victim = boss->GetVictim();
    if (victim && victim != bot && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer()))
        return victim->ToPlayer();

    LdwState const* state = LiveState(botAI);
    if (Player* pickup = state ? PlayerOf(bot, state->pickup) : nullptr)
        return pickup != bot ? pickup : nullptr;

    Player* mainTank = EncounterHelpers::GetGroupMainTank(bot);
    return mainTank != bot ? mainTank : nullptr;
}

bool LdwDoorStand(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    LdwTankJob const job = LdwJobOf(bot, boss, BotTanks(bot));
    bool standing = false;
    std::string name = "none";
    if (job == LdwTankJob::Low || job == LdwTankJob::High || job == LdwTankJob::Spare)
    {
        Unit* pick = LdwTarget(botAI);
        standing = !pick || pick == boss || pick->GetVictim() == bot;
        if (standing)
        {
            spot = job == LdwTankJob::Spare ? LDW_FROST_TRAP_SPOT
                                            : LDW_FRONT_SIDE_STANDS[job == LdwTankJob::High ? 1 : 0];
            name = job == LdwTankJob::Spare ? "front" : (job == LdwTankJob::High ? "front high" : "front low");
        }
    }
    else if (LdwState const* state = LiveState(botAI))
    {
        standing = state->addTank == bot->GetGUID() && !state->addTankStand.empty() && boss->GetVictim() != bot;
        if (standing)
        {
            spot = state->addTankSpot;
            name = state->addTankStand;
        }
    }

    RaidObs::NoteDerived(bot, "ldw.door", name);
    return standing;
}

bool LdwDoorWalkStale(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->isMoving() || !IsTankPlayer(bot) || !LdwBoss(botAI))
        return false;

    LastMovement const& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    if (!last.msTime || last.lastMoveShort.GetMapId() != bot->GetMapId())
        return false;

    Position const booked(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY(), last.lastMoveShort.GetPositionZ());
    auto bookedAt = [&booked](Position const& stand) { return booked.GetExactDist2d(stand) <= LDW_STAND_BOOKED; };
    LdwState const* state = LiveState(botAI);
    bool const standWalk = bookedAt(LDW_FROST_TRAP_SPOT) ||
                           std::any_of(std::begin(LDW_FRONT_SIDE_STANDS), std::end(LDW_FRONT_SIDE_STANDS), bookedAt) ||
                           (state && !LdwIsEmpty(state->addTankSpot) && bookedAt(state->addTankSpot));
    if (!standWalk || LdwKitesDeformed(botAI))
        return false;

    Position spot;
    return !LdwDoorStand(botAI, spot);
}

bool LdwDoorWalk(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!LdwDoorStand(botAI, spot) || bot->GetExactDist2d(spot) <= LDW_DOOR_ARRIVED || LdwKitesDeformed(botAI))
        return false;

    return PathClear(botAI, spot);
}

bool LdwPickupNitroDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state || state->pickup.Get() != bot->GetGUID() || bot->GetExactDist2d(boss) <= LDW_NITRO_WALK)
        return false;

    Unit* victim = boss->GetVictim();
    return !(victim && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer())) &&
           EncounterHelpers::NitroBoostsReady(bot);
}

bool LdwTakeoverWindow(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LdwBoss(botAI) ? LiveState(botAI) : nullptr;
    bool const window = state && IsDutyBot(bot) && IsTankPlayer(bot) && state->herTank == bot->GetGUID() &&
                        getMSTimeDiff(state->herTankMs, getMSTime()) <= LDW_TAKEOVER_MS;
    RaidObs::NoteDerived(bot, "ldw.takeover", window ? "1" : "0");
    return window;
}

bool LdwHoldsTankCooldowns(PlayerbotAI* botAI) { return LdwBoss(botAI) && !LdwTakeoverWindow(botAI); }

char const* LdwTakeoverCooldown(PlayerbotAI* botAI)
{
    if (!LdwTakeoverWindow(botAI))
        return nullptr;

    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    for (std::string const& name : LdwTankDamageCooldowns())
    {
        Unit* target = name == "dancing rune weapon" ? static_cast<Unit*>(boss) : bot;
        if (target && botAI->CanCastSpell(name, target))
            return name.c_str();
    }

    return nullptr;
}

std::vector<std::string> const& LdwTankDamageCooldowns()
{
    static std::vector<std::string> const names = {"avenging wrath", "berserk", "dancing rune weapon", "berserking",
                                                   "blood fury"};
    return names;
}

bool LdwDragsToCenter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    bool const dragging = boss && IsDutyBot(bot) && IsTankPlayer(bot) && !IsDominated(bot) &&
                          !boss->HasAura(SPELL_LDW_MANA_BARRIER) && boss->GetVictim() == bot;
    RaidObs::NoteDerived(bot, "ldw.center", dragging ? "1" : "0");
    return dragging;
}

bool LdwCenterWalk(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!LdwDragsToCenter(botAI) || bot->GetExactDist2d(LDW_ROOM_CENTER) <= LDW_CENTER_ARRIVED)
        return false;

    spot = LDW_ROOM_CENTER;
    return PathClear(botAI, spot);
}

bool LdwHoldsDoor(PlayerbotAI* botAI)
{
    Position spot;
    return LdwDoorStand(botAI, spot);
}

bool LdwKeepsMisdirection(PlayerbotAI* botAI)
{
    Creature* boss = LdwBoss(botAI);
    return boss && (boss->HasAura(SPELL_LDW_MANA_BARRIER) || MisdirectionKept(botAI));
}

void LdwUpdateMisdirect(PlayerbotAI* botAI, Creature* boss, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.mdUpdatedMs && getMSTimeDiff(state.mdUpdatedMs, now) < LDW_MD_UPDATE_MS)
        return;
    state.mdUpdatedMs = now;

    UpdateEntranceMisdirect(botAI, boss, state, now);
    UpdateSideMisdirects(botAI->GetBot(), boss, state, now);
}

Unit* LdwMisdirectDuty(PlayerbotAI* botAI, Player*& tank)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_HUNTER)
        return nullptr;

    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->mdDuty.find(bot->GetGUID());
    if (duty != state->mdDuty.end())
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, state->mdAdd);
        tank = PlayerOf(bot, duty->second);
        return tank && add && add->IsAlive() ? add : nullptr;
    }

    auto const side = state->mdSide.find(bot->GetGUID());
    auto const sideAdd = state->mdSideAdd.find(bot->GetGUID());
    if (side == state->mdSide.end() || sideAdd == state->mdSideAdd.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, sideAdd->second);
    tank = PlayerOf(bot, side->second);
    return tank && add && add->IsAlive() ? add : nullptr;
}
}
