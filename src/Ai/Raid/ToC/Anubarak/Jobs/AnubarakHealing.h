/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKHEALING_H
#define PLAYERBOTS_TOCANUBARAKHEALING_H

#include "AnubarakCommon.h"

namespace ToCAnubarak
{
Player* GetAnubarakBattleResTarget(Player* bot);

bool AnubarakSwarmSavesHeld(Player* bot);
bool AnubarakSwarmDeterrenceHeld(Player* bot);
bool AnubarakSwarmWaterShieldHeld(Player* bot);
bool AnubarakSwarmLightHeld(Player* bot);
bool AnubarakSwarmJudgementHeld(Player* bot);
bool AnubarakAuraMasteryReserved(Player* bot);
bool AnubarakSelfInnervateHeld(Player* bot);
bool AnubarakManaHeld(Player* bot);
bool AnubarakHealWaits(Player* target, uint32 spellId);
bool AnubarakSwarmHealWasted(Player* target);
char const* SwarmFloorHeal(Player* bot);

bool AnubarakColdHealDue(Player* bot);
bool HealAnubarakPenetratingCold(Player* bot);
bool AnubarakSwarmHealUrgent(Player* bot);
bool AnubarakSwarmHealDue(Player* bot);
bool HealAnubarakSwarm(Player* bot);
bool AnubarakColdSelfSaveDue(Player* bot);
bool SaveAnubarakColdCarrier(Player* bot);
bool AnubarakTankRescueDue(Player* bot);
bool CastAnubarakTankRescue(Player* bot);
bool AnubarakAuraMasteryDue(Player* bot);
bool CastAnubarakAuraMastery(Player* bot);

bool AnubarakLustDue(Player* bot);
bool CastAnubarakLust(Player* bot);
bool AnubarakManaTopUpDue(Player* bot);
bool CastAnubarakManaTopUp(Player* bot);
bool AnubarakLightJudgeDue(Player* bot);
bool JudgeAnubarakLight(Player* bot);
bool AnubarakHealingStreamDue(Player* bot);
bool AnubarakDivinePleaDue(Player* bot);
bool AnubarakShadowfiendDue(Player* bot);
bool AnubarakManaTideDue(Player* bot);
Player* GetAnubarakInnervateTarget(Player* bot);

void RefreshLightJudge(Player* bot, AnubarakState& state);
void RefreshSwarmHeals(Player* bot, AnubarakState& state);
}

#endif
