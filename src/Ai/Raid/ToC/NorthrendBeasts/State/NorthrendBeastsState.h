/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCNORTHRENDBEASTSSTATE_H
#define PLAYERBOTS_TOCNORTHRENDBEASTSSTATE_H

#include <unordered_map>

#include "GormokState.h"
#include "IcehowlState.h"
#include "JormungarsState.h"
#include "NorthrendBeastsCommon.h"

namespace ToCNorthrendBeasts
{
struct BeastsState : RefreshStamp
{
    RaidObs::ObsValue<uint32> stage{"nb.stage"};
    std::optional<uint32> icehowlSearchMs;
    std::array<ObjectGuid, BEAST_COUNT> beasts;
    std::array<ObjectGuid, DUTY_COUNT> dutyBeast;
    std::array<ObjectGuid, DUTY_COUNT> holder;
    bool meleeOnAcidmaw = false;
};

struct BeastsLeg
{
    Position spot;
    uint32 issuedMs = 0;
    bool parked = false;
};

struct BeastsMine
{
    bool stompSpotClearsBombs = false;
    std::optional<BeastsLeg> chargeDodge;
    std::optional<BeastsLeg> poolExit;
    std::optional<Position> wormWalk;
    std::array<WormTankLeg, DUTY_COUNT> wormTankLeg;
    std::optional<uint32> nitroMs;
    std::unordered_map<char const*, uint32> burstMs;
};

struct BeastsFight
{
    BeastsState beasts;
    FireBombState bombs;
    ImpaleResetState impaleReset;
    IcehowlChargeState charge;
    IcehowlBreathState breath;
    JormungarsState worms;
    ToxinHealState toxinHeals;
    std::unordered_map<ObjectGuid, BeastsMine> mine;
};

BeastsFight const* FightOf(Player* bot);
BeastsMine& MineOf(Player* bot);
JormungarsMine* WormMineOf(Player* bot);
uint32 GetBeastsStageMask(PlayerbotAI* botAI);
void TickNorthrendBeasts(PlayerbotAI* botAI);

template <class Part>
Part const* FreshPart(Player* bot, Part BeastsFight::*part)
{
    BeastsFight const* fight = FightOf(bot);
    return fight && (fight->*part).Fresh() ? &(fight->*part) : nullptr;
}

inline JormungarsState const* WormsOf(Player* bot) { return FreshPart(bot, &BeastsFight::worms); }
}

#endif
