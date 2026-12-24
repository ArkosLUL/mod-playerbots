/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSTRASHACTIONS_H
#define PLAYERBOTS_RSTRASHACTIONS_H

#include "RSMinibossRows.h"
#include "TrashDefensives.h"
#include "TrashInterrupts.h"
#include "TrashPack.h"
#include "TrashPlaces.h"
#include "TrashTanks.h"

class RsTrashStepAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs trash step";

    RsTrashStepAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsTrash::GetTrashStep) {}
};

class RsTrashInterruptAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs trash interrupt";

    RsTrashInterruptAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsTrash::GetTrashInterrupt) {}
};

class RsTrashTauntAction : public RsTauntAction
{
public:
    static constexpr char const* Name = "rs trash taunt";

    RsTrashTauntAction(PlayerbotAI* botAI) : RsTauntAction(botAI, Name, &RsTrash::GetTrashTaunt) {}
};

class RsTrashDefensiveAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs trash tank defensive";

    RsTrashDefensiveAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsTrash::GetTrashDefensive) {}
};

class RsTrashRedirectAction : public RsRedirectAction
{
public:
    static constexpr char const* Name = "rs trash redirect";

    RsTrashRedirectAction(PlayerbotAI* botAI) : RsRedirectAction(botAI, Name, &RsTrash::GetTrashRedirect) {}
};

class RsTrashStandAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs trash stand";

    RsTrashStandAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsTrash::GetTrashStand) {}
};

class RsTrashDisarmAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs trash disarm";

    RsTrashDisarmAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsTrash::GetTrashDisarm) {}
};

class RsTrashTargetAction : public RsTargetAction
{
public:
    static constexpr char const* Name = "rs trash target";

    RsTrashTargetAction(PlayerbotAI* botAI) : RsTargetAction(botAI, Name, &RsTrash::GetTrashTarget) {}
};

#endif
