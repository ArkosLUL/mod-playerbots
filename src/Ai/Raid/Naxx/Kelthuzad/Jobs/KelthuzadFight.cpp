/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadFight.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <iterator>

namespace NaxxKelthuzad
{
namespace
{
constexpr uint32 BOSSES[] = {15990, 351019};
constexpr uint32 SOLDIERS[] = {16427, 351073};
constexpr uint32 ABOMINATIONS[] = {16428, 351074};
constexpr uint32 WEAVERS[] = {16429, 351075};
constexpr uint32 GUARDIANS[] = {16441, 351076};
constexpr uint32 NPC_SHADOW_FISSURE = 16129;
std::vector<uint32> const EVERYONE = {15990, 351019, 16427, 351073, 16428, 351074,
                                      16429, 351075, 16441, 351076, NPC_SHADOW_FISSURE};

constexpr uint32 SPELL_FROST_BLAST = 27808;
constexpr uint32 SPELL_CHAINS = 28410;
constexpr float LIST_YARDS = 55.0f;
constexpr float ADD_YARDS = 45.0f;

RaidCreatureList creatures({MIDDLE.x, MIDDLE.y, 141.3f, 0.0f}, LIST_YARDS, EVERYONE);
RaidTickViews<FightView> tickViews;

template <std::size_t N>
bool IsOneOf(Unit const* unit, uint32 const (&entries)[N])
{
    return std::find(std::begin(entries), std::end(entries), unit->GetEntry()) != std::end(entries);
}

void Sort(FightView& view, Creature* creature)
{
    if (IsOneOf(creature, BOSSES))
        view.boss = creature;
    else if (creature->GetEntry() == NPC_SHADOW_FISSURE)
        view.fissures.push_back(creature);
    else if (!creature->IsInCombat() || !Selectable(creature))
        return;
    else if (IsOneOf(creature, GUARDIANS))
        view.guardians.push_back(creature);
    else if (Distance(MIDDLE, At(creature)) > ADD_YARDS)
        return;
    else if (IsOneOf(creature, SOLDIERS))
        view.soldiers.push_back(creature);
    else if (IsOneOf(creature, WEAVERS))
        view.weavers.push_back(creature);
    else
        view.abominations.push_back(creature);
}

FightView Look(Player* bot)
{
    FightView view;
    for (Creature* creature : creatures.All(bot, EVERYONE))
        Sort(view, creature);

    view.tanks = TanksOf(bot, view.boss);
    std::erase_if(view.tanks, [](Player* tank) { return Chained(tank); });
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss; }

bool InAddsPhase(Player* bot) { return Fighting(bot) && ViewOf(bot).boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE); }

bool InFight(Player* bot) { return Fighting(bot) && !InAddsPhase(bot); }

bool IsBossTank(Player* bot) { return Fighting(bot) && TankAt(ViewOf(bot).tanks, 0) == bot; }

bool HoldsGuardians(Player* bot)
{
    return !ViewOf(bot).guardians.empty() && KelthuzadStateOf(bot).guardianTank.Get() == bot->GetGUID();
}

bool Frozen(Player const* player) { return player->HasAura(SPELL_FROST_BLAST); }

bool Chained(Player const* player) { return player->HasAura(SPELL_CHAINS); }

bool IsFightUnit(Unit* unit)
{
    return IsOneOf(unit, BOSSES) || IsOneOf(unit, SOLDIERS) || IsOneOf(unit, ABOMINATIONS) || IsOneOf(unit, WEAVERS) ||
           IsOneOf(unit, GUARDIANS);
}

bool CanPay(Player* member, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && (info->PowerType >= MAX_POWERS || static_cast<int32>(member->GetPower(Powers(info->PowerType))) >=
                                                         info->CalcPowerCost(member, info->GetSchoolMask()));
}

uint32 ReadySpell(Player* member, uint32 spellId, Unit* target)
{
    return CanPay(member, spellId) && AiOf(member)->CanCastSpell(spellId, target) ? spellId : 0;
}

void CutCast(Player* member)
{
    member->InterruptSpell(CURRENT_GENERIC_SPELL, false);
    member->InterruptSpell(CURRENT_CHANNELED_SPELL, false);
}
}
