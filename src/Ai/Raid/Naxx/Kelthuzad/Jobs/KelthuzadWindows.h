/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_KELTHUZADWINDOWS_H
#define PLAYERBOTS_KELTHUZADWINDOWS_H

#include <optional>

#include "KelthuzadBossHelper.h"

namespace NaxxKelthuzad
{
class BurstWindow
{
public:
    explicit BurstWindow(PlayerbotAI* botAI) : helper(botAI) {}

    std::optional<float> Value();

private:
    // Guardians of Icecrown start spawning here (boss_kelthuzad.cpp, HealthBelowPct(45)).
    static constexpr float KELTHUZAD_GUARDIAN_PCT = 45.0f;

    KelthuzadBossHelper helper;
};
}  // namespace NaxxKelthuzad

#endif
