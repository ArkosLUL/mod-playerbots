/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionDefensives.h"

#include "EncounterHelpers.h"
#include "OSShared.h"
#include "Player.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SartharionDrakes.h"
#include "SartharionWindows.h"

namespace OsSartharion
{
namespace
{
bool HoldsLandedDrake(Player* tank)
{
    for (Unit* drake : LandedDrakes(tank))
        if (drake->GetVictim() == tank)
            return true;

    return false;
}

bool IsHumanTank(Player* tank) { return tank && tank->IsAlive() && !IsOsDutyBot(tank); }
}

bool OffTankCooldownWindowOpen(Player* bot)
{
    return bot && bot->GetHealthPct() < OFF_TANK_COOLDOWN_PCT && HoldsLandedDrake(bot);
}

void CallHumanTanks(Player* sender)
{
    Player* mainTank = EncounterHelpers::GetGroupMainTank(sender);
    if (IsHumanTank(mainTank) && OnThePlatform(mainTank))
    {
        TankCooldownWindow const window = MainTankCooldownWindow(mainTank);
        uint32 const spellId =
            window != TankCooldownWindow::Closed ? ReadyTankDefensiveSpell(mainTank, false, 0, 0) : 0;
        if (spellId)
        {
            char const* why = "you are low";
            if (window == TankCooldownWindow::GiftWave)
                why = "a wave under Gift of Twilight";
            else if (window == TankCooldownWindow::TormentWave)
                why = "a wave under Twilight Torment";
            CallHumanTankDefensive(sender, mainTank, spellId, 0, why, "sartharion.humancall");
        }
    }

    Player* offTank = GetOffTank(sender);
    if (IsHumanTank(offTank) && offTank != mainTank && OffTankCooldownWindowOpen(offTank))
    {
        if (uint32 const spellId = ReadyTankDefensiveSpell(offTank, false, 0, 0))
            CallHumanTankDefensive(sender, offTank, spellId, 0, "you are low on a drake", "sartharion.humancall");
    }
}
}
