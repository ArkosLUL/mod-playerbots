/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCPUTRICIDEABOMINATION_H
#define PLAYERBOTS_ICCPUTRICIDEABOMINATION_H

#include <vector>

#include "Position.h"
#include "PutricideState.h"

class GameObject;

namespace IccPutricide
{
enum class PpAbomDuty : uint8
{
    None,
    Drink,
    Spit,
    Eat,
    Trim,
    Slash,
    Exit,
    Close,
    Leave
};

struct PpAbomPlan
{
    PpAbomDuty duty = PpAbomDuty::None;
    Unit* target = nullptr;
    Unit* slash = nullptr;
    GameObject* table = nullptr;
    Position spot;
    bool walk = false;
    bool cast = false;
};

void UpdateReserve(PpState& st, uint32 now);
void UpdateRising(PpState& st, Player* bot, uint32 now);
void UpdateDriver(PpState& st, Creature* boss, std::vector<Player*> const& members);
void UpdateEating(PpState& st);

bool IsPpDriver(PlayerbotAI* botAI);
bool IsPpDriving(PlayerbotAI* botAI);
bool IsPpAbomBarred(PlayerbotAI* botAI, Unit* victim);
bool GetPpAbomPlan(PlayerbotAI* botAI, PpAbomPlan& plan);
char const* PpAbomDutyName(PpAbomDuty duty);
}

#endif
