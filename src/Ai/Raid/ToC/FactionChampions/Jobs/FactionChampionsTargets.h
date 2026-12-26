/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSTARGETS_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSTARGETS_H

#include <optional>
#include <vector>

#include "FactionChampionsState.h"
#include "Position.h"

class Player;
class Unit;

namespace ToCFactionChampionsFight
{
void ScanChampions(FactionChampionsState& state, Player* bot);
void UpdatePack(FactionChampionsState& state, uint32 now);
void UpdateDanger(FactionChampionsState& state);
void UpdateKillLatch(FactionChampionsState& state, Player* bot);
Champion const* PackHealer(FactionChampionsState const& state);

Unit* KillTarget(Player* bot);
Unit* SuspendedTarget(Player* bot);
Unit* DangerTarget(Player* bot);
Unit* FocusPick(Player* bot);
std::vector<Unit*> ChampionsInCombat(Player* bot);
bool ChampionIs(Player* bot, Unit* champion, bool Champion::*what);
std::optional<Position> PackCentre(Player* bot);
bool FearCasterUp(Player* bot);
}

#endif
