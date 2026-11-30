/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SartharionTriggers.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "SartharionDefensives.h"
#include "SartharionDodges.h"
#include "SartharionDrakes.h"
#include "SartharionHealing.h"
#include "SartharionRealm.h"
#include "SartharionTanks.h"
#include "SartharionTargets.h"
#include "SartharionTsunami.h"
#include "SartharionWindows.h"
#include "SharedDefines.h"

#include <cmath>

using namespace OsSartharion;

bool SartharionTargetTrigger::IsActive()
{
    Unit* pick = GetSartharionTarget(botAI);
    if (!pick)
        return false;

    return AI_VALUE(Unit*, "current target") != pick || RaidPetOffPick(botAI, pick);
}

bool SartharionOffTankCooldownTrigger::IsActive()
{
    if (!IsOffTank(bot) || !OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    return OffTankCooldownWindowOpen(bot) && NextTankDefensive(botAI, bot, nullptr) != 0;
}

bool SartharionMeleePositioningTrigger::IsActive()
{
    if (!PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsMainTank(bot) || IsOffTank(bot))
        return false;

    return SartharionEncounterActive(bot) && bot->IsInCombat();
}

bool SartharionTsunamiCorridorTrigger::IsActive() { return NeedsTsunamiDodge(bot); }

bool SartharionTwilightFissureTrigger::IsActive() { return NeedsFissureDodge(bot); }

bool SartharionMainTankHoldTrigger::IsActive()
{
    return PlayerbotAI::IsMainTank(bot) && OnThePlatform(bot) && SartharionEncounterActive(bot);
}

bool SartharionDrakeLandingTrigger::IsActive()
{
    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    if (!IsOffTank(bot) && !(PlayerbotAI::IsMelee(bot) && PlayerbotAI::IsDps(bot)))
        return false;

    return LandingDrake(bot) != nullptr;
}

bool SartharionOffTankHoldTrigger::IsActive()
{
    return IsOffTank(bot) && OnThePlatform(bot) && SartharionEncounterActive(bot) && GetOffTank(bot);
}

bool SartharionRedirectThreatTrigger::IsActive()
{
    if (bot->getClass() != CLASS_HUNTER && bot->getClass() != CLASS_ROGUE)
        return false;

    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    Player* tank = RedirectTankFor(bot);
    return tank && tank != bot;
}

bool SartharionMainTankCooldownTrigger::IsActive()
{
    if (!PlayerbotAI::IsMainTank(bot) || !OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    return MainTankCooldownWindow(bot) != TankCooldownWindow::Closed && NextTankDefensive(botAI, bot, nullptr) != 0;
}

bool SartharionBeaconTrigger::IsActive() { return BeaconDueOn(botAI) != nullptr; }

bool SartharionWaveHotTrigger::IsActive() { return WaveHotFor(botAI).spellId != 0; }

bool SartharionDemoralizeTrigger::IsActive() { return DemoralizeTargetFor(botAI) != nullptr; }

bool SartharionTranquilizeTrigger::IsActive()
{
    if (bot->getClass() != CLASS_HUNTER || !OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    return TranquilizeTargetFor(bot) != nullptr;
}

bool SartharionRaidHoldTrigger::IsActive()
{
    if (!PlayerbotAI::IsRanged(bot) && !PlayerbotAI::IsHeal(bot))
        return false;

    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    if (std::abs(bot->GetPositionY() - SafeCorridorY(bot)) > CORRIDOR_ARRIVAL_TOLERANCE)
        return true;

    return std::abs(bot->GetPositionX() - RaidLineX(bot)) > RAID_LINE_TOLERANCE_X;
}

bool SartharionFlankTrigger::IsActive()
{
    if (!PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsMainTank(bot) || IsOffTank(bot))
        return false;

    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    Unit* boss = GetSartharion(bot);
    if (!boss || bot->GetVictim() != boss)
        return false;

    return InSartharionCone(boss, *bot) || bot->GetPositionY() < boss->GetPositionY();
}

bool SartharionDrakeRearTrigger::IsActive()
{
    if (!PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsMainTank(bot) || IsOffTank(bot))
        return false;

    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    Unit* drake = bot->GetVictim();
    if (!drake || !IsDrakeEntry(drake->GetEntry()))
        return false;

    return !BehindDrake(drake, *bot) || InFlameBreath(GetSartharion(bot), *bot);
}

bool SartharionTankShapeshiftTrigger::IsActive()
{
    if (bot->getClass() != CLASS_DRUID || !PlayerbotAI::IsTank(bot))
        return false;

    if (!OnThePlatform(bot) || !SartharionEncounterActive(bot))
        return false;

    if (!botAI->CanCastSpell("dire bear form", bot) && !botAI->CanCastSpell("bear form", bot))
        return false;

    return !botAI->HasAnyAuraOf(bot, "dire bear form", "bear form", nullptr);
}

bool SartharionOffPlatformTrigger::IsActive() { return NeedsPlatformReturn(bot); }

bool SartharionPortalEnterTrigger::IsActive()
{
    if (!SartharionEncounterActive(bot) || HasTwilightShift(bot) || !PortalSquadMember(bot))
        return false;

    if (!TwilightRealmWorthEntering(bot))
    {
        if (RaidObs::Active())
            RaidObs::NoteDerived(bot, "sartharion.realm", "notworth");

        return false;
    }

    if (LastPlatformHealer(bot))
    {
        if (RaidObs::Active())
            RaidObs::NoteDerived(bot, "sartharion.realm", "lasthealer");

        return false;
    }

    bool const portal = bot->FindNearestGameObject(GoId::TwilightPortal, 100.0f) != nullptr;

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sartharion.realm", portal ? "enter" : "noportal");

    return portal;
}

bool SartharionRealmExitTrigger::IsActive() { return HasTwilightShift(bot) && !TwilightAddsAlive(bot); }
