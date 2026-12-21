/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSATOMBMODEL_H
#define PLAYERBOTS_ICCSINDRAGOSATOMBMODEL_H

#include <vector>

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"

class Player;
class PlayerbotAI;
class SpellInfo;
class Unit;

namespace IccSindragosa
{
struct SgState;
struct TombInfo;
struct TombLedger;

struct SgActionShape
{
    SpellInfo const* info = nullptr;
    float radius = 0.0f;
    bool area = false;
    bool atCaster = false;
    bool chain = false;
    bool around = false;
};

void UpdateTombModel(SgState& st, std::vector<Player*> const& members, uint32 now);
int32 SgHorizonLeftMs(SgState const& st, uint32 now);
TombLedger const* FindLedger(SgState const& st, ObjectGuid const& guid);
float SgTombSparePct(SgState const& st, TombInfo const& tomb);
bool SgTombOpen(SgState const& st, TombInfo const& tomb);
float SgAreaRadius(SpellInfo const* info, Unit* caster);
uint32 SgLandMs(Unit* caster, SpellInfo const* info, Position const& at);
bool SgAirActionFits(PlayerbotAI* botAI, SgActionShape const& shape, Unit* target);
bool SgAirAoeFits(PlayerbotAI* botAI, SpellInfo const* info, Position const& at);
bool SgSwingStops(PlayerbotAI* botAI, Unit* attacker, Unit* victim, bool ranged);
}

#endif
