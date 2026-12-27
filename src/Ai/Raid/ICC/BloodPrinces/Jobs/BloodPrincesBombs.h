/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESBOMBS_H
#define PLAYERBOTS_ICCBLOODPRINCESBOMBS_H

#include <vector>

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
float BombRise(BpcState const& st, Creature* bomb);
void AssignPetBombs(BpcState& st, Player* bot, std::vector<Player*> const& members);
void AssignBombs(BpcState& st, Player* bot, std::vector<Player*> const& members);
void TrackBombShots(BpcState& st, std::vector<Player*> const& members, uint32 now);
Creature* ShotFor(BpcState const& st, Player* bot);
Creature* PetShotFor(BpcState const& st, Player* bot);
bool ShotReaches(Player* bot, Creature* bomb);
bool ShotOutOfReach(BpcState const& st, Player* bot);
bool BombPlace(BpcState const& st, Player* bot, Position const* held, float clear, Position& spot);
bool ReachesDutyBomb(BpcState const& st, Player* bot, Position const& pos);
bool BombWalkFar(BpcState const& st, Player* bot);
Unit* GetBpcPetTarget(PlayerbotAI* botAI);
}

#endif
