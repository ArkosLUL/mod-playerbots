/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCBLOODQUEENDEFENSIVES_H
#define PLAYERBOTS_ICCBLOODQUEENDEFENSIVES_H

#include <vector>

#include "BloodQueenState.h"
#include "RaidDefensive.h"

namespace IccBloodQueen
{
constexpr uint32 SPELL_BQL_SAVE_BARKSKIN = 22812;
constexpr uint32 SPELL_BQL_SAVE_ANTI_MAGIC_SHELL = 48707;
constexpr uint32 SPELL_BQL_SAVE_ICEBOUND_FORTITUDE = 48792;
constexpr uint32 SPELL_BQL_SAVE_CLOAK_OF_SHADOWS = 31224;
constexpr uint32 SPELL_BQL_SAVE_DIVINE_PROTECTION = 498;

void CallHumanTank(BqlState& st, Player* sender, Creature* queen, uint32 now);
void AssignPactCover(BqlState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
RaidCover GetBqlPactCover(PlayerbotAI* botAI);
bool GetBqlWhirlHit(PlayerbotAI* botAI, RaidPredictedHit& hit);
RaidCover GetBqlWhirlCover(PlayerbotAI* botAI);
RaidPersonalPick GetBqlWhirlPersonal(PlayerbotAI* botAI);
bool IsBqlClassCoverHeld(PlayerbotAI* botAI);
bool IsBqlWrathHeld(PlayerbotAI* botAI);
bool IsBqlPersonalSaved(PlayerbotAI* botAI, uint32 spellId);
template <uint32 SpellId>
bool IsBqlPersonalHeld(PlayerbotAI* botAI)
{
    return IsBqlPersonalSaved(botAI, SpellId);
}
uint32 GetBqlTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsBqlTankDefensiveHeld(PlayerbotAI* botAI);
}

#endif
