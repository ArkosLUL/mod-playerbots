/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RAID_TOCMULTIPLIERS_FACTIONCHAMPIONS_H
#define PLAYERBOTS_RAID_TOCMULTIPLIERS_FACTIONCHAMPIONS_H

#include "Multiplier.h"
#include "RaidBurstWindow.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"

class SpellInfo;

class FactionChampionsVeto : public Multiplier
{
public:
    using Kind = uint8 (*)(Action*);
    using Vetoes = bool (*)(Player*, Action*, uint8, RaidSplashCache&);

    FactionChampionsVeto(PlayerbotAI* botAI, char const* name, Kind kind, Vetoes vetoes)
        : Multiplier(botAI, name), _kind(kind), _vetoes(vetoes) {}
    float GetValue(Action* action) override
    {
        uint8 const kind = _kinds.Get(action, [this, action] { return _kind(action); });
        return kind && _vetoes(bot, action, kind, _splash) ? 0.0f : 1.0f;
    }

private:
    Kind _kind;
    Vetoes _vetoes;
    RaidActionCache<uint8> _kinds;
    RaidSplashCache _splash;
};

namespace ToCFactionChampionsFight
{
SpellInfo const* SpellOf(Player* bot, Action* action, RaidSplashCache& splash);

uint8 InterruptKind(Action* action);
bool KicksEarly(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 AreaKind(Action* action);
bool HitsAnArea(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 RedirectKind(Action* action);
bool RedirectsToMainTank(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 ClassCcKind(Action* action);
bool CrossesCcPlan(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
}

RaidBurstWindow ToCFactionChampionsBurstWindow(PlayerbotAI* botAI);

#endif
