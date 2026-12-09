/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPER_H
#define PLAYERBOTS_ICCDEATHWHISPER_H

#include "Define.h"
#include "RaidBurstWindow.h"

class PlayerbotAI;

namespace IccDeathwhisper
{
RaidBurstWindow IccDeathwhisperBurstWindow(PlayerbotAI* botAI);
uint8 IccDeathwhisperResistSchools(PlayerbotAI* botAI, uint8 previous);
bool IccDeathwhisperFrostWantsMastery(PlayerbotAI* botAI);
}

using IccDeathwhisper::IccDeathwhisperBurstWindow;
using IccDeathwhisper::IccDeathwhisperFrostWantsMastery;
using IccDeathwhisper::IccDeathwhisperResistSchools;

#endif
