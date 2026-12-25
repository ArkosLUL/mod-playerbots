/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GROBBULUSACTIONS_H
#define PLAYERBOTS_GROBBULUSACTIONS_H

#include <cmath>

#include "MovementActions.h"
#include "Playerbots.h"

class GrobbulusGoBehindAction : public MovementAction
{
public:
    static constexpr char const* Name = "grobbulus go behind the boss";

    GrobbulusGoBehindAction(PlayerbotAI* botAI, float distance = 24.0f, float delta_angle = M_PI / 8)
        : MovementAction(botAI, Name)
    {
        this->distance = distance;
        this->delta_angle = delta_angle;
    }
    virtual bool Execute(Event event);

protected:
    float distance, delta_angle;
};

class GrobbulusRotateAction : public RotateAroundTheCenterPointAction
{
public:
    static constexpr char const* Name = "rotate grobbulus";

    GrobbulusRotateAction(PlayerbotAI* botAI)
        : RotateAroundTheCenterPointAction(botAI, Name, 3281.23f, -3310.38f, 35.0f, 8, true, M_PI)
    {
    }
    virtual bool isUseful() override
    {
        return RotateAroundTheCenterPointAction::isUseful() && PlayerbotAI::IsMainTank(bot) &&
               AI_VALUE2(bool, "has aggro", "boss target");
    }
    uint32 GetCurrWaypoint() override;
};

// MoveInsideAction names itself "move inside", so Name only registers.
class GrobblulusMoveCenterAction : public MoveInsideAction
{
public:
    static constexpr char const* Name = "grobbulus move center";

    GrobblulusMoveCenterAction(PlayerbotAI* botAI) : MoveInsideAction(botAI, 3281.23f, -3310.38f, 5.0f) {}
};

class GrobbulusMoveAwayAction : public MovementAction
{
public:
    static constexpr char const* Name = "grobbulus move away";

    GrobbulusMoveAwayAction(PlayerbotAI* botAI, float distance = 18.0f)
        : MovementAction(botAI, Name), distance(distance)
    {
    }
    bool Execute(Event event) override;

private:
    float distance;
};

#endif
