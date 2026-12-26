/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSBALLESCAPE_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSBALLESCAPE_H

#include <optional>

#include "FactionChampionsCommon.h"

namespace ToCFactionChampionsFight
{
struct EscapeCast
{
    uint32 spell = 0;
    Unit* target = nullptr;
    std::optional<float> facing;

    explicit operator bool() const { return spell != 0; }
};

EscapeCast EscapeOrder(Player* bot);
bool CastEscape(Player* bot);

bool CircleDue(Player* bot);
bool SummonCircle(Player* bot);
}

#endif
