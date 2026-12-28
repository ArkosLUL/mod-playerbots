/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMULTIPLIERS_LICHKING_H
#define PLAYERBOTS_ICCMULTIPLIERS_LICHKING_H

#include <unordered_map>
#include <vector>

#include "LichKingCooldowns.h"
#include "Multiplier.h"
#include "Position.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"

class CastSpellAction;
class Creature;

class IccLichKingFallMultiplier : public Multiplier
{
public:
    IccLichKingFallMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king fall") {}
    float GetValue(Action* action) override;

private:
    uint32 _checkedMs = 0;
    bool _falling = false;
};

class IccLichKingBrakeMultiplier : public Multiplier
{
public:
    IccLichKingBrakeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king brake") {}
    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
    uint32 _checkedMs = 0;
    Creature* _boss = nullptr;
    bool _adds = false;
};

class IccLichKingFloorGuardMultiplier : public Multiplier
{
public:
    IccLichKingFloorGuardMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king floor guard") {}
    float GetValue(Action* action) override;

private:
    uint32 _checkedMs = 0;
    bool _down = false;
};

class IccLichKingSplashMultiplier : public Multiplier
{
public:
    IccLichKingSplashMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king splash") {}
    float GetValue(Action* action) override;

private:
    bool Splashes(Action* action);

    std::unordered_map<Action*, bool> _splashes;
    uint32 _checkedMs = 0;
    std::vector<Position> _adds;
};

class IccLichKingCureHoldMultiplier : public Multiplier
{
public:
    IccLichKingCureHoldMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king cure hold") {}
    float GetValue(Action* action) override;

private:
    uint8 CureKind(Action* action);

    std::unordered_map<Action*, uint8> _kinds;
};

class IccLichKingRedirectMultiplier : public Multiplier
{
public:
    IccLichKingRedirectMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king redirect hold") {}
    float GetValue(Action* action) override;

private:
    bool Redirects(Action* action);

    std::unordered_map<Action*, bool> _redirects;
};

class IccLichKingWaveHoldMultiplier : public Multiplier
{
public:
    IccLichKingWaveHoldMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc lich king wave hold") {}
    float GetValue(Action* action) override;

private:
    struct Facts
    {
        bool trinket = false;
        CastSpellAction* cast = nullptr;
        RaidSpellIdRef spellId;
    };

    RaidActionCache<Facts> _facts;
    uint32 _checkedMs = 0;
    IccLichKing::LkCooldownWait _wait;
};

#endif
