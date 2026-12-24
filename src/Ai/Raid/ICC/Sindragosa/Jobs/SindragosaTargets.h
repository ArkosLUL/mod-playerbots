/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCSINDRAGOSATARGETS_H
#define PLAYERBOTS_ICCSINDRAGOSATARGETS_H

#include <vector>

#include "Define.h"
#include "ObjectGuid.h"
#include "Position.h"

class Map;
class Player;
class PlayerbotAI;
class Spell;
class SpellInfo;
class Unit;

namespace IccSindragosa
{
struct SgState;
struct TombInfo;

constexpr float SG_TOMB_REACH = 6.0f;

float HeldTombFloorPct(SgState const& st, Map const* map, TombInfo const& tomb);
bool IsSgTombHeld(SgState const& st, TombInfo const& tomb);
void UpdateTombBreak(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
void UpdateTombHands(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now);
bool SgSpellDamages(SpellInfo const* info);
float SgSpellRadius(SpellInfo const* info, Unit* caster);
void CutFlooredTombCasts(SgState const& st, std::vector<Player*> const& members);
bool IsSgMeleeTombPick(SgState const& st, Player* bot);
bool IsSgLastTombPick(SgState const& st, Player* bot);
Unit* GetSgTarget(PlayerbotAI* botAI);
bool IsSgTargetHeld(PlayerbotAI* botAI);

bool IsSgRestrained(PlayerbotAI* botAI);

constexpr uint8 SG_HOLD_HER = 1 << 0;
constexpr uint8 SG_HOLD_ALL = 1 << 1;
constexpr uint8 SG_HOLD_CAST = 1 << 2;
constexpr uint8 SG_HOLD_TOMB = 1 << 3;

struct SgHoldUnits
{
    Unit* victim = nullptr;
    Unit* target = nullptr;
    Spell* autoRepeat = nullptr;
    Unit* shot = nullptr;
};

SgHoldUnits GetSgHoldUnits(PlayerbotAI* botAI);
uint8 GetSgHoldDue(PlayerbotAI* botAI);

enum class SgTombAim : uint8
{
    Shot,
    Swing,
    Target
};

bool IsSgTombStop(PlayerbotAI* botAI, Unit* unit, SgTombAim aim);
bool IsSgPetTombStop(PlayerbotAI* botAI, Unit* pet);
bool IsSgBurstTomb(PlayerbotAI* botAI, Unit* unit);
bool IsSgOnHeldTomb(PlayerbotAI* botAI);

struct SgHeldTomb
{
    ObjectGuid guid;
    Position pos;
    float healthPct = 0.0f;
    float floorPct = 0.0f;
    float splashPct = 0.0f;
    bool worn = false;
};

void GetSgHeldTombs(PlayerbotAI* botAI, std::vector<SgHeldTomb>& out);
bool GetSgTombAoe(PlayerbotAI* botAI, uint32& spellId, Position& at);
bool SgSplashesHeldTomb(std::vector<SgHeldTomb> const& held, SpellInfo const* info, Position const& landing,
                        float radius);
}

#endif
