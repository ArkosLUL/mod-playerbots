/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashCommon.h"

#include <unordered_map>

#include "Creature.h"
#include "PlayerbotAI.h"
#include "RSData.h"
#include "TrashState.h"

namespace RsTrash
{
std::string DescribeAssignment(Pack pack)
{
    return pack == Pack::None ? "?" : std::string(1, static_cast<char>('A' + static_cast<uint8>(pack) - 1));
}

Pack PackOf(Creature* mob)
{
    static std::unordered_map<ObjectGuid::LowType, Pack> const packs = {
        {202823, Pack::A}, {202799, Pack::A}, {202800, Pack::A}, {202810, Pack::A}, {202811, Pack::A},
        {202824, Pack::B}, {202801, Pack::B}, {202802, Pack::B}, {202812, Pack::B}, {202813, Pack::B},
        {202814, Pack::C}, {202803, Pack::C}, {202804, Pack::C},
        {202815, Pack::D}, {202805, Pack::D}, {202806, Pack::D},
        {202816, Pack::E}, {202807, Pack::E}, {202808, Pack::E},
        {202817, Pack::F}, {202818, Pack::F}, {202809, Pack::F},
        {202819, Pack::G}, {202820, Pack::G},
        {202821, Pack::H}, {202822, Pack::H},
    };

    auto const pack = packs.find(mob->GetSpawnId());
    return pack == packs.end() ? Pack::None : pack->second;
}

bool IsCommander(Creature* mob) { return mob->GetEntry() == NPC_CHARSCALE_COMMANDER; }

bool IsInvoker(Creature* mob) { return mob->GetEntry() == NPC_CHARSCALE_INVOKER; }

bool IsAssaulter(Creature* mob) { return mob->GetEntry() == NPC_CHARSCALE_ASSAULTER; }

bool IsElite(Creature* mob) { return mob->GetEntry() == NPC_CHARSCALE_ELITE; }

bool IsTrashLive(PlayerbotAI* botAI) { return StateOf(botAI->GetBot()) != nullptr; }
}
