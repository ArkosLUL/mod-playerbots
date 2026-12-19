/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_BURSTCOOLDOWNS_H
#define PLAYERBOTS_BURSTCOOLDOWNS_H

#include <initializer_list>
#include <string>

#include "Define.h"
#include "ObjectGuid.h"

class Player;
class Unit;

// True for offensive throughput cooldowns and raid-wide haste only: tank mitigation and healer mana
// cooldowns must keep firing on their own logic. Takes the name rather than the Action because
// Action::getName() returns by value and callers are on a per-action-per-tick path.
bool IsBurstCooldownAction(std::string const& actionName);

// True for cooldowns a class depends on to refill its own mana bar, which happen to also be burst
// cooldowns. A per-boss phase hold that suppresses one of these does not save a damage window, it
// starves the caster - shadow priests carry no mana potions and would spend a held phase dry.
// The base tank-dwell gate is a few seconds and is left to apply normally; this is for the holds
// that last a whole phase.
bool IsManaReturnCooldown(Player* bot, std::string const& actionName);

// Caller-owned dwell state, keyed on the boss guid so engaging a different boss re-arms the gate
// instead of inheriting the previous boss's timer.
struct BurstHoldState
{
    ObjectGuid boss;
    uint32 sinceMs = 0;

    void Reset()
    {
        boss.Clear();
        sinceMs = 0;
    }
};

// True when the boss's victim has been a tank in the bot's group continuously for at least dwellMs.
// Any tank counts, not only the main one: a raid that hands a boss-flagged add to its off-tank has
// established threat just as well, and insisting on the main tank held every burst cooldown for whole
// fights. State is zeroed whenever the victim is not a group tank, so a tank swap or a tank death
// re-arms the gate. Callers must also Reset() on any path that skips this call, otherwise a stale
// timer from the previous fight satisfies the dwell instantly on the next pull.
bool TankHasHeldBoss(Player* bot, Unit* boss, BurstHoldState& state, uint32 dwellMs);

// True for bosses whose script never sets a victim, so TankHasHeldBoss can never come back true on
// one and a caller waiting for the dwell waits for the whole fight. Keyed on entry because the
// reason lives in the boss script, not in anything readable off the unit.
bool BossTakesNoVictim(Unit const* boss);

// True for bosses whose script re-seeds threat on a timer, so a tank holds one only by chance and a
// caller waiting for the dwell mostly waits for the whole fight. Keyed on entry, the timer is in the
// script and nothing on the unit shows it.
bool BossHasNoStableVictim(Unit const* boss);

bool BurstAllowedOnAdd(Unit const* unit);

// startup only, map threads read this list without a lock
void AllowBurstOnAdds(std::initializer_list<uint32> entries);

bool PersonalBurstAllowedOnAdd(Unit const* unit);

// startup only, map threads read this list without a lock
void AllowPersonalBurstOnAdds(std::initializer_list<uint32> entries);

#endif
