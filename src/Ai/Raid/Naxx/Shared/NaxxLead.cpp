/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxLead.h"
#include "EncounterHelpers.h"
#include "NaxxFight.h"
#include "NaxxHold.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "ThreatManager.h"
#include "Timer.h"

namespace Naxxramas
{
namespace
{
constexpr uint32 HELD_MS = 3000;
constexpr uint32 LATEST_MS = 10000;

bool IsFighter(Player* member) { return PlayerbotAI::IsTank(member) || IsRaidDpsBot(member); }

bool Follows(TankLead const& lead, Player* bot)
{
    return lead.tank && lead.tank != bot->GetGUID() && IsFighter(bot);
}

Player* ThreatRival(Unit* boss, Player* tank)
{
    Player* holder = RaidRows::HeldBy(boss);
    Player* rival = holder && PlayerbotAI::IsTank(holder) ? holder : tank;
    return rival && boss->GetThreatMgr().GetThreat(rival) > 0.0f ? rival : nullptr;
}

bool Braked(TankLead const& lead, Player* bot) { return Follows(lead, bot) && lead.braked.count(bot->GetGUID()); }
}

void UpdateLead(TankLead& lead, Player* bot, Unit* boss, Player* tank, uint32 fightMs)
{
    uint32 const now = getMSTime();
    lead.tank = tank ? tank->GetGUID() : ObjectGuid::Empty;
    if (!tank || boss->GetVictim() != tank)
        lead.heldSinceMs = 0;
    else if (!lead.heldSinceMs)
        lead.heldSinceMs = now;

    bool const held = lead.heldSinceMs && getMSTimeDiff(lead.heldSinceMs, now) >= HELD_MS;
    lead.opened = lead.opened.Get() || held || fightMs >= LATEST_MS;
    UpdateBraked(lead.braked, bot, boss, ThreatRival(boss, tank), &IsFighter);
}

bool AwaitsLead(TankLead const& lead, Player* bot) { return Follows(lead, bot) && !lead.opened.Get(); }

void KeepLead(TankLead const& lead, Player* bot, Unit* boss)
{
    if (AwaitsLead(lead, bot))
        StopDamage(bot, boss);
    else if (Braked(lead, bot))
        EncounterHelpers::StopAttackingTarget(bot, boss);
}

bool BreaksLead(TankLead const& lead, Player* bot, Action* action, RaidSplashCache& splash, Unit* boss)
{
    return (AwaitsLead(lead, bot) || Braked(lead, bot)) && DamagesHeld(bot, action, splash, boss);
}
}
