/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHTRIGGERS_H
#define PLAYERBOTS_RSTRASHTRIGGERS_H

#include "RSMinibossRows.h"
#include "TrashDefensives.h"
#include "TrashInterrupts.h"
#include "TrashPack.h"
#include "TrashPlaces.h"
#include "TrashTanks.h"

class RsTrashStepTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs trash step";

    RsTrashStepTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsTrash::GetTrashStep) {}
};

class RsTrashInterruptTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs trash interrupt";

    RsTrashInterruptTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsTrash::GetTrashInterrupt) {}
};

class RsTrashTauntTrigger : public RsTauntTrigger
{
public:
    static constexpr char const* Name = "rs trash taunt";

    RsTrashTauntTrigger(PlayerbotAI* botAI) : RsTauntTrigger(botAI, Name, &RsTrash::GetTrashTaunt) {}
};

class RsTrashDefensiveTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs trash tank defensive";

    RsTrashDefensiveTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsTrash::GetTrashDefensive) {}
};

class RsTrashRedirectTrigger : public RsRedirectTrigger
{
public:
    static constexpr char const* Name = "rs trash redirect";

    RsTrashRedirectTrigger(PlayerbotAI* botAI) : RsRedirectTrigger(botAI, Name, &RsTrash::GetTrashRedirect) {}
};

class RsTrashStandTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs trash stand";

    RsTrashStandTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsTrash::GetTrashStand) {}
};

class RsTrashDisarmTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs trash disarm";

    RsTrashDisarmTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsTrash::GetTrashDisarm) {}
};

class RsTrashTargetTrigger : public RsTargetTrigger
{
public:
    static constexpr char const* Name = "rs trash target";

    RsTrashTargetTrigger(PlayerbotAI* botAI) : RsTargetTrigger(botAI, Name, &RsTrash::GetTrashTarget) {}
};

class RsTrashMeleeFlankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs trash melee flank";

    RsTrashMeleeFlankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override { return RsTrash::IsTrashFrontMelee(botAI); }
};

#endif
