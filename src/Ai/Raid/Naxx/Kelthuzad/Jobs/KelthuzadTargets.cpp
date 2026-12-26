/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadTargets.h"
#include "Action.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidSplash.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>

namespace NaxxKelthuzad
{
std::vector<std::string> const ADDS_PHASE_STOPS = {"shadowfiend",  "raise dead",  "army of the dead",
                                                   "feign death", "invisibility", "vanish"};
std::vector<std::string> const GUARDIAN_AREA_STOPS = {"blizzard", "flamestrike", "hurricane",         "rain of fire",
                                                      "volley",   "mind sear",   "seed of corruption"};

namespace
{
constexpr float MELEE_ADD_YARDS = 20.0f;
constexpr float SOLDIER_NEAR_YARDS = 15.0f;
constexpr float HEALTH_MARGIN_PCT = 10.0f;
constexpr float GUARDIAN_TAUNT_YARDS = 30.0f;
constexpr float TAUNT_SPOT_YARDS = 28.0f;
constexpr float PET_SENT_YARDS = 22.0f;
constexpr float PET_RECALL_YARDS = 26.0f;
constexpr uint32 LONG_COOLDOWN_MS = 120000;

bool NearMiddle(Unit* unit, float yards) { return Distance(MIDDLE, At(unit)) <= yards; }

bool IsPlayersTank(Player* player) { return PlayerbotAI::IsTank(player) && !IsDutyBot(player); }

bool InTauntReach(Player* bot, Unit* guardian) { return Distance(At(bot), At(guardian)) <= GUARDIAN_TAUNT_YARDS; }

bool OnRaider(Unit* guardian)
{
    Player* victim = HeldBy(guardian);
    return victim && !PlayerbotAI::IsTank(victim);
}

Unit* GuardianPick(Player* bot)
{
    auto const& guardians = ViewOf(bot).guardians;
    bool const walks = EncounterHelpers::ClassTauntReady(AiOf(bot));
    auto const held = [bot](Creature* guardian) { return HeldBy(guardian) == bot; };
    auto const hitsRaider = [&](Creature* guardian)
    { return OnRaider(guardian) && (walks || InTauntReach(bot, guardian)); };
    auto const loose = [&](Creature* guardian) { return !held(guardian) && InTauntReach(bot, guardian); };
    Unit* next = NearestOrCurrent(bot, guardians, hitsRaider);
    next = next ? next : NearestOrCurrent(bot, guardians, loose);
    return next ? next : NearestOrCurrent(bot, guardians, held);
}

Unit* TankPick(Player* bot)
{
    if (HoldsGuardians(bot))
        return GuardianPick(bot);

    FightView const& view = ViewOf(bot);
    bool const adds = InAddsPhase(bot);
    if (IsBossTank(bot) && !adds)
        return view.boss;

    auto const& dealt = KelthuzadStateOf(bot).abominationTank;
    auto const mine = [&](Creature* add)
    {
        auto const tank = dealt.find(add->GetGUID());
        return tank != dealt.end() && tank->second == bot->GetGUID() && (!adds || NearMiddle(add, MELEE_ADD_YARDS));
    };
    if (Unit* loose = NearestOrCurrent(bot, view.abominations,
                                       [&](Creature* add) { return mine(add) && HeldBy(add) != bot; }))
        return loose;

    Unit* held = NearestOrCurrent(bot, view.abominations, mine);
    return held || adds ? held : view.boss;
}

Unit* MeleePick(Player* bot)
{
    FightView const& view = ViewOf(bot);
    if (!InAddsPhase(bot))
        return view.boss;

    auto const inReach = [](Creature* add) { return NearMiddle(add, MELEE_ADD_YARDS); };
    Creature* weakest = Lowest(view.abominations, inReach, [](Creature* add) { return add->GetHealthPct(); });
    Unit* current = weakest ? CurrentTargetOf(bot) : nullptr;
    auto const kept = std::find(view.abominations.begin(), view.abominations.end(), current);
    bool const stays = kept != view.abominations.end() && inReach(*kept) &&
                       current->GetHealthPct() <= weakest->GetHealthPct() + HEALTH_MARGIN_PCT;
    return stays ? current : weakest;
}

Unit* ShooterPick(Player* bot)
{
    FightView const& view = ViewOf(bot);
    std::vector<Player*> const raid = LivingRaiders(bot);
    auto const inRange = [bot](Creature* add) { return InSpellRange(bot, add); };
    auto const closesIn = [&](Creature* soldier)
    {
        return inRange(soldier) && std::any_of(raid.begin(), raid.end(), [soldier](Player* member)
                                               { return Distance(At(member), At(soldier)) <= SOLDIER_NEAR_YARDS; });
    };
    if (Unit* soldier = NearestOrCurrent(bot, view.soldiers, closesIn))
        return soldier;

    bool const adds = InAddsPhase(bot);
    auto const& first = adds ? view.weavers : view.soldiers;
    auto const& second = adds ? view.soldiers : view.weavers;
    for (auto const* kind : {&first, &second, &view.abominations})
        if (Unit* add = NearestOrCurrent(bot, *kind, inRange))
            return add;

    return adds ? nullptr : view.boss;
}

Unit* PickFor(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return TankPick(bot);

    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (skull)
        return skull;

    return StandsOff(bot) ? ShooterPick(bot) : MeleePick(bot);
}

bool PetMayGo(Player* bot, Unit* target) { return !InAddsPhase(bot) || NearMiddle(target, PET_SENT_YARDS); }

bool WaitsForGuardians(Player* bot, Action* action, RaidSplashCache& splash)
{
    std::string const name = action->getName();
    if (name == "heroism" || name == "bloodlust" || name == "offensive potion")
        return true;

    RaidSplashCache::Facts& facts = splash.Of(action);
    SpellInfo const* spell = facts.cast ? sSpellMgr->GetSpellInfo(facts.spellId.Get(AiOf(bot), facts.cast)) : nullptr;
    return spell && spell->GetRecoveryTime() > LONG_COOLDOWN_MS;
}
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* KelthuzadTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickFor(bot); });
    NoteDerivedUnit(bot, "kel.target", "", target);
    return target;
}

