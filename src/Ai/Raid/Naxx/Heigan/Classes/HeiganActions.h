/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_HEIGANACTIONS_H
#define PLAYERBOTS_HEIGANACTIONS_H

#include <string>

#include "HeiganBossHelper.h"
#include "MovementActions.h"

class HeiganDanceAction : public MovementAction
{
public:
    HeiganDanceAction(PlayerbotAI* botAI, std::string const name) : MovementAction(botAI, name), helper(botAI) {}

protected:
    bool MoveToSafeZone(float tolerance);
    bool MoveToPlatform();

    HeiganBossHelper helper;
};

class HeiganDanceMeleeAction : public HeiganDanceAction
{
public:
    static constexpr char const* Name = "heigan dance melee";

    HeiganDanceMeleeAction(PlayerbotAI* botAI) : HeiganDanceAction(botAI, Name) {}
    virtual bool Execute(Event event);
};

class HeiganDispelDecrepitFeverAction : public Action
{
public:
    static constexpr char const* Name = "heigan dispel decrepit fever";

    HeiganDispelDecrepitFeverAction(PlayerbotAI* botAI) : Action(botAI, Name), helper(botAI) {}
    bool Execute(Event event) override;
    bool isUseful() override;

private:
    Unit* GetDecrepitFeverTarget() const;
    bool CanDispelDisease() const;

    HeiganBossHelper helper;
};

class HeiganDanceRangedAction : public HeiganDanceAction
{
public:
    static constexpr char const* Name = "heigan dance ranged";

    HeiganDanceRangedAction(PlayerbotAI* botAI) : HeiganDanceAction(botAI, Name) {}
    virtual bool Execute(Event event);
};

#endif
