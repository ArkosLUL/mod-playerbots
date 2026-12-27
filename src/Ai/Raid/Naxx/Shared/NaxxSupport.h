/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_NAXXSUPPORT_H
#define _PLAYERBOT_NAXXSUPPORT_H

#include "NaxxFight.h"
#include "RaidDefensive.h"

#include <string>
#include <vector>

namespace Naxxramas
{
bool KeepsTotem(Player* shaman, uint8 summonSlot, uint32 spellId, Unit* patient);
bool DropTotem(Player* bot, uint8 barSlot, uint32 spellId);
bool CleansingTotemDue(Player* bot, Unit* patient);
bool DropCleansingTotem(Player* bot);

Player* PoisonedFor(Player* bot, std::vector<uint32> const& poisons, bool healLowTankFirst);
bool CurePoison(Player* bot, Unit* patient);
uint32 DiseaseCure(Player* bot, Player* patient);
Player* DiseasedFor(Player* bot, std::vector<uint32> const& diseases);
bool CureDisease(Player* bot, Unit* patient);
Player* CursedFor(Player* bot, std::vector<uint32> const& curses, bool healersNext = false);
bool CureCurse(Player* bot, Unit* patient);

bool HasOutsideSave(Player* tank);
bool TankCovered(Player* tank);
uint32 TankSaveBy(Player* bot, Player* tank);
uint32 ReadyRaidCover(Player* member, RaidCover cover);
bool FormAllows(Player* member, uint32 spellId);

RaidCover LowRaidCover(Player* bot);
bool CastLowRaidCover(Player* bot);

Unit* NovaTarget(Player* bot, std::vector<Creature*> const& adds);

extern std::vector<std::string> const OTHER_WATER_TOTEMS;
extern std::vector<std::string> const CLASS_POISON_CURES;
extern std::vector<std::string> const CLASS_CURSE_CURES;
extern std::vector<std::string> const CLASS_DISEASE_CURES;
extern std::vector<std::string> const CLASS_REDIRECTS;
}

#endif
