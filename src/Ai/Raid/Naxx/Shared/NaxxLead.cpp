/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxLead.h"
#include "EncounterHelpers.h"
#include "HunterActions.h"
#include "NaxxFight.h"
#include "NaxxHold.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "RogueActions.h"
#include "ThreatManager.h"
#include "Timer.h"
#include <algorithm>

namespace Naxxramas
{
namespace
{
constexpr uint32 HELD_MS = 3000;
constexpr uint32 LATEST_MS = 10000;
constexpr uint32 EARLY_MS = 15000;
constexpr int32 GRIP_HEALTH_PCT = 15;

bool IsFighter(Player* member) { return PlayerbotAI::IsTank(member) || IsRaidDpsBot(member); }

bool IsLeadTank(TankLead const& lead, Player* member)
{
    return std::find(lead.tanks.begin(), lead.tanks.end(), member->GetGUID()) != lead.tanks.end();
}

bool Follows(TankLead const& lead, Player* bot)
{
    return !lead.tanks.empty() && !IsLeadTank(lead, bot) && IsFighter(bot);
}

Player* ThreatRival(Unit* boss, std::vector<Player*> const& tanks)
{
    Player* holder = RaidRows::HeldBy(boss);
    Player* rival = holder && PlayerbotAI::IsTank(holder) ? holder : tanks.empty() ? nullptr : tanks.front();
    return rival && boss->GetThreatMgr().GetThreat(rival) > 0.0f ? rival : nullptr;
}

bool OutthreatsTank(TankLead const& lead, Player* healer, Unit* boss)
{
    Player* holder = RaidRows::HeldBy(boss);
    bool const tanked = holder && (IsLeadTank(lead, holder) || PlayerbotAI::IsTank(holder));
    return !tanked || OverThreat(healer, boss, holder, false);
}

bool Braked(TankLead const& lead, Player* bot) { return Follows(lead, bot) && lead.braked.count(bot->GetGUID()); }

bool RedirectsPastLead(TankLead const& lead, Player* bot, Action* action)
{
    bool const redirects =
        (bot->getClass() == CLASS_ROGUE && dynamic_cast<CastTricksOfTheTradeAction*>(action)) ||
        (bot->getClass() == CLASS_HUNTER && dynamic_cast<CastMisdirectionOnMainTankAction*>(action));
    Unit* pick = redirects ? action->GetTarget() : nullptr;
    Player* receiver = pick ? pick->ToPlayer() : nullptr;
    return receiver && !IsLeadTank(lead, receiver);
}
}

bool HasGrip(Player* tank, Unit* boss)
{
    return boss->GetThreatMgr().GetThreat(tank) >= tank->CountPctFromMaxHealth(GRIP_HEALTH_PCT);
}

void UpdateLead(TankLead& lead, Player* bot, Unit* boss, std::vector<Player*> const& tanks, uint32 fightMs)
{
    uint32 const now = getMSTime();
    Player* holder = RaidRows::HeldBy(boss);
    lead.tanks.clear();
    for (Player* tank : tanks)
        lead.tanks.push_back(tank->GetGUID());

    if (std::find(tanks.begin(), tanks.end(), holder) == tanks.end())
        lead.heldSinceMs = 0;
    else if (!lead.heldSinceMs)
        lead.heldSinceMs = now;

    bool const held =
        lead.heldSinceMs && getMSTimeDiff(lead.heldSinceMs, now) >= HELD_MS && HasGrip(holder, boss);
    lead.opened = lead.opened.Get() || held || fightMs >= LATEST_MS;
    lead.early = fightMs < EARLY_MS;
    UpdateBraked(lead.braked, bot, boss, ThreatRival(boss, tanks),
                 [&lead](Player* member) { return Follows(lead, member); });
}

void UpdateLead(TankLead& lead, Player* bot, Unit* boss, Player* tank, uint32 fightMs)
{
    UpdateLead(lead, bot, boss, tank ? std::vector<Player*>{tank} : std::vector<Player*>{}, fightMs);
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
    return RedirectsPastLead(lead, bot, action) ||
           ((AwaitsLead(lead, bot) || Braked(lead, bot)) && DamagesHeld(bot, action, splash, boss));
}

bool HealsEarly(TankLead const& lead, Player* bot, Action* action, RaidSplashCache& splash, Unit* boss)
{
    if (lead.tanks.empty() || !PlayerbotAI::IsHeal(bot))
        return false;

    bool const waits = !lead.opened.Get() || (lead.early && OutthreatsTank(lead, bot, boss));
    return waits && splash.Of(action).cast && !HelpsLowAlly(bot, action->GetTarget());
}
}
