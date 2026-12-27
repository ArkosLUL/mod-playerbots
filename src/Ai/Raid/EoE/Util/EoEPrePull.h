/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_EOEPREPULL_H
#define PLAYERBOTS_EOEPREPULL_H

#include "EoEData.h"
#include "RaidPrePull.h"

RaidPrePullArrival EoEPrePullArrival(PlayerbotAI* botAI);
RaidPrePullJob EoEPrePullJob(PlayerbotAI* botAI, uint32 arrival, ObjectGuid selected);
std::string EoEPrePullMissing(PlayerbotAI* botAI, uint32 arrival, Unit* selected);

inline constexpr RaidPrePullConfig EOE_PRE_PULL{EOE_MAP_ID, &EoEPrePullArrival, &EoEPrePullJob, &EoEPrePullMissing};

#endif
