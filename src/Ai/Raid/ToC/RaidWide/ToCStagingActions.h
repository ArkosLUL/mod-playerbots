#ifndef PLAYERBOTS_RAID_TOCACTIONS_STAGING_H
#define PLAYERBOTS_RAID_TOCACTIONS_STAGING_H

#include "NorthrendBeastsActions.h"

class ToCMoveToStagingStandAction : public NorthrendBeastsWalkAction
{
public:
    static constexpr char const* Name = "toc move to staging stand";

    ToCMoveToStagingStandAction(PlayerbotAI* botAI) : NorthrendBeastsWalkAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
