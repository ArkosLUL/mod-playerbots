/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSSAVIANATRIGGERS_H
#define PLAYERBOTS_RSSAVIANATRIGGERS_H

#include "RSMinibossRows.h"
#include "RaidResistAura.h"
#include "SavianaDefensives.h"
#include "SavianaPlaces.h"
#include "SavianaTanks.h"

class RsSavianaRunTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs saviana beacon run";

    RsSavianaRunTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsSaviana::GetSavianaRun) {}
};

class RsSavianaSideStepTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs saviana side step";

    RsSavianaSideStepTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsSaviana::GetSavianaSideStep) {}
};

class RsSavianaTauntTrigger : public RsTauntTrigger
{
public:
    static constexpr char const* Name = "rs saviana taunt";

    RsSavianaTauntTrigger(PlayerbotAI* botAI) : RsTauntTrigger(botAI, Name, &RsSaviana::GetSavianaTaunt) {}
};

class RsSavianaTranquilizeTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs saviana tranquilize";

    RsSavianaTranquilizeTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsSaviana::GetSavianaTranquilize) {}
};

class RsSavianaDefensiveTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs saviana tank defensive";

    RsSavianaDefensiveTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsSaviana::GetSavianaDefensive) {}
};

class RsSavianaCoverTrigger : public RsCoverTrigger
{
public:
    static constexpr char const* Name = "rs saviana cover";

    RsSavianaCoverTrigger(PlayerbotAI* botAI) : RsCoverTrigger(botAI, Name, &RsSaviana::GetSavianaCover) {}
};

class RsSavianaStandTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs saviana stand";

    RsSavianaStandTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsSaviana::GetSavianaStand) {}
};

class RsSavianaYieldTrigger : public RsYieldTrigger
{
public:
    static constexpr char const* Name = "rs saviana yield";

    RsSavianaYieldTrigger(PlayerbotAI* botAI) : RsYieldTrigger(botAI, Name, &RsSaviana::GetSavianaYield) {}
};

class RsSavianaTargetTrigger : public RsTargetTrigger
{
public:
    static constexpr char const* Name = "rs saviana target";

    RsSavianaTargetTrigger(PlayerbotAI* botAI) : RsTargetTrigger(botAI, Name, &RsSaviana::GetSavianaTarget) {}
};

class RsSavianaMeleeFlankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs saviana melee flank";

    RsSavianaMeleeFlankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override { return RsSaviana::IsSavianaFrontMelee(botAI); }
};

class RsSavianaResistAuraTrigger : public RaidResistAuraTrigger
{
public:
    static constexpr char const* Name = "rs saviana resistance aura";

    RsSavianaResistAuraTrigger(PlayerbotAI* botAI) : RaidResistAuraTrigger(botAI, Name, RsSaviana::SAV_RESIST_AURA) {}
};

#endif
