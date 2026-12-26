/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCFACTIONCHAMPIONSBALLCOMMON_H
#define PLAYERBOTS_TOCFACTIONCHAMPIONSBALLCOMMON_H

#include <array>
#include <vector>

#include "FactionChampionsCommon.h"

class SpellInfo;

namespace ToCFactionChampionsFight
{
inline constexpr std::array<uint32, 1> INTIMIDATING_SHOUT = {5246};
inline constexpr std::array<uint32, 4> PSYCHIC_SCREAM = {10890, 10888, 8124, 8122};
inline constexpr std::array<uint32, 1> HUNGERING_COLD = {49203};
inline constexpr std::array<uint32, 2> HOWL_OF_TERROR = {17928, 5484};
inline constexpr std::array<uint32, 6> FROST_NOVA = {42917, 27088, 10230, 6131, 865, 122};

Point Rotate(Point v, float degrees);
Point Toward(Point from, Point to);
Position Along(Position const& from, Point dir, float distance);
SpellInfo const* ReadyInstant(Player* player, uint32 rank);
float SpellRadius(SpellInfo const* info, Unit* caster);
bool Clear(Position const& spot, std::vector<HazardCircle> const& hazards);
std::vector<Unit*> MeleeOf(std::vector<Unit*> const& champions);
float Clearance(std::vector<Unit*> const& champions, Position const& spot);
}

#endif
