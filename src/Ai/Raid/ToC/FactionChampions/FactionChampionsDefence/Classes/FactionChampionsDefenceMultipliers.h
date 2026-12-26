#ifndef PLAYERBOTS_RAID_TOCMULTIPLIERS_FACTIONCHAMPIONSDEFENCE_H
#define PLAYERBOTS_RAID_TOCMULTIPLIERS_FACTIONCHAMPIONSDEFENCE_H

#include "FactionChampionsMultipliers.h"

namespace ToCFactionChampionsFight
{
uint8 HoldingSpellKind(Action* action);
bool BreaksTheGrip(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 MeleeStepKind(Action* action);
bool StepsIntoAoe(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 FocusSwitchKind(Action* action);
bool LeavesPhysicalPick(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 MagicDispelKind(Action* action);
bool DispelBackfires(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 ClassPurgeKind(Action* action);
bool PurgesChampion(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
uint8 ClassHammerKind(Action* action);
bool HammersIced(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash);
}

#endif
