/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANADEFENSIVES_H
#define PLAYERBOTS_RSSAVIANADEFENSIVES_H

#include "RaidBurstWindow.h"
#include "RaidDefensive.h"
#include "RaidResistAura.h"
#include "SavianaState.h"

class Creature;
class Player;
class PlayerbotAI;
struct RsCast;

namespace RsSaviana
{
extern RaidResistAuraConfig const SAV_RESIST_AURA;

void CallSavianaHumanTank(SavianaState const& state, Player* sender, Creature* boss);
bool GetSavianaDefensive(PlayerbotAI* botAI, RsCast& cast);
bool IsSavianaDefensiveHeld(PlayerbotAI* botAI);
bool GetSavianaTranquilize(PlayerbotAI* botAI, RsCast& cast);
RaidCover GetSavianaCover(PlayerbotAI* botAI);
bool HoldsSavianaResistAura(PlayerbotAI* botAI);
RaidBurstWindow SavianaBurst(PlayerbotAI* botAI);
}

#endif
