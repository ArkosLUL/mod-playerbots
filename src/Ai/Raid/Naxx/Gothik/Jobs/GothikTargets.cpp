/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikTargets.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"
#include <algorithm>
#include <tuple>

namespace NaxxGothik
{
namespace
{
constexpr float GATE_REACH = 10.0f;
constexpr float KNIGHT_CLEAR = 9.0f;
constexpr float TAUNT_YARDS = 30.0f;
constexpr uint32 OTHER_TANK_MS = 5000;

bool GateLets(Player* bot, Creature* unit) { return ViewOf(bot).gateOpen || OnDeadSide(unit) == OnDeadSide(bot); }

bool InWalkReach(Player* bot, Creature* add)
{
    FightView const& view = ViewOf(bot);
    if (!GateLets(bot, add) || (view.down && !IsFightingAdd(add)))
        return false;

    return view.down || !view.gateOpen || add->GetPositionY() <= GATE_Y + GATE_REACH;
}

bool MayPick(Player* bot, Creature* add)
{
    FightView const& view = ViewOf(bot);
    if (StandsOff(bot))
        return GateLets(bot, add) && (!view.down || IsFightingAdd(add)) && InSpellRange(bot, add) &&
               bot->IsWithinLOSInMap(add);

    return InWalkReach(bot, add) &&
           std::none_of(view.livingKnights.begin(), view.livingKnights.end(), [add](Creature* knight)
                        { return Distance(At(knight), At(add)) <= KNIGHT_CLEAR; });
}

Creature* HeldPick(GothikState const& state, Player* bot)
{
    std::vector<Creature*> const& adds = ViewOf(bot).adds;
    auto const pick = state.picks.find(bot->GetGUID());
    auto const held = std::find_if(adds.begin(), adds.end(), [&](Creature* add)
                                   { return pick != state.picks.end() && add->GetGUID() == pick->second; });
    return held != adds.end() && IsFightingAdd(*held) ? *held : nullptr;
}

Creature* DamagePick(GothikState const& state, Player* bot)
{
    Creature* held = HeldPick(state, bot);
    if (held && MayPick(bot, held))
        return held;

    return Lowest(ViewOf(bot).adds, [bot](Creature* add) { return MayPick(bot, add); },
                  [bot](Creature* add) {
                      return std::make_tuple(!IsFightingAdd(add), -RowOf(add).priority, Distance(At(bot), At(add)));
                  });
}

bool IsLoose(Creature const* add)
{
    Player* holder = HeldBy(add);
    return !holder || !PlayerbotAI::IsTank(holder);
}

bool IsHisJob(Player* bot, Creature* add)
{
    AddKind const kind = RowOf(add).kind;
    std::vector<Player*> const& tanks = ViewOf(bot).tanks;
    auto const isJobOf = [&](Player* tank)
    { return tanks.size() < 2 || (kind == AddKind::Knight) != (tanks.front() == tank); };
    if (kind == AddKind::Trainee || !isJobOf(bot))
        return false;

    Player* holder = HeldBy(add);
    bool const otherTankHasIt = holder && holder != bot && PlayerbotAI::IsTank(holder);
    return !otherTankHasIt || (IsDutyBot(holder) && !isJobOf(holder));
}

Creature* TankPick(GothikState const& state, Player* bot)
{
    std::vector<Creature*> const& adds = ViewOf(bot).adds;
    Creature* job = NearestTo(bot, adds, [bot](Creature* add)
                              { return InWalkReach(bot, add) && IsHisJob(bot, add) && IsOnOther(add, bot); });
    if (job)
        return job;

    Creature* loose = state.pile ? NearestTo(bot, adds, [bot](Creature* add)
                                             { return InWalkReach(bot, add) && IsOnOther(add, bot) && IsLoose(add); })
                                 : nullptr;
    if (loose)
        return loose;

    Creature* held = HeldPick(state, bot);
    if (held && InWalkReach(bot, held))
        return held;

    return Lowest(adds, [bot](Creature* add) { return InWalkReach(bot, add) && IsFightingAdd(add); },
                  [bot](Creature* add) {
                      return std::make_tuple(IsOnOther(add, bot), -RowOf(add).priority, Distance(At(bot), At(add)));
                  });
}

bool IsHisLanding(Player* bot)
{
    GothikState const& state = GothikStateOf(bot);
    return SideTank(ViewOf(bot), state.deadSide) == bot || getMSTimeDiff(state.landedMs, getMSTime()) >= OTHER_TANK_MS;
}

Unit* PickTarget(GothikState const& state, Player* bot)
{
    Creature* const boss = IsDown(bot) && GateLets(bot, ViewOf(bot).boss) ? ViewOf(bot).boss : nullptr;
    bool const isTank = PlayerbotAI::IsTank(bot);
    Unit* skull = isTank ? nullptr : GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (skull && (skull == boss || skull != ViewOf(bot).boss))
        return skull;

    if (boss && !state.addsFirst)
        return boss;

    Creature* add = isTank ? TankPick(state, bot) : DamagePick(state, bot);
    return add ? add : boss;
}
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool IsOnOther(Creature const* add, Player const* tank)
{
    return IsFightingAdd(add) && add->GetVictim() != tank;
}

Unit* GothikTarget(Player* bot)
{
    GothikState const& state = GothikStateOf(bot);
    auto const pick = state.picks.find(bot->GetGUID());
    if (pick == state.picks.end())
        return nullptr;

    FightView const& view = ViewOf(bot);
    if (view.boss && view.boss->GetGUID() == pick->second)
        return view.boss;

    auto const add = std::find_if(view.adds.begin(), view.adds.end(),
                                  [&pick](Creature* each) { return each->GetGUID() == pick->second; });
    return add == view.adds.end() ? nullptr : *add;
}

Unit* UnitToTaunt(Player* bot)
{
    if (!PlayerbotAI::IsTank(bot))
        return nullptr;

    Unit* target = GothikTarget(bot);
    if (!target || !target->GetVictim() || target->GetVictim() == bot || Distance(At(bot), At(target)) > TAUNT_YARDS)
        return nullptr;

    Creature* taunted = target->ToCreature();
    bool const wanted = taunted == ViewOf(bot).boss
                            ? IsLoose(taunted) && IsHisLanding(bot)
                            : IsHisJob(bot, taunted) || (GothikStateOf(bot).pile && IsLoose(taunted));
    return wanted && EncounterHelpers::ClassTauntReady(AiOf(bot)) ? target : nullptr;
}

void UpdatePick(GothikState& state, Player* bot)
{
    Unit* target = PicksTarget(bot) ? PickTarget(state, bot) : nullptr;
    if (target)
        state.picks[bot->GetGUID()] = target->GetGUID();
    else
        state.picks.erase(bot->GetGUID());

    NoteDerivedUnit(bot, "gothik.target", "", target);
}

void LetGo(Player* bot)
{
    if (IsDutyBot(bot) && PicksTarget(bot) && !GothikTarget(bot) && CurrentTargetOf(bot))
        EncounterHelpers::StandDown(AiOf(bot));
}
}
