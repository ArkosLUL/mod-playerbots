/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsTargets.h"

#include <string>

#include "GormokSnobolds.h"
#include "JormungarsCommon.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"

namespace ToCNorthrendBeasts
{
namespace
{
bool IsBeastsSkullTarget(Unit* unit)
{
    switch (static_cast<ToCNpcs>(unit->GetEntry()))
    {
        case ToCNpcs::NPC_GORMOK:
        case ToCNpcs::NPC_ACIDMAW:
        case ToCNpcs::NPC_DREADSCALE:
        case ToCNpcs::NPC_ICEHOWL:
        case ToCNpcs::NPC_SNOBOLD_VASSAL:
            return true;
        default:
            return false;
    }
}

char const* DpsBranchName(BeastsDpsBranch branch)
{
    switch (branch)
    {
        case BeastsDpsBranch::Skull:
            return "skull";
        case BeastsDpsBranch::Snobold:
            return "snobold";
        case BeastsDpsBranch::Gormok:
            return "gormok";
        case BeastsDpsBranch::Acidmaw:
            return "acidmaw";
        case BeastsDpsBranch::MobileWorm:
            return "mobile";
        case BeastsDpsBranch::Icehowl:
            return "icehowl";
        default:
            return "none";
    }
}

BeastsDpsPick ResolveDpsPick(PlayerbotAI* botAI)
{
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsBeastsSkullTarget))
    {
        if (RaidObs::Active())
            GetGormokSnoboldPick(botAI);

        return {skull, BeastsDpsBranch::Skull};
    }

    if (Unit* snobold = GetGormokSnoboldPick(botAI))
        return {snobold, BeastsDpsBranch::Snobold};

    if (Unit* gormok = GetEngagedBeast(botAI, NorthrendBeast::Gormok))
        return {gormok, BeastsDpsBranch::Gormok};

    Unit* worm = GetBeastOfDuty(botAI, BeastsTankDuty::WormMobile);
    Unit* acidmaw = GetEngagedBeast(botAI, NorthrendBeast::Acidmaw);
    if (acidmaw && !IsWormSubmerged(acidmaw))
    {
        Map* map = nullptr;
        BeastsState const* state = BeastsStateOf(botAI, map);
        bool const dreadscaleLower =
            !GetEngagedBeast(botAI, NorthrendBeast::Dreadscale) || (state && state->meleeOnAcidmaw);
        if (PlayerbotAI::IsRanged(botAI->GetBot()) || acidmaw == worm || dreadscaleLower)
            return {acidmaw, BeastsDpsBranch::Acidmaw};
    }

    if (worm && !IsWormSubmerged(worm))
        return {worm, BeastsDpsBranch::MobileWorm};

    if (Unit* icehowl = GetEngagedBeast(botAI, NorthrendBeast::Icehowl))
        return {icehowl, BeastsDpsBranch::Icehowl};

    return {};
}
}

BeastsDpsPick GetBeastsDpsTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !IsRaidDpsBot(bot))
        return {};

    BeastsDpsPick const pick = ResolveDpsPick(botAI);
    if (RaidObs::Active())
    {
        std::string note = "none";
        if (pick.unit)
            note = std::string(DpsBranchName(pick.branch)) + " " + RaidObs::DescribeAssignment(pick.unit->GetGUID());

        RaidObs::NoteDerived(bot, "nb.dps", note);
    }

    return pick;
}
}
