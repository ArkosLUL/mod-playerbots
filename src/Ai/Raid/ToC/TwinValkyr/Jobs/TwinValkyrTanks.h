/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRTANKS_H
#define PLAYERBOTS_TOCTWINVALKYRTANKS_H

#include "ToCSharedActions.h"
#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
GuidVector ResolveTanks(Player* bot);
Player* GetTwinTank(Player* bot, Unit* twin);
bool IsTwinTank(Player* bot, Unit* twin);
bool FetchDue(Player* bot, Unit* twin);

bool HoldsFjola(Player* bot);
bool HoldsEydis(Player* bot);
bool HoldsEitherTwin(Player* bot);
bool HoldFjola(ToCTankAction& tank, Player* bot);
bool HoldEydis(ToCTankAction& tank, Player* bot);

inline RowAction TwinTank(ToCTankAction::Hold hold) { return MakeRow<ToCTankAction>(hold); }
}

#endif
