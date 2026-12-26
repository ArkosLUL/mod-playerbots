/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_KELTHUZADFIGHT_H
#define _PLAYERBOT_KELTHUZADFIGHT_H

#include "KelthuzadState.h"
#include "NaxxFight.h"
#include <optional>
#include <vector>

namespace NaxxKelthuzad
{
using namespace Naxxramas;

struct FightView
{
    Creature* boss = nullptr;
    std::vector<Player*> tanks;
    std::vector<Creature*> soldiers;
    std::vector<Creature*> weavers;
    std::vector<Creature*> abominations;
    std::vector<Creature*> guardians;
    std::vector<Creature*> fissures;
    std::optional<Unit*> pick;
    std::optional<std::optional<Stand>> place;
};

FightView& ViewOf(Player* bot);
void ForgetView(Player* bot);

bool Fighting(Player* bot);
bool InAddsPhase(Player* bot);
bool InFight(Player* bot);
bool IsBossTank(Player* bot);
bool HoldsGuardians(Player* bot);
bool Frozen(Player const* player);
bool Chained(Player const* player);
bool IsFightUnit(Unit* unit);

uint32 ReadySpell(Player* member, uint32 spellId, Unit* target);
bool CanPay(Player* member, uint32 spellId);
void CutCast(Player* member);
}

#endif
