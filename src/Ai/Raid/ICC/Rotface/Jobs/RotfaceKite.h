/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACEKITE_H
#define PLAYERBOTS_ICCROTFACEKITE_H

#include <vector>

#include "RotfaceState.h"

namespace IccRotface
{
enum class KiteMode : uint8
{
    None,
    Spot,
    Pickup,
    Hold,
    Run
};

Player* ElectTaker(RfState const& st, std::vector<Player*> const& members, uint32 now);
Player* ElectKiter(RfState const& st, std::vector<Player*> const& members);
void UpdateOozeSpot(RfState& st);
Creature* DutyOoze(Player* kiter, RfState const& st);
std::vector<Creature*> TowedOozes(Player* kiter, RfState const& st);
KiteMode ModeOf(Player* kiter, RfState const& st, Creature*& ooze);
char const* ModeName(KiteMode mode, bool wading);
bool KiterWet(RfState const& st, Player* kiter);
void UpdateFreedom(RfState& st, Player* bot, Creature* boss, std::vector<Player*> const& members);
Unit* GetRfOozeToTaunt(PlayerbotAI* botAI);
bool GetRfKiteWalk(PlayerbotAI* botAI, Position& spot, int8& dir, bool& wade);
bool IsRfKiteSpotSafe(PlayerbotAI* botAI, Position const& spot);
bool IsRfKiteUrgent(PlayerbotAI* botAI);
bool IsRfKiteRush(PlayerbotAI* botAI);
bool IsRfKiter(PlayerbotAI* botAI);
bool IsRfKiteHeld(PlayerbotAI* botAI);
Unit* GetRfFreedom(PlayerbotAI* botAI, uint32& spellId);
bool IsKiterFreeWalker(Player* bot, RfState const& st);
bool GetRfFreerWalk(PlayerbotAI* botAI, Position& spot);
bool IsRfFreerWalkHeld(PlayerbotAI* botAI);
}

#endif
