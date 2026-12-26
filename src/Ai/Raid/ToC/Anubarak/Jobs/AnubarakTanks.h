/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKTANKS_H
#define PLAYERBOTS_TOCANUBARAKTANKS_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
Creature* GetAnubarakTankPatch(Player* bot, uint8 side);
Position GetAnubarakTankSpot(Player* bot, uint8 side);

Position GetAnubarakBossAnchor(Player* bot);
Position GetAnubarakPickupStand(Player* bot);
Position GetAnubarakPrepullSideStand(Player* bot, uint8 side);
bool GetAnubarakDragAnchor(Player* bot, Position& out);
void RefreshSubmergeSpot(Player* bot, AnubarakState* state);
bool IsAnubarakDragInFlight(Player* bot);

bool AnubarakTauntWouldSteal(Player* bot);

struct AnubarakPrepullTanks
{
    ObjectGuid pickup;
    ObjectGuid side[2];
};
AnubarakPrepullTanks GetAnubarakPrepullTanks(Player* bot);

ObjectGuid AnubarakMainTank(Player* bot, Group* group, ObjectGuid const& held);
std::vector<ObjectGuid> RankSideTanks(Player* bot, Group* group, ObjectGuid const& mainTank);

struct AnubarakRangedSide
{
    int8 side = -1;
    bool more = false;
    bool last[2] = {false, false};
    uint8 up[2] = {0, 0};
};
int8 AnubarakWeakerSide(Player* bot, AnubarakState const& state);
AnubarakRangedSide GetAnubarakRangedSide(Player* bot, AnubarakState const& state);

int8 HumanOnOtherSpot(Player* bot, ObjectGuid const sides[2], Position const spots[2]);
bool AnubarakSwarmTankDefensiveDue(Player* bot);
bool AnubarakSwarmTankDefensiveRunning(Player* bot);
bool AnubarakMainTankHoldsBoss(Player* bot);
bool AnubarakPickupTankStands(Player* bot);
bool AnubarakMainTankLeavesScarabs(Player* bot);
bool AnubarakMainTankEngaged(Player* bot);
bool AnubarakMainTankKeepsLongDefensives(Player* bot);
bool AnubarakTankHasJob(Player* bot);
bool CastAnubarakTankDefensive(Player* bot, bool physical);
bool HoldAnubarak(AnubarakHoldAction& act, Player* bot);
bool ReadyAnubarakTaunt(Player* bot, Unit* target);
bool TryAnubarakTaunt(Player* bot, Unit* target);
Unit* GetAnubarakDemoralizeTarget(Player* bot);
}

#endif
