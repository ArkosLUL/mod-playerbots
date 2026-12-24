/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHYSICALACTIONS_H
#define PLAYERBOTS_RSHALIONPHYSICALACTIONS_H

#include "AttackAction.h"
#include "HalionPhysical.h"
#include "MovementActions.h"
#include "RSData.h"

class RsHalionStartPositionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion start position";

    RsHalionStartPositionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionCombustionAction : public MoveAwayFromPlayerWithDebuffAction
{
public:
    static constexpr char const* Name = "rs halion combustion";

    RsHalionCombustionAction(PlayerbotAI* botAI)
        : MoveAwayFromPlayerWithDebuffAction(botAI, Name, SPELL_MARK_OF_COMBUSTION,
                                             RsHalion::RS_HALION_COMBUSTION_RANGE) {}
    bool Execute(Event event) override;
};

class RsHalionMeteorAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion meteor";

    RsHalionMeteorAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionTankPositionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion tank position";

    RsHalionTankPositionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionAvoidConesAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion avoid cones";

    RsHalionAvoidConesAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
