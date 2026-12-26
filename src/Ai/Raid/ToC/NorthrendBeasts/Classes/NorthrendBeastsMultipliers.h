#ifndef PLAYERBOTS_RAID_TOCMULTIPLIERS_NORTHRENDBEASTS_H
#define PLAYERBOTS_RAID_TOCMULTIPLIERS_NORTHRENDBEASTS_H

#include "Multiplier.h"
#include "RaidBurstWindow.h"
#include "RaidCombatHelpers.h"

class NorthrendBeastsVeto : public Multiplier
{
public:
    using Covers = bool (*)(Action*);
    using Holds = bool (*)(Player*);

    NorthrendBeastsVeto(PlayerbotAI* botAI, char const* name, Covers covers, Holds holds)
        : Multiplier(botAI, name), _covers(covers), _holds(holds) {}
    float GetValue(Action* action) override
    {
        return _covered.Get(action, [this, action] { return _covers(action); }) && _holds(bot) ? 0.0f : 1.0f;
    }

private:
    Covers _covers;
    Holds _holds;
    RaidActionCache<bool> _covered;
};

namespace ToCNorthrendBeasts
{
bool LeavesCarrierWalk(Action* action);
bool LeavesWormWalk(Action* action);
bool LeavesChargeDodge(Action* action);
bool MovesInFormation(Action* action);
bool RunsIntoMelee(Action* action);
bool RedirectsByClass(Action* action);
}

RaidBurstWindow ToCNorthrendBeastsBurstWindow(PlayerbotAI* botAI);

#endif
