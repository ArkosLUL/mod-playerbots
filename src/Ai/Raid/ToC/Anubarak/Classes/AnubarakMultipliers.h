#ifndef PLAYERBOTS_TOCANUBARAKMULTIPLIERS_H
#define PLAYERBOTS_TOCANUBARAKMULTIPLIERS_H

#include "RaidBurstWindow.h"

class Action;
class Player;
class PlayerbotAI;
class RaidSplashCache;

namespace ToCAnubarak
{
bool VetoTankMovement(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoMarkedWalk(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoThreatOnAnubarak(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoThreatOnBurrowers(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoOnSpheres(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoOnBurrowers(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoSideTankArea(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoSwarmHeal(Player* bot, Action* action, RaidSplashCache& splash);
bool VetoHeldMana(Player* bot, Action* action, RaidSplashCache& splash);
}

RaidBurstWindow ToCAnubarakBurstWindow(PlayerbotAI* botAI);

#endif
