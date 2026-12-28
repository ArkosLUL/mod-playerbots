/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGSPIRITS_H
#define PLAYERBOTS_ICCLICHKINGSPIRITS_H

#include <string>
#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
constexpr uint8 FREE_GAP = 0;
constexpr uint8 HOLDER_GAP = 1;

struct ShamblingWork
{
    AddInfo const* loose = nullptr;
    AddInfo const* rising = nullptr;
    AddInfo const* own = nullptr;
    AddInfo const* coming = nullptr;
    size_t alive = 0;
    bool held = false;
};

Position GapSpot(float side, uint8 gap, float r);
bool HumanTankHolds(Player* bot, ObjectGuid const& victim);
bool IsSpiritTank(LkState const& st, ObjectGuid const& guid);
ObjectGuid ShamblingTank(LkState const& st);
ShamblingWork ShamblingsFor(LkState const& st, Player* tank);
SpiritInfo const* HeldSpirit(LkState const& st, Player* bot);
AddInfo const* HeldLeftover(LkState const& st, Player* bot);
bool WalksIn(LkState const& st, uint32 now);
void NoteShrieks(LkState& st, Creature* boss, std::vector<Player*> const& members, uint32 now);
void AssignSpirits(LkState& st, Player* bot);
bool IsAside(LkState const& st, uint32 now);
bool KeepsSpiritsOut(LkState const& st, Player* tank, uint32 now);
uint8 SideAfterWinter(LkState const& st);
float PileTurn(LkState const& st);
Position AsideSpot(LkState const& st, Player* bot);
Position GapStand(LkState const& st, LkBotState& bs, Player* bot, std::string& note);
bool MeleeSpiritStand(LkState const& st, Player* bot, Position& out);
}

#endif
