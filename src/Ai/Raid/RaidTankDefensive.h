/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAIDTANKDEFENSIVE_H
#define PLAYERBOTS_RAIDTANKDEFENSIVE_H

#include "Define.h"

#include <string>
#include <vector>

class Player;
class PlayerbotAI;

// The weakest cooldown the tank can cast and pay for right now, or 0 - either because none is ready or
// because one already running lasts past the hit. Ordered by cooldown length, which is what "weakest"
// means here.
// `noteKind` names the trace row to record the pick under, or nullptr for no row: the act stream sees
// one action name whichever button it ends up casting, and the order they go in is the whole point.
// `physicalOnly` skips what only helps against magic, for a hit Anti-Magic Shell would waste itself on.
//
// The spell id rather than its name, because a name has to come back through the bot's spellbook and
// that match is exact: "anti magic shell" is not "Anti-Magic Shell", and across twelve pulls the 75%
// row no bot ever cast was that one. Cast names stay the action names the class contexts register.
uint32 NextTankDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, bool physicalOnly = false);

// The same pick for an incoming magic hit, and for any role rather than only a tank's buttons. `needMs`
// is how long the hit is still away, so a 5 s button is not spent on something 11 s out: a row whose
// own duration would run out first is skipped. Pass 0 to ask only whether anything is available, which
// is how one bot reads whether another is already covered.
uint32 NextMagicDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, uint32 needMs);

// The same pick for an incoming physical hit, any role: Anti-Magic Shell and Cloak of Shadows are left
// out, and a ret paladin's Divine Protection or a dps Death Knight's Icebound Fortitude count.
uint32 NextPhysicalDefensive(PlayerbotAI* botAI, Player* bot, char const* noteKind, uint32 needMs);

// How much of that hit the bot can still take off by itself, as a percentage, so somebody else can work
// out whether a second layer is needed on top. The cut of a button already running when there is one,
// and 0 when the bot has nothing castable or only something that adds health rather than cutting damage.
uint8 BestMagicDefensiveCut(PlayerbotAI* botAI, Player* bot, uint32 needMs);

// The cast name of a tank button off cooldown within `withinMs`, or nullptr, read for a hit still seconds
// away: NextTankDefensive also answers 0 on the global cooldown, mid channel, or with one already running.
char const* ReadyTankDefensive(Player* bot, bool physicalOnly, uint32 withinMs = 0);
// The same pick as a spell id, skipping a row whose buff runs out within `needMs`. Works for a human tank.
uint32 ReadyTankDefensiveSpell(Player* bot, bool physicalOnly, uint32 withinMs, uint32 needMs);
uint8 ReadyTankDefensiveCount(Player* bot, bool physicalOnly);
// Anti-Magic Shell: worth nothing against a physical hit.
bool IsMagicOnlyTankDefensive(uint32 spellId);
// The cast name of a tank button already up on the bot that lasts at least `forMs` more, or nullptr.
char const* RunningTankDefensive(Player* bot, bool physicalOnly, uint32 forMs);

// True for the cast names in that table, so an encounter can hold the class nodes off them until the
// window it wants them spent in. The tank variant lists only the buttons NextTankDefensive offers.
bool IsHeldTankDefensive(std::string const& actionName);
std::vector<std::string> HeldTankDefensiveNames();
std::vector<std::string> HeldMagicDefensiveNames();

#endif
