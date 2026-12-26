/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PatchwerkThreat.h"
#include "Action.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "NaxxHold.h"
#include "PatchwerkSoakers.h"
#include "PatchwerkState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDirectTargeting.h"
#include "ThreatManager.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxPatchwerk
{
namespace
{
constexpr uint32 OPENER_MS = 3000;
constexpr uint32 OPENER_LATEST_MS = 10000;
constexpr uint32 BURST_FROM_MS = 10000;
constexpr uint32 BURST_LATEST_MS = 20000;
constexpr uint32 REDIRECT_TO_MAIN_MS = 8000;

float ThreatOf(Player* bot, Player* member) { return ViewOf(bot).boss->GetThreatMgr().GetThreat(member); }

Player* LowerSoaker(Player* bot)
{
    return Lowest(Soakers(bot), [](Player*) { return true; }, [bot](Player* soaker) { return ThreatOf(bot, soaker); });
}

bool FightsHim(Player* bot, Player* tank)
{
    return ThreatOf(bot, tank) > 0.0f && ViewOf(bot).boss->IsWithinMeleeRange(tank);
}

bool TanksOn(Player* bot)
{
    Player* mainTank = MainTank(bot);
    std::vector<Player*> const soakers = Soakers(bot);
    return mainTank && FightsHim(bot, mainTank) &&
           std::all_of(soakers.begin(), soakers.end(), [bot](Player* soaker) { return FightsHim(bot, soaker); });
}

bool HoldsFire(Player* bot)
{
    return Fighting(bot) && IsRaidDpsBot(bot) && !IsSoaker(bot) && !PatchwerkStateOf(bot).opened.Get();
}

bool Braked(Player* bot) { return Fighting(bot) && PatchwerkStateOf(bot).braked.count(bot->GetGUID()); }

void UpdateBrake(PatchwerkEncounterState& state, Player* bot)
{
    Player* rival = LowerSoaker(bot);
    for (Player* member : LivingRaiders(bot))
    {
        ObjectGuid const guid = member->GetGUID();
        bool const dealer = IsRaidDpsBot(member) && !StandsOff(member) && !IsSoaker(member);
        if (rival && dealer && OverThreat(member, ViewOf(bot).boss, rival, state.braked.count(guid)))
            state.braked.insert(guid);
        else
            state.braked.erase(guid);
    }
}
}

Unit* PatchwerkTarget(Player* bot)
{
    if (!PicksTarget(bot) || HoldsFire(bot))
        return nullptr;

    return Once(ViewOf(bot).pick,
                [bot]
                {
                    Unit* skull = PlayerbotAI::IsTank(bot) ? nullptr : GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
                    return skull ? skull : ViewOf(bot).boss;
                });
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool LeavesTaunts(Player* bot)
{
    Player* holder = Fighting(bot) ? HeldBy(ViewOf(bot).boss) : nullptr;
    return Fighting(bot) && (MainTank(bot) != bot || (holder && PlayerbotAI::IsTank(holder)));
}

Unit* RedirectDump(Player* bot) { return ViewOf(bot).boss; }

Player* RedirectTank(Player* bot)
{
    Player* soaker = FightMs(bot) >= REDIRECT_TO_MAIN_MS ? LowerSoaker(bot) : nullptr;
    return soaker ? soaker : MainTank(bot);
}

bool RedirectDue(Player* bot)
{
    bool const redirects = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE;
    return redirects && PatchwerkTarget(bot) && RedirectTank(bot);
}

void KeepBrake(Player* bot)
{
    if (Braked(bot))
        EncounterHelpers::StopAttackingTarget(bot, ViewOf(bot).boss);
}

bool VetoThreat(Player* bot, Action* action, RaidSplashCache& splash)
{
    return (HoldsFire(bot) || Braked(bot)) && DamagesHeld(bot, action, splash, ViewOf(bot).boss);
}

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return Fighting(bot) && !PatchwerkStateOf(bot).burst.Get() && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

void UpdateThreat(PatchwerkEncounterState& state, Player* bot)
{
    uint32 const now = getMSTime();
    uint32 const fightMs = getMSTimeDiff(state.fightStartMs, now);
    if (!TanksOn(bot))
        state.tanksOnMs = 0;
    else if (!state.tanksOnMs)
        state.tanksOnMs = now;

    bool const tanksReady = state.tanksOnMs && getMSTimeDiff(state.tanksOnMs, now) >= OPENER_MS;
    state.opened = state.opened.Get() || tanksReady || fightMs >= OPENER_LATEST_MS;
    UpdateBrake(state, bot);
    state.burst = state.burst.Get() || fightMs >= BURST_LATEST_MS ||
                  (state.opened.Get() && fightMs >= BURST_FROM_MS && state.braked.empty());
}
}
