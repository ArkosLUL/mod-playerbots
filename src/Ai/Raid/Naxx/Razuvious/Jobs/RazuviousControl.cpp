/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousControl.h"
#include "AiFactory.h"
#include "Creature.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <array>
#include <tuple>

namespace NaxxRazuvious
{
namespace
{
constexpr uint32 SPELL_MIND_CONTROL = 605;

constexpr std::array<Point, SEATS> STAGE_PLACES = {{{2729.0f, -3097.5f}, {2729.0f, -3101.0f}}};
constexpr Point PRIEST_PLACE = {2735.0f, -3099.3f};
constexpr float CAST_YARDS = 22.0f;
constexpr float STEP_YARDS = 19.0f;
constexpr float PRIEST_TOLERANCE = 3.0f;
constexpr float CRYSTAL_TOLERANCE = 3.0f;
constexpr uint32 PLAYER_GRACE_MS = 10000;

bool CastsControl(Player* priest)
{
    for (CurrentSpellTypes const slot : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
        if (Spell const* cast = priest->GetCurrentSpell(slot); cast && cast->GetSpellInfo()->Id == SPELL_MIND_CONTROL)
            return true;

    return false;
}

bool CanCastControl(Player* priest)
{
    if (priest->getClass() != CLASS_PRIEST || !priest->HasSpell(SPELL_MIND_CONTROL))
        return false;

    SpellInfo const* control = sSpellMgr->AssertSpellInfo(SPELL_MIND_CONTROL);
    return static_cast<int32>(priest->GetPower(POWER_MANA)) >= control->CalcPowerCost(priest, control->GetSchoolMask());
}

uint32 PriestRank(Player* priest)
{
    uint8 const tree = AiFactory::GetPlayerSpecTab(priest);
    return tree == PRIEST_TAB_SHADOW ? 0 : tree == PRIEST_TAB_HOLY ? 1 : 2;
}

uint32 CrystalRank(std::vector<Player*> const& tanks, Player* member)
{
    uint32 const place = std::find(tanks.begin(), tanks.end(), member) - tanks.begin();
    if (place < tanks.size())
        return place;

    return tanks.size() + (PlayerbotAI::IsHeal(member) ? 2 : PlayerbotAI::IsRanged(member) ? 1 : 0);
}

bool MayControl(Player* bot, Player* member)
{
    return IsDutyBot(member) && member->IsAlive() && (!IsRaid25Man(bot) || CanCastControl(member));
}

std::vector<Player*> Candidates(Player* bot, std::vector<Player*> const& tanks)
{
    std::vector<Player*> members = LivingRaiders(bot);
    std::erase_if(members, [bot](Player* member) { return !MayControl(bot, member); });
    auto const key = [&tanks, byPriest = IsRaid25Man(bot)](Player* member)
    { return std::make_tuple(byPriest ? PriestRank(member) : CrystalRank(tanks, member), member->GetGUID()); };
    std::sort(members.begin(), members.end(), [&key](Player* lhs, Player* rhs) { return key(lhs) < key(rhs); });
    return members;
}

std::optional<std::size_t> SeatOf(RazuviousState const& state, ObjectGuid guid)
{
    for (std::size_t seat = 0; seat < SEATS; ++seat)
        if (guid && state.Controller(seat).Get() == guid)
            return seat;

    return std::nullopt;
}

bool HoldsStudy(FightView const& view, ObjectGuid holder)
{
    return std::any_of(view.controls.begin(), view.controls.end(),
                       [holder](Control const& control) { return control.holder->GetGUID() == holder; });
}

std::size_t Seated(RazuviousState const& state)
{
    return (state.first.Get() ? 1 : 0) + (state.second.Get() ? 1 : 0);
}

void UpdatePlayerSeats(RazuviousState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    uint32 const now = getMSTime();
    uint32 seats = std::count_if(view.controls.begin(), view.controls.end(),
                                 [](Control const& control) { return !IsDutyBot(control.holder); });
    if (!IsRaid25Man(bot) && getMSTimeDiff(state.fightStartMs, now) < PLAYER_GRACE_MS)
        seats = std::max<uint32>(seats, std::count_if(view.tanks.begin(), view.tanks.end(), [](Player* tank)
                                                      { return tank->IsAlive() && !IsDutyBot(tank); }));

    seats = std::min<uint32>(seats, SEATS);
    if (seats < state.playerSeats.Get() && getMSTimeDiff(state.playerSeatsMs, now) < PLAYER_GRACE_MS)
        return;

    state.playerSeats = seats;
    state.playerSeatsMs = now;
}

void FillSeats(RazuviousState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    for (std::size_t seat = 0; seat < SEATS; ++seat)
    {
        Player* controller = ObjectAccessor::GetPlayer(*bot, state.Controller(seat));
        if (!controller || (!MayControl(bot, controller) && !HoldsStudy(view, controller->GetGUID())))
            state.Controller(seat) = ObjectGuid::Empty;
    }

    std::size_t const wanted = SEATS - state.playerSeats.Get();
    for (std::size_t seat = SEATS; seat-- > 0;)
        if (Seated(state) > wanted && !HoldsStudy(view, state.Controller(seat)))
            state.Controller(seat) = ObjectGuid::Empty;

    if (!IsRaid25Man(bot) && view.crystals.empty())
        return;

    std::vector<Player*> const candidates = Candidates(bot, view.tanks);
    for (std::size_t seat = 0; seat < SEATS; ++seat)
    {
        if (state.Controller(seat).Get() || Seated(state) >= wanted)
            continue;

        auto const next = std::find_if(candidates.begin(), candidates.end(),
                                       [&state](Player* member) { return !SeatOf(state, member->GetGUID()); });
        if (next != candidates.end())
            state.Controller(seat) = (*next)->GetGUID();
    }
}

void UpdatePairs(RazuviousState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    for (Control const& control : view.controls)
        if (std::optional<std::size_t> const seat = SeatOf(state, control.holder->GetGUID()))
            state.Study(*seat) = control.study->GetGUID();

    for (std::size_t seat = 0; seat < SEATS; ++seat)
    {
        Player* controller = ObjectAccessor::GetPlayer(*bot, state.Controller(seat));
        Creature* known = StudyOf(bot, state.Study(seat));
        if (!controller || HoldsStudy(view, controller->GetGUID()) || (known && IsFree(known)))
            continue;

        ObjectGuid const other = state.Study(1 - seat);
        Creature* nearest = NearestTo(controller, view.studies, [other](Creature* study)
                                      { return IsFree(study) && study->GetGUID() != other; });
        state.Study(seat) = nearest ? nearest->GetGUID() : ObjectGuid::Empty;
    }
}

Creature* PairedStudy(Player* bot)
{
    RazuviousState const& state = RazuviousStateOf(bot);
    std::optional<std::size_t> const seat = SeatOf(state, bot->GetGUID());
    Creature* study = seat && !ControlOf(bot) ? StudyOf(bot, state.Study(*seat)) : nullptr;
    return study && IsFree(study) ? study : nullptr;
}

bool InCastReach(Player* bot, Creature* study)
{
    return bot->GetExactDist2d(study) <= CAST_YARDS && bot->IsWithinLOSInMap(study);
}
}

bool IsController(Player* bot)
{
    return Fighting(bot) && SeatOf(RazuviousStateOf(bot), bot->GetGUID()).has_value();
}

bool IsPriestDuty(Player* bot) { return IsController(bot) && IsRaid25Man(bot); }

std::optional<Stand> StagePlace(Player* bot)
{
    if (bot->IsInCombat() || !ControlsStudies(bot))
        return std::nullopt;

    std::vector<Player*> const tanks = TanksOf(bot, nullptr);
    Player* tank = TankAt(tanks, 0);
    if (!tank || tank == bot || !tank->IsInMap(bot) || !IsAtEntrance(tank))
        return std::nullopt;

    std::vector<Player*> const candidates = Candidates(bot, tanks);
    std::size_t const place = std::find(candidates.begin(), candidates.end(), bot) - candidates.begin();
    return place < STAGE_PLACES.size() && place < candidates.size() ? std::optional<Stand>(OnFloor(STAGE_PLACES[place]))
                                                                    : std::nullopt;
}

bool Staged(Player* bot) { return StagePlace(bot).has_value(); }

std::optional<Stand> ControlStand(Player* bot)
{
    if (!IsController(bot) || ControlOf(bot) || CastsControl(bot))
        return std::nullopt;

    if (!IsRaid25Man(bot))
    {
        Creature* crystal = CrystalToUse(bot);
        return crystal ? std::optional<Stand>(Stand{At(crystal), CRYSTAL_TOLERANCE, true, crystal->GetPositionZ()})
                       : std::nullopt;
    }

    Creature* study = PairedStudy(bot);
    if (!study)
        return OnFloor(PRIEST_PLACE, PRIEST_TOLERANCE, true);

    if (InCastReach(bot, study))
        return std::nullopt;

    float const bearing = Bearing(At(study), PRIEST_PLACE);
    return OnFloor(Ahead(At(study), bearing, STEP_YARDS), STAND_TOLERANCE, true);
}

Unit* StudyToControl(Player* bot)
{
    if (!IsPriestDuty(bot) || CastsControl(bot))
        return nullptr;

    Creature* study = PairedStudy(bot);
    return study && InCastReach(bot, study) ? study : nullptr;
}

bool CastControl(Player* bot)
{
    Unit* study = StudyToControl(bot);
    if (study && bot->isMoving())
        bot->StopMoving();

    return study && AiOf(bot)->CastSpell("mind control", study);
}

Creature* CrystalToUse(Player* bot)
{
    std::vector<Creature*> const& crystals = ViewOf(bot).crystals;
    std::optional<std::size_t> const seat = SeatOf(RazuviousStateOf(bot), bot->GetGUID());
    if (!seat || IsRaid25Man(bot) || crystals.empty() || ControlOf(bot))
        return nullptr;

    return crystals[std::min(*seat, crystals.size() - 1)];
}

bool UseCrystal(Player* bot)
{
    Creature* crystal = CrystalToUse(bot);
    Creature* usable = crystal ? bot->GetNPCIfCanInteractWith(crystal->GetGUID(), UNIT_NPC_FLAG_SPELLCLICK) : nullptr;
    if (!usable)
        return false;

    usable->HandleSpellClick(bot);
    return true;
}

void UpdateControllers(RazuviousState& state, Player* bot)
{
    UpdatePlayerSeats(state, bot);
    FillSeats(state, bot);
    UpdatePairs(state, bot);
}
}
