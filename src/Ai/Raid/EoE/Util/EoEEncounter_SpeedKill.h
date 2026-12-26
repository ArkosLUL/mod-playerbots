/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_EOEENCOUNTER_SPEEDKILL_H
#define PLAYERBOTS_EOEENCOUNTER_SPEEDKILL_H

#include "EoEEncounter_Malygos.h"

#include <string>
#include <vector>

class Player;
class PlayerbotAI;
class SpellInfo;
class Unit;

bool MalygosSpeedKillRuns(Player* bot);
bool MalygosSpeedKillReleased(Player* bot);
bool MalygosSpeedKillOpens(Player* bot);
bool IsLeftBanishedByMalygosSpeedKill(Unit* spark);

bool MalygosSpeedKillHoldsPetStuns(Player* bot);
bool MalygosSpeedKillNoticeOpen(PlayerbotAI* botAI);
void TickMalygosSpeedKill(PlayerbotAI* botAI);
void EndMalygosSpeedKill(Player* bot);

MalygosP1Hold ResolveMalygosSpeedKillHold(PlayerbotAI* botAI, bool intro);
bool MalygosSpeedKillStandsStill(Player* bot);

Unit* GetMalygosSpeedKillSpark(PlayerbotAI* botAI, Unit* currentTarget);
bool IsMalygosSpeedKillSparkSpared(Player* bot, Unit* spark);
bool MalygosSpeedKillHoldsFire(Player* bot);
bool MalygosSpeedKillShieldsSparks(Player* bot);
bool IsNearMalygosSpeedKillPool(Player* bot, Unit* unit, float reach);

bool MalygosSpeedKillKeepsForDuty(Player* bot, SpellInfo const* info);

enum class MalygosAddsStep : uint8
{
    None,
    Hold,
    Stand,
    Follow,
};

struct MalygosAddsHold
{
    MalygosAddsStep step = MalygosAddsStep::None;
    float x = 0.0f;
    float y = 0.0f;
};

bool MalygosSpeedKillBurned(Player* bot);
MalygosAddsHold ResolveMalygosSpeedKillAddsHold(Player* bot, bool following);
bool MalygosSpeedKillStaysUnsheltered(Player* bot);
bool MalygosSpeedKillAllowsBubble(Player* bot, Unit* bubble);
bool MalygosSpeedKillTakesScionFirst(Player* bot);
bool MalygosSpeedKillFinishes(Player* bot);

struct MalygosBurstCooldown
{
    char const* name;
    bool needsMalygos = false;
};

std::vector<MalygosBurstCooldown> const& MalygosBurstCooldowns(Player* bot);
bool MalygosSpeedKillHoldsCooldown(PlayerbotAI* botAI, std::string const& action);
bool MalygosSpeedKillBurstOpen(PlayerbotAI* botAI);
char const* GetMalygosSpeedKillLust(PlayerbotAI* botAI);

#endif
