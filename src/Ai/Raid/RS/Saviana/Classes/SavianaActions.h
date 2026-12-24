/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANAACTIONS_H
#define PLAYERBOTS_RSSAVIANAACTIONS_H

#include "RSMinibossRows.h"
#include "RaidResistAura.h"
#include "SavianaDefensives.h"
#include "SavianaPlaces.h"
#include "SavianaTanks.h"

class RsSavianaRunAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs saviana beacon run";

    RsSavianaRunAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsSaviana::GetSavianaRun) {}
};

class RsSavianaSideStepAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs saviana side step";

    RsSavianaSideStepAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsSaviana::GetSavianaSideStep) {}
};

class RsSavianaTauntAction : public RsTauntAction
{
public:
    static constexpr char const* Name = "rs saviana taunt";

    RsSavianaTauntAction(PlayerbotAI* botAI) : RsTauntAction(botAI, Name, &RsSaviana::GetSavianaTaunt) {}
};

class RsSavianaTranquilizeAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs saviana tranquilize";

    RsSavianaTranquilizeAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsSaviana::GetSavianaTranquilize) {}
};

class RsSavianaDefensiveAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs saviana tank defensive";

    RsSavianaDefensiveAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsSaviana::GetSavianaDefensive) {}
};

class RsSavianaCoverAction : public RsCoverAction
{
public:
    static constexpr char const* Name = "rs saviana cover";

    RsSavianaCoverAction(PlayerbotAI* botAI) : RsCoverAction(botAI, Name, &RsSaviana::GetSavianaCover) {}
};

class RsSavianaStandAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs saviana stand";

    RsSavianaStandAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsSaviana::GetSavianaStand) {}
};

class RsSavianaYieldAction : public RsYieldAction
{
public:
    static constexpr char const* Name = "rs saviana yield";

    RsSavianaYieldAction(PlayerbotAI* botAI) : RsYieldAction(botAI, Name, &RsSaviana::GetSavianaYield) {}
};

class RsSavianaTargetAction : public RsTargetAction
{
public:
    static constexpr char const* Name = "rs saviana target";

    RsSavianaTargetAction(PlayerbotAI* botAI) : RsTargetAction(botAI, Name, &RsSaviana::GetSavianaTarget) {}
};

class RsSavianaResistAuraAction : public RaidRaiseResistAuraAction
{
public:
    static constexpr char const* Name = "rs saviana resistance aura";

    RsSavianaResistAuraAction(PlayerbotAI* botAI)
        : RaidRaiseResistAuraAction(botAI, Name, RsSaviana::SAV_RESIST_AURA) {}
};

#endif
