/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODPRINCESTARGETS_H
#define PLAYERBOTS_ICCBLOODPRINCESTARGETS_H

#include "BloodPrincesState.h"

namespace IccBloodPrinces
{
Unit* GetBpcTarget(PlayerbotAI* botAI);
bool IsBpcHandsOff(PlayerbotAI* botAI, Unit* unit);
bool IsBpcOnHandsOff(PlayerbotAI* botAI);
bool StopBpcHandsOff(PlayerbotAI* botAI);
bool IsBpcAreaDamageHeld(PlayerbotAI* botAI);
Unit* GetBpcDirectHitTarget(PlayerbotAI* botAI);
bool IsBpcDirectHitPick(PlayerbotAI* botAI);
Creature* GetBpcBrakeTarget(PlayerbotAI* botAI);
bool IsBpcBraked(PlayerbotAI* botAI);
void UpdateBrake(BpcState& st, Player* bot);
void HoldPetSplash(BpcState& st, Player* bot);
void ReleasePetSplash(BpcState& st, Player* bot);
}

#endif
