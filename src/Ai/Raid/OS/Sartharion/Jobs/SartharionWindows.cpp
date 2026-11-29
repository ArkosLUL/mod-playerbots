/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionWindows.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SartharionDrakes.h"
#include "SartharionState.h"
#include "SartharionTsunami.h"
#include "Unit.h"

namespace OsSartharion
{
namespace
{
char const* TankCooldownWindowName(TankCooldownWindow window)
{
    switch (window)
    {
        case TankCooldownWindow::Low:
            return "low";
        case TankCooldownWindow::GiftWave:
            return "gift";
        case TankCooldownWindow::TormentWave:
            return "torment";
        default:
            return "none";
    }
}

TankCooldownWindow ComputeMainTankCooldownWindow(Player* bot)
{
    if (bot->GetHealthPct() < MAIN_TANK_COOLDOWN_PANIC_PCT)
        return TankCooldownWindow::Low;

    if (ClassifyTsunamiWave(bot) == TsunamiWave::None)
        return TankCooldownWindow::Closed;

    if (SartharionDamageImmune(bot))
        return TankCooldownWindow::GiftWave;

    return UnderTwilightTorment(bot) ? TankCooldownWindow::TormentWave : TankCooldownWindow::Closed;
}
}

bool SartharionDamageImmune(Player* bot)
{
    Unit* boss = GetSartharion(bot);
    return boss && boss->HasAura(SpellId::GiftOfTwilightFire);
}

bool UnderTwilightTorment(Player* bot)
{
    return bot &&
           (bot->HasAura(SpellId::TwilightTormentSartharion) || bot->HasAura(SpellId::TwilightTormentVesperon));
}

bool SartharionBurstWindowOpen(Player* bot)
{
    SartharionEncounterState const* state = SartharionStateOf(bot);
    return state && state->burstWindowOpen;
}

TankCooldownWindow MainTankCooldownWindow(Player* bot)
{
    TankCooldownWindow const window = ComputeMainTankCooldownWindow(bot);
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sartharion.mtwindow", TankCooldownWindowName(window));

    return window;
}

RaidBurstWindow SartharionBurstWindow(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Unit* boss = GetSartharion(bot);
    if (!boss || !boss->IsInCombat())
        return RaidBurstWindow();

    if (SartharionDamageImmune(bot))
        return RaidBurstWindow{false, false};

    if (boss->HasAura(SpellId::SartharionBerserk) || boss->GetHealthPct() <= SARTHARION_ENRAGE_PCT)
        return RaidBurstWindow();

    bool const open = SartharionBurstWindowOpen(bot);
    return RaidBurstWindow{open, open};
}

std::vector<uint32> const& SartharionOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NpcId::Sartharion};
    return bosses;
}

void UpdateSartharionWindows(SartharionEncounterState& state, Player* bot)
{
    state.burstWindowOpen = state.burstWindowOpen || LandedShadron(bot) || ShadronGone(bot);
}
}
