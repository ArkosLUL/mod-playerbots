/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCMULTIPLIERS_SINDRAGOSA_H
#define PLAYERBOTS_ICCMULTIPLIERS_SINDRAGOSA_H

#include <unordered_map>
#include <vector>

#include "SindragosaTargets.h"
#include "SindragosaTombModel.h"
#include "Multiplier.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"

class SpellInfo;

class IccSindragosaBrakeMultiplier : public Multiplier
{
public:
    IccSindragosaBrakeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc sindragosa brake") {}
    float GetValue(Action* action) override;

private:
    RaidSplashCache _splash;
};

class IccSindragosaHolderHealMultiplier : public Multiplier
{
public:
    IccSindragosaHolderHealMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc sindragosa holder heal") {}
    float GetValue(Action* action) override;

private:
    uint32 _checkedMs = 0;
    Unit* _first = nullptr;
    Unit* _covered = nullptr;
};

class IccSindragosaCarrierCastMultiplier : public Multiplier
{
public:
    IccSindragosaCarrierCastMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc sindragosa carrier cast") {}
    float GetValue(Action* action) override;
};

class IccSindragosaTickMultiplier : public Multiplier
{
public:
    IccSindragosaTickMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc sindragosa tick") {}
    float GetValue(Action* action) override;

private:
    struct Cast
    {
        CastSpellAction* cast = nullptr;
        RaidSpellIdRef id;
    };

    RaidActionCache<Cast> _casts;
};

class IccSindragosaTombMultiplier : public Multiplier
{
public:
    IccSindragosaTombMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "icc sindragosa tomb") {}
    float GetValue(Action* action) override;

private:
    struct Kind
    {
        uint8 flags = 0;
        IccSindragosa::SgActionShape shape;
    };

    Kind const& KindOf(Action* action);

    std::unordered_map<Action*, Kind> _kinds;
    uint32 _checkedMs = 0;
    std::vector<IccSindragosa::SgHeldTomb> _held;
};

#endif