std::optional<Point> TauntSpot(Player* bot)
{
    Unit* guardian = HoldsGuardians(bot) ? KelthuzadTarget(bot) : nullptr;
    if (!guardian || !OnRaider(guardian) || Distance(GUARDIAN_PLACE, At(guardian)) <= GUARDIAN_TAUNT_YARDS)
        return std::nullopt;

    return Ahead(At(guardian), Bearing(At(guardian), GUARDIAN_PLACE), TAUNT_SPOT_YARDS);
}

bool TargetDue(Player* bot)
{
    Unit* target = KelthuzadTarget(bot);
    return target &&
           (CurrentTargetOf(bot) != target || (PetMayGo(bot, target) && RaidPetOffPick(AiOf(bot), target)));
}

bool TakeTarget(RaidTankAction& action, Player* bot)
{
    Unit* target = KelthuzadTarget(bot);
    if (!target)
        return false;

    if (PetMayGo(bot, target))
        EncounterHelpers::CommandPetAttack(AiOf(bot), target);

    return CurrentTargetOf(bot) != target && action.Attack(target);
}

bool PetsAstray(Player* bot)
{
    return InAddsPhase(bot) &&
           std::any_of(bot->m_Controlled.begin(), bot->m_Controlled.end(),
                       [](Unit* minion)
                       { return !minion->IsTotem() && minion->GetVictim() && !NearMiddle(minion, PET_RECALL_YARDS); });
}

bool RecallPets(Player* bot)
{
    EncounterHelpers::CallBackPets(bot);
    return false;
}

bool HoldsDots(Player* bot) { return Fighting(bot) && !HoldsGuardians(bot); }

bool SparesGuardians(Player* bot) { return !ViewOf(bot).guardians.empty() && !HoldsGuardians(bot); }

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& splash)
{
    BurstHold const hold = KelthuzadStateOf(bot).burstHold;
    return hold != BurstHold::Free && EncounterHelpers::IsDpsCooldownAction(bot, action) &&
           (hold == BurstHold::All || WaitsForGuardians(bot, action, splash));
}

void DealAbominations(KelthuzadEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    Player* const his = InFight(bot) ? TankAt(view.tanks, 0) : nullptr;
    std::vector<Player*> tanks = view.tanks;
    std::erase_if(tanks, [his](Player* tank) { return !IsDutyBot(tank) || tank == his; });
    std::vector<Creature*> adds = view.abominations;
    std::erase_if(adds, [](Creature* add) { return HeldBy(add) && IsPlayersTank(HeldBy(add)); });

    auto& dealt = state.abominationTank;
    std::erase_if(dealt,
                  [&](auto const& row)
                  {
                      return std::none_of(adds.begin(), adds.end(),
                                          [&row](Creature* add) { return add->GetGUID() == row.first; }) ||
                             std::none_of(tanks.begin(), tanks.end(),
                                          [&row](Player* tank) { return tank->GetGUID() == row.second; });
                  });
    for (Creature* add : adds)
    {
        if (dealt.count(add->GetGUID()))
            continue;

        Player* tank = Lowest(tanks, [](Player*) { return true; },
                              [&dealt](Player* player)
                              {
                                  return std::count_if(dealt.begin(), dealt.end(), [player](auto const& row)
                                                       { return row.second == player->GetGUID(); });
                              });
        if (tank)
            dealt[add->GetGUID()] = tank->GetGUID();
    }
}

void PickGuardianTank(KelthuzadEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    auto const spare = [&](Player* tank) { return tank != view.tanks.front(); };
    auto const helps = [&](Player* tank)
    {
        return spare(tank) && IsPlayersTank(tank) &&
               std::any_of(view.guardians.begin(), view.guardians.end(),
                           [tank](Creature* guardian) { return HeldBy(guardian) == tank; });
    };
    auto tank = std::find_if(view.tanks.begin(), view.tanks.end(), helps);
    if (tank == view.tanks.end())
        tank = std::find_if(view.tanks.begin(), view.tanks.end(),
                            [&](Player* player) { return spare(player) && IsDutyBot(player); });

    bool const needed = state.phase == KelthuzadPhase::Guardians && tank != view.tanks.end();
    state.guardianTank = needed ? (*tank)->GetGUID() : ObjectGuid::Empty;
}
}
