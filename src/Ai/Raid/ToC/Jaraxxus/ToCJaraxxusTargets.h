/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCJARAXXUSTARGETS_H
#define PLAYERBOTS_TOCJARAXXUSTARGETS_H

#include "ToCJaraxxusState.h"

namespace ToCJaraxxus
{
Unit* GetJaraxxusFocusAdd(PlayerbotAI* botAI);
void TraceFocus(PlayerbotAI* botAI, JaraxxusState& state);
bool JaraxxusThreatCapped(Player* bot);
Unit* GetJaraxxusDpsTarget(PlayerbotAI* botAI);
}

#endif
