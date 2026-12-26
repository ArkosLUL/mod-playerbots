/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_LOATHEBDOOM_H
#define _PLAYERBOT_LOATHEBDOOM_H

#include "LoathebFight.h"
#include <string>
#include <vector>

namespace NaxxLoatheb
{
struct LoathebEncounterState;

extern std::vector<std::string> const DOOM_COVERS;
extern std::vector<std::string> const OTHER_PALADIN_AURAS;

bool HoldsShadowAura(Player* bot);
bool ShadowAuraDue(Player* bot);
bool RaiseShadowAura(Player* bot);

uint32 DoomEscape(Player* bot, char const* note);
void LeaveIceBlock(Player* bot);

bool DoomSaveDue(Player* bot);
bool CastDoomSave(Player* bot);

void UpdateDoom(LoathebEncounterState& state, Player* bot, uint32 now);
}

#endif
