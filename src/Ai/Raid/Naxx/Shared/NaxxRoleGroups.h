/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NAXXROLEGROUPS_H
#define PLAYERBOTS_NAXXROLEGROUPS_H

#include <cstddef>
#include <utility>
#include <vector>

class Player;
class PlayerbotAI;

// Slot assignment for ring formations. Every bot walks the group in the same order, so each one
// derives the same index for itself without any of them having to agree on anything.
struct NaxxRoleGroups
{
    std::vector<Player*> healers;
    std::vector<Player*> rangedDps;
    std::vector<Player*> meleeDps;
};

NaxxRoleGroups NaxxGetRoleGroups(PlayerbotAI* /*botAI*/, Player* bot);

// {slot index, slots on this ring}. Count is never 0, so callers can divide by it.
std::pair<size_t, size_t> NaxxGetSlotIndexAndCount(PlayerbotAI* /*botAI*/, Player* bot,
                                                   NaxxRoleGroups const& groups);

#endif
