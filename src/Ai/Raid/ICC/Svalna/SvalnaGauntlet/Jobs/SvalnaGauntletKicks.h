/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSVALNAGAUNTLETKICKS_H
#define PLAYERBOTS_ICCSVALNAGAUNTLETKICKS_H

#include "SvalnaCommon.h"

namespace IccSvalna
{
struct CastToStop
{
    uint8 order = 0;
    char const* note = nullptr;
    Stop stop = Stop::Kick;
};

bool CastToStopOf(Creature* add, CastToStop& cast);
Unit* GetSsGauntletInterrupt(PlayerbotAI* botAI, char const*& spell);
}

#endif
