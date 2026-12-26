/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKKITE_H
#define PLAYERBOTS_TOCANUBARAKKITE_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
struct PlanPath
{
    AnubarakPursuit::Point start;
    std::vector<AnubarakPursuit::Point> const* track = nullptr;
    int from = 0;

    AnubarakPursuit::Point At(float t) const
    {
        int const i = from + static_cast<int>(std::lround(t / AnubarakPursuit::TICK_S));
        return (*track)[static_cast<size_t>(std::clamp(i, 0, static_cast<int>(track->size()) - 1))];
    }
};

bool AnubarakPursuedBySpike(Player* bot);
bool KiteAnubarakSpike(RaidWalkAction& legs, Player* bot);
bool CastAnubarakKiterImmunity(Player* bot);
bool AnubarakKiteImmunitiesKept(Player* bot);
bool AnubarakKiteSprintKept(Player* bot);

bool AnubarakKiteCatHeld(Player* bot);
bool AnubarakKiteCatDropDue(Player* bot);
bool DropAnubarakKiteCat(Player* bot);
bool AnubarakMainTankKeepsBear(Player* bot);
bool AnubarakMainTankBearDue(Player* bot);
bool CastAnubarakBearForm(Player* bot);
bool AnubarakDemonicCircleDue(Player* bot);
bool PlaceAnubarakCircle(RaidWalkAction& legs, Player* bot);

float KiterRunSpeed(Player* kiter);
AnubarakPursuit::Spike PursuitSpike(Creature* spike);
bool SpeedBoostRunning(Player* kiter);
bool ReadySpeedBoost(Player* kiter, AnubarakKiteBoost& out);
bool UnderHandOfProtection(Unit* unit);
float HandLeftS(Unit* kiter);
bool HandReady(Player* paladin);
uint32 OwnImmunitySpell(Player* kiter);
bool HandKite(KitePlan const& plan);
float CatchLeftS(KitePlan const& plan);
PlanPath PathFrom(KitePlan const& plan, Player* kiter);
bool KitePatchAvailable(Player* kiter, AnubarakState const& state);
KitePlan& PlanKite(Player* kiter, Creature* spike, AnubarakState& state);
void RefreshKiteStage(Player* kiter, Creature* spike, AnubarakState& state);
}

#endif
