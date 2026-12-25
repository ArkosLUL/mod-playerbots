/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIACONTROL_H
#define PLAYERBOTS_ICCVALITHRIACONTROL_H

#include <vector>

#include "ValithriaState.h"

class Unit;

namespace IccValithria
{
void AssignSnares(VdState& st, Player* bot, Creature* valithria, std::vector<Player*> const& members);
void AssignKicks(VdState& st, Player* bot, std::vector<Player*> const& members);
void CoverBursts(VdState& st, Player* bot, std::vector<Player*> const& members);
void AssignBurstKicks(VdState& st, Player* bot, std::vector<Player*> const& members);
void AssignFreedom(VdState& st, std::vector<Player*> const& members);
void AssignDistracts(VdState& st, Player* bot, std::vector<Player*> const& members);
void AssignNovas(VdState& st, Player* bot, Creature* valithria, std::vector<Player*> const& members);
void AssignTraps(VdState& st, Player* bot, Creature* valithria, std::vector<Player*> const& members);

enum class VdNova : uint8
{
    None,
    Post,
    Walk,
    Cast
};

enum class VdTrap : uint8
{
    None,
    Walk,
    Cast
};

VdTrap GetVdTrap(PlayerbotAI* botAI, Position& spot);
bool IsVdTrapHeld(PlayerbotAI* botAI);
char const* GetVdKiteSlow(PlayerbotAI* botAI, Unit*& zombie);

VdNova GetVdNova(PlayerbotAI* botAI, Position& spot);
bool IsVdNovaHeld(PlayerbotAI* botAI);
bool IsVdNovaDue(PlayerbotAI* botAI);
bool IsVdFrostNovaSaved(PlayerbotAI* botAI);
bool IsVdNovaOnGcd(PlayerbotAI* botAI);
Unit* GetVdSnareTarget(PlayerbotAI* botAI, char const*& spell);
Unit* GetVdDistract(PlayerbotAI* botAI);
bool IsVdDistractOnGcd(PlayerbotAI* botAI);
Unit* GetVdInterrupt(PlayerbotAI* botAI, char const*& spell);
Unit* GetVdBurstKick(PlayerbotAI* botAI, char const*& spell);
Unit* GetVdFreedom(PlayerbotAI* botAI, char const*& spell);
}

#endif
