/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCVALITHRIAHEALERS_H
#define PLAYERBOTS_ICCVALITHRIAHEALERS_H

#include <vector>

#include "ValithriaState.h"

class Pet;
class Unit;

namespace IccValithria
{
enum class VdDreamHeal
{
    None,
    Hold,
    Heal,
    Fly,
    Descent
};

bool NightmaresLow(Player* player);
Creature* ClaimedOpenPortal(VdState const& st, Player* bot);
void AssignHealers(VdState& st, std::vector<Player*> const& members);
void LatchPortalSkip(VdState& st, Creature* valithria);
void AssignPortals(VdState& st, Player* bot, std::vector<Player*> const& members);
void UpdateStand(VdState& st, Player* bot);
void NoteWave(VdState const& st, Player* bot);
void NoteDreamExits(VdState& st, std::vector<Player*> const& members, uint32 now);
bool GetVdPortalWalk(PlayerbotAI* botAI, Position& spot, Creature*& portal);
bool IsVdHoldingPortal(PlayerbotAI* botAI);
Unit* GetVdHealTarget(PlayerbotAI* botAI);
VdDreamHeal GetVdDreamHeal(PlayerbotAI* botAI, Player*& target, int32& castWithinMs);
Player* GetVdKiteSelfHeal(PlayerbotAI* botAI);
bool IsVdRaidHealer(PlayerbotAI* botAI);
bool GetVdRaidStand(PlayerbotAI* botAI, Position& spot);
Player* GetVdInnervateTarget(PlayerbotAI* botAI);
bool IsVdBeaconOnHer(PlayerbotAI* botAI);
Creature* GetVdBeaconTarget(PlayerbotAI* botAI);
void AssignPet(VdState& st, std::vector<Player*> const& members);
Pet* GetVdPetToPark(PlayerbotAI* botAI, Position& spot);
void ParkVdPet(Pet* pet, Position const& spot);
void ReleaseVdPets(Player* bot);
Creature* GetVdParkedPet(PlayerbotAI* botAI);
}

#endif
