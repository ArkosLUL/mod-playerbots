/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_KELTHUZADACTIONS_H
#define PLAYERBOTS_KELTHUZADACTIONS_H

#include "AttackAction.h"
#include "KelthuzadBossHelper.h"
#include "MovementActions.h"

class KelthuzadChooseTargetAction : public AttackAction
{
public:
    static constexpr char const* Name = "kel'thuzad choose target";

    KelthuzadChooseTargetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    virtual bool Execute(Event event);

private:
    KelthuzadBossHelper helper;
};

class KelthuzadPositionAction : public MovementAction
{
public:
    static constexpr char const* Name = "kel'thuzad position";

    KelthuzadPositionAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    virtual bool Execute(Event event);

private:
    KelthuzadBossHelper helper;
};

class KelthuzadFleeShadowFissureAction : public MovementAction
{
public:
    static constexpr char const* Name = "kel'thuzad flee shadow fissure";

    KelthuzadFleeShadowFissureAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    KelthuzadBossHelper helper;
};

class KelthuzadMisdirectBossToMainTankAction : public AttackAction
{
public:
    static constexpr char const* Name = "kel'thuzad misdirect boss to main tank";

    KelthuzadMisdirectBossToMainTankAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    KelthuzadBossHelper helper;
};

class KelthuzadCycloneChainedAction : public MovementAction
{
public:
    static constexpr char const* Name = "kel'thuzad cyclone chained";

    KelthuzadCycloneChainedAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;

private:
    KelthuzadBossHelper helper;
};

#endif
