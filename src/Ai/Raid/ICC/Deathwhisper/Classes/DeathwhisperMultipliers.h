/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMULTIPLIERS_DEATHWHISPER_H
#define PLAYERBOTS_ICCMULTIPLIERS_DEATHWHISPER_H

#include <optional>
#include <vector>

#include "DeathwhisperDominateMind.h"
#include "Multiplier.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"

class IccLadyDeathwhisperMultiplier : public Multiplier
{
public:
    IccLadyDeathwhisperMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lady deathwhisper") {}
    float GetValue(Action* action) override;

private:
    struct Facts
    {
        bool named = false;
        float reach = 0.0f;
        CastSpellAction* cast = nullptr;
        RaidSpellIdRef spellId;
    };

    RaidSplashCache _splash;
    RaidActionCache<Facts> _facts;
    uint32 _checkedMs = 0;
    bool _due = false;
    std::vector<IccDeathwhisper::LdwSplashVictim> _victims;
};

class IccLadyDeathwhisperBrakeMultiplier : public Multiplier
{
public:
    IccLadyDeathwhisperBrakeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lady deathwhisper brake") {}
    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
};

class IccLadyDeathwhisperKickHoldMultiplier : public Multiplier
{
public:
    IccLadyDeathwhisperKickHoldMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lady deathwhisper kick hold")
    {
    }
    float GetValue(Action* action) override;
};

class IccLadyDeathwhisperShadeCastMultiplier : public Multiplier
{
public:
    IccLadyDeathwhisperShadeCastMultiplier(PlayerbotAI* botAI)
        : Multiplier(botAI, "icc lady deathwhisper shade cast hold")
    {
    }
    float GetValue(Action* action) override;

private:
    uint32 _checkedMs = 0;
    std::optional<uint32> _leadMs;
};

class IccLadyDeathwhisperKiteCastMultiplier : public Multiplier
{
public:
    IccLadyDeathwhisperKiteCastMultiplier(PlayerbotAI* botAI)
        : Multiplier(botAI, "icc lady deathwhisper kite cast hold")
    {
    }
    float GetValue(Action* action) override;

private:
    uint32 _checkedMs = 0;
    std::optional<uint32> _leadMs;
};

#endif
