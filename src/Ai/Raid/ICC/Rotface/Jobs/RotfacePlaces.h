/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCROTFACEPLACES_H
#define PLAYERBOTS_ICCROTFACEPLACES_H

#include <vector>

#include "RotfaceState.h"

namespace IccRotface
{
float VileGasPickRange(Player* bot, Creature* boss);
float VileGasKeep(Player* bot, Creature* boss);

class RfPlacing
{
public:
    RfPlacing(RfState const& st, Player* bot, Creature* boss, std::vector<Player*> const& members);

    std::vector<Player*> const& Holders() const { return holders; }
    bool Usable(Player* member, Position const& at) const;
    bool Kept(Player* member, Position const& at) const;
    float Crowd(Player* member, Position const& at) const;
    float Cost(Player* member, Position const& at, Position const& from) const;
    bool Find(Player* member, Position& at, float& cost) const;
    bool Stays(Player* member, Position const& at) const;

private:
    bool InBand(Player* member, Position const& at, float slack) const;
    float HealGap(Player* healer, Position const& at) const;

    RfState const& st;
    Player* bot;
    Creature* boss;
    Position anchor;
    float spacing;
    Player* kiter;
    Player* lone = nullptr;
    std::vector<Player*> holders;
    std::vector<Player*> healers;
};

bool KeepsOuterPlace(RfState const& st, Player* member);
void AssignPlaces(RfState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now);
}

#endif
