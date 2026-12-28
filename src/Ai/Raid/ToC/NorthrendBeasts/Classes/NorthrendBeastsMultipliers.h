#ifndef PLAYERBOTS_RAID_TOCMULTIPLIERS_NORTHRENDBEASTS_H
#define PLAYERBOTS_RAID_TOCMULTIPLIERS_NORTHRENDBEASTS_H

#include "Multiplier.h"
#include "RaidBurstWindow.h"
#include "RaidCombatHelpers.h"

class NorthrendBeastsVeto : public Multiplier
{
public:
    using Covers = bool (*)(Player*, Action*);
    using Holds = bool (*)(Player*);

    NorthrendBeastsVeto(PlayerbotAI* botAI, char const* name, Covers covers, Holds holds)
        : Multiplier(botAI, name), _covers(covers), _holds(holds) {}
    float GetValue(Action* action) override
    {
        return _covered.Get(action, [this, action] { return _covers(bot, action); }) && _holds(bot) ? 0.0f : 1.0f;
    }

private:
    Covers _covers;
    Holds _holds;
    RaidActionCache<bool> _covered;
};

namespace ToCNorthrendBeasts
{
bool LeavesCarrierWalk(Player* bot, Action* action);
bool LeavesWormWalk(Player* bot, Action* action);
bool LeavesChargeDodge(Player* bot, Action* action);
bool MovesInFormation(Player* bot, Action* action);
bool RunsIntoMelee(Player* bot, Action* action);
bool RedirectsByClass(Player* bot, Action* action);
}

RaidBurstWindow ToCNorthrendBeastsBurstWindow(PlayerbotAI* botAI);

#endif
