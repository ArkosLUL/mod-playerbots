/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_EOEMULTIPLIERS_H
#define PLAYERBOTS_EOEMULTIPLIERS_H

#include "Multiplier.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"

#include <string>

class MalygosScionTankAssistMultiplier : public Multiplier
{
public:
    MalygosScionTankAssistMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "malygos") {}

    float GetValue(Action* action) override;
};

class MalygosThreatBrakeMultiplier : public Multiplier
{
public:
    MalygosThreatBrakeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "malygos threat brake") {}

    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
};

class MalygosTricksMultiplier : public Multiplier
{
public:
    MalygosTricksMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "malygos tricks on main tank") {}

    float GetValue(Action* action) override;

private:
    RaidActionCache<bool> _tricks;
};

class MalygosSpeedKillCooldownMultiplier : public Multiplier
{
public:
    MalygosSpeedKillCooldownMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "malygos speed kill cooldowns") {}

    float GetValue(Action* action) override;

private:
    struct Facts
    {
        bool cooldown = false;
        bool summon = false;
        std::string name;
    };

    RaidActionCache<Facts> _facts;
};

class MalygosSpeedKillFireMultiplier : public Multiplier
{
public:
    MalygosSpeedKillFireMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "malygos speed kill fire") {}

    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
};

class MalygosSpeedKillDutyMultiplier : public Multiplier
{
public:
    MalygosSpeedKillDutyMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "malygos speed kill duty") {}

    float GetValue(Action* action) override;

private:
    struct Facts
    {
        CastSpellAction* cast = nullptr;
        bool control = false;
        RaidSpellIdRef spellId;
    };

    RaidActionCache<Facts> _facts;
};

#endif
