/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FourHorsemenTanks.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "FourHorsemenBaiters.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxFourHorsemen
{
namespace
{
constexpr Point BARON_TANK_PLACE = {2589.0f, -2968.0f};
constexpr float LOOSE_TAUNT_YARDS = 30.0f;
constexpr float RELIEF_TAUNT_YARDS = 8.0f;

constexpr uint32 RELIEF_MARKS = 4;
constexpr uint32 BUTTON_MARKS = 3;
constexpr uint32 BAITER_MARKS = 3;
constexpr uint32 HEALER_MARKS = 5;
constexpr float BARON_LOW_PCT = 20.0f;

constexpr uint32 TANKS_HOLD_MOST_MS = 15000;
constexpr float STACK_SHIFT = 1.0f;
constexpr float STACK_REACH = 6.0f;

Player* PlayersHold(Creature* boss)
{
    Player* holder = boss ? HeldBy(boss) : nullptr;
    return holder && PlayerbotAI::IsTank(holder) && !IsDutyBot(holder) ? holder : nullptr;
}

Player* FirstTankBut(FightView const& view, Player* other)
{
    return Lowest(view.tanks, [other](Player* tank) { return tank != other; }, [](Player*) { return 0; });
}

bool HeldByTank(Creature* boss)
{
    Player* holder = boss ? HeldBy(boss) : nullptr;
    return !boss || (holder && PlayerbotAI::IsTank(holder));
}

Player* BaronTankNow(HorsemenState& state, Player* bot, Player* thaneTank)
{
    FightView const& view = ViewOf(bot);
    if (Player* player = PlayersHold(view.baron))
        return player;

    auto const known = std::find_if(view.tanks.begin(), view.tanks.end(),
                                    [&state](Player* tank) { return tank->GetGUID() == state.baronTank.Get(); });
    Player* owner = known == view.tanks.end() || *known == thaneTank ? nullptr : *known;
    if (!owner || view.thane)
        return owner ? owner : FirstTankBut(view, view.tanks.size() > 1 ? thaneTank : nullptr);

    Player* relief = Lowest(view.tanks,
                            [&](Player* tank) { return tank != owner && IsDutyBot(tank) && !MarksOf(tank, view.baron); },
                            [](Player*) { return 0; });
    if (!relief || (state.baronHandedOver && MarksOf(owner, view.baron) < RELIEF_MARKS))
        return owner;

    state.baronHandedOver = true;
    return relief;
}

void UpdateStack(HorsemenState& state, Creature* thane)
{
    Player* tank = thane ? HeldBy(thane) : nullptr;
    if (tank && PlayerbotAI::IsTank(tank) && !thane->isMoving() && Distance(At(thane), At(tank)) <= STACK_REACH &&
        Distance(At(thane), state.stack.at) > STACK_SHIFT)
        state.stack = {At(thane), Bearing(At(thane), At(tank))};
}

Creature* BaitOrSir(Player* baiter, FightView const& view)
{
    Creature* bait = BaitOf(baiter);
    return bait ? bait : view.sir;
}

bool BaiterMayRest(HorsemenState const& state, Player* baiter, FightView const& view)
{
    Creature* bait = BaitOrSir(baiter, view);
    return !bait || (state.filler.Get() != baiter->GetGUID() && IsHeldByAnother(state, baiter, bait));
}

bool LeavesMarks(HorsemenState const& state, Player* member, FightView const& view)
{
    if (PlayerbotAI::IsTank(member))
        return view.baron && !view.thane && state.baronTank.Get() != member->GetGUID() &&
               HeldBy(view.baron) != member;

    if (SeatOf(state, member))
        return MarksOf(member, BaitOrSir(member, view)) >= BAITER_MARKS && BaiterMayRest(state, member, view);

    if (!view.baron || !PlayerbotAI::IsHeal(member) || MarksOf(member, view.baron) < HEALER_MARKS ||
        view.baron->GetHealthPct() <= BARON_LOW_PCT)
        return false;

    std::vector<Player*> const raid = LivingRaiders(member);
    return std::none_of(raid.begin(), raid.end(), [&state](Player* other)
                        { return PlayerbotAI::IsHeal(other) && state.resting.count(other->GetGUID()); });
}

uint32 LivingMarks(Player* member, FightView const& view)
{
    return MarksOf(member, view.thane) + MarksOf(member, view.baron) + MarksOf(member, view.lady) +
           MarksOf(member, view.sir);
}

bool RestIsOver(HorsemenState const& state, Player* member, FightView const& view)
{
    if (SeatOf(state, member) && !BaiterMayRest(state, member, view))
        return true;

    return !LivingMarks(member, view) && !LeavesMarks(state, member, view);
}

bool NeedsButton(Player* tank)
{
    Creature* baron = ViewOf(tank).baron;
    return baron && HeldBy(baron) == tank && MarksOf(tank, baron) >= BUTTON_MARKS;
}
}

Creature* OwnBoss(Player* bot)
{
    HorsemenState const& state = HorsemenStateOf(bot);
    FightView const& view = ViewOf(bot);
    if (view.thane && state.thaneTank.Get() == bot->GetGUID())
        return view.thane;

    return state.baronTank.Get() == bot->GetGUID() ? view.baron : nullptr;
}

std::optional<Stand> TankPlace(Player* bot)
{
    Creature* boss = OwnBoss(bot);
    if (!boss || (boss->GetVictim() && boss->GetVictim() != bot))
        return std::nullopt;

    return OnFloor(boss == ViewOf(bot).thane ? THANE_TANK_PLACE : BARON_TANK_PLACE);
}

bool LeavesTaunts(Player* bot) { return InStage(bot, Stage::Front) && PlayerbotAI::IsTank(bot) && !OwnBoss(bot); }

Unit* BaronToTaunt(Player* bot)
{
    Creature* baron = ViewOf(bot).baron;
    if (!baron || OwnBoss(bot) != baron || !baron->GetVictim() || baron->GetVictim() == bot)
        return nullptr;

    float const yards = HeldByTank(baron) ? RELIEF_TAUNT_YARDS : LOOSE_TAUNT_YARDS;
    return Distance(At(bot), At(baron)) <= yards && EncounterHelpers::ClassTauntReady(AiOf(bot)) ? baron : nullptr;
}

uint32 TankButton(Player* bot, char const* note)
{
    return Fighting(bot) && NeedsButton(bot) ? NextTankDefensive(AiOf(bot), bot, note) : 0;
}

void UpdateTanks(HorsemenState& state, Player* bot, uint32 now)
{
    FightView const& view = ViewOf(bot);
    Player* thaneTank = PlayersHold(view.thane);
    if (view.thane && !thaneTank)
        thaneTank = FirstTankBut(view, PlayersHold(view.baron));

    Player* baronTank = view.baron ? BaronTankNow(state, bot, thaneTank) : nullptr;
    state.thaneTank = thaneTank ? thaneTank->GetGUID() : ObjectGuid::Empty;
    state.baronTank = baronTank ? baronTank->GetGUID() : ObjectGuid::Empty;
    state.tanksHold = state.tanksHold || view.stage != Stage::Front ||
                      getMSTimeDiff(state.fightStartMs, now) >= TANKS_HOLD_MOST_MS ||
                      (HeldByTank(view.thane) && HeldByTank(view.baron));
    UpdateStack(state, view.thane);

    if (baronTank && !IsDutyBot(baronTank) && NeedsButton(baronTank))
        CallHumanTankDefensive(bot, baronTank, ReadyTankDefensiveSpell(baronTank, false, 0, 0), 0, "Mark",
                               "horsemen.humancall");
}

void UpdateRests(HorsemenState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    std::vector<ObjectGuid> const known(state.resting.begin(), state.resting.end());
    for (ObjectGuid const guid : known)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, guid);
        if (!member || !member->IsAlive() || RestIsOver(state, member, view))
            state.resting.erase(guid);
    }

    for (Player* member : LivingRaiders(bot))
        if (IsDutyBot(member) && !state.resting.count(member->GetGUID()) && LeavesMarks(state, member, view))
            state.resting.insert(member->GetGUID());
}
}
