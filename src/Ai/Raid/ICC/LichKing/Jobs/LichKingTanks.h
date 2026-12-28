/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCLICHKINGTANKS_H
#define PLAYERBOTS_ICCLICHKINGTANKS_H

#include <vector>

#include "LichKingState.h"

namespace IccLichKing
{
constexpr int32 REAPER_STRIKE_LATE_MS = 4000;

enum class LkTankRole : uint8
{
    None = 0,
    Holder = 1,
    Free = 2,
    Ghouls = 3
};

void AssignTanks(LkState& st, Player* bot, std::vector<Player*> const& members, Creature* boss);
Player* LkMainTank(Player* bot, std::vector<Player*> const& members);
void AssignGhoulTank(LkState& st, std::vector<Player*> const& members);
void AssignTaunts(LkState& st, Player* bot, Creature* boss, uint32 now);
void AssignPickup(LkState& st, Player* bot, Creature* boss, uint32 now);
Player* LkReaperTaker(LkState const& st, Player* bot);
void UpdateReaper(LkState& st, Creature* boss, std::vector<Player*> const& members, uint32 now);
bool LkReaperDueIn(LkState const& st, uint32 now, int32& dueInMs);
bool IsReaperDue(LkState const& st, uint32 now);
float LkLowPct(LkState const& st, Player* tank);
AddInfo const* RisingShambling(LkState const& st, Player* tank, uint32 now);
void UpdateBrake(LkState& st, LkBotState& bs, Player* bot, Creature* boss);
bool BrakedOnBoss(LkState const& st, Player* bot);
bool KillableShambling(AddInfo const& add);
bool IsFreshShambling(LkState const& st, ObjectGuid const& tank, AddInfo const& add);
bool HolderMayFlip(Player* holder, AddInfo const& add);
void CallHumanTank(LkState& st, Player* sender, Creature* boss, uint32 now);

LkTankRole GetLkTankRole(PlayerbotAI* botAI, Player* player);
Player* GetLkHolder(PlayerbotAI* botAI);
Player* GetLkFreeTank(PlayerbotAI* botAI);
bool IsLkTankDefensiveHeld(PlayerbotAI* botAI);
uint32 GetLkTankDefensive(PlayerbotAI* botAI, char const* noteKind);
bool IsLkTankFormDue(PlayerbotAI* botAI);
char const* GetLkTankStance(PlayerbotAI* botAI);
Unit* GetLkTauntTarget(PlayerbotAI* botAI, uint32& aoeSpell);
bool IsLkVileTauntDue(PlayerbotAI* botAI);
bool GetLkPickup(PlayerbotAI* botAI, PickupDuty& duty, Unit*& target);
Unit* GetLkSpiritThrow(PlayerbotAI* botAI, uint32& spellId);
bool IsLkThrowHeld(PlayerbotAI* botAI);
bool IsLkPickupSpellHeld(PlayerbotAI* botAI);
bool IsLkReaperTauntDue(PlayerbotAI* botAI);
bool IsLkQuakeAside(PlayerbotAI* botAI);
bool IsLkMomentSaveDue(PlayerbotAI* botAI);
bool IsLkReaperTauntKept(PlayerbotAI* botAI);
Player* GetLkShamblingRedirectTank(PlayerbotAI* botAI);
Unit* GetLkShamblingDumpTarget(PlayerbotAI* botAI);
bool IsLkShamblingRedirectDue(PlayerbotAI* botAI);
bool IsLkBraked(PlayerbotAI* botAI);
bool IsLkAddBraked(PlayerbotAI* botAI);
bool IsLkBrakedOn(PlayerbotAI* botAI, Unit* unit);
bool IsLkMinionBraked(PlayerbotAI* botAI, Unit* unit);
bool HasLkBrakedMinion(PlayerbotAI* botAI);
}

#endif
