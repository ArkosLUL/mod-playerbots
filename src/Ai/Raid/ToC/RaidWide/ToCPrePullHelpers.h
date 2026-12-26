#ifndef PLAYERBOTS_TOCPREPULLHELPERS_H
#define PLAYERBOTS_TOCPREPULLHELPERS_H

#include "RaidPrePull.h"
#include "ToCData.h"

class PlayerbotAI;
class Unit;

namespace TrialOfTheCrusaderHelpers
{

RaidPrePullArrival ToCPrePullArrival(PlayerbotAI* botAI);
RaidPrePullJob ToCPrePullJob(PlayerbotAI* botAI, uint32 arrival, ObjectGuid selected);
std::string ToCPrePullMissing(PlayerbotAI* botAI, uint32 arrival, Unit* selected);

inline constexpr RaidPrePullConfig TOC_PRE_PULL{TRIAL_OF_THE_CRUSADER_MAP_ID, &ToCPrePullArrival, &ToCPrePullJob,
                                                &ToCPrePullMissing};

}

#endif
