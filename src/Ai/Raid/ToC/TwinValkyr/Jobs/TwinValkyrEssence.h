/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCTWINVALKYRESSENCE_H
#define PLAYERBOTS_TOCTWINVALKYRESSENCE_H

#include "TwinValkyrCommon.h"

namespace ToCTwinValkyr
{
TwinEssenceWant BaseWantOf(Player* bot);
TwinEssenceWant const& WantOf(Player* bot);
TwinEssenceWant const& NotedWant(Player* bot);
bool ClickDue(Player* bot, TwinEssenceWant const& want);
bool MustSwap(Player* bot, TwinEssenceWant const& want, bool urgentOnly);
Creature* EssencePortalOf(Player* bot, TwinColour colour, bool fastest);
NextPortal const& NextPortalOf(Player* bot);
bool NextPortalDue(Player* bot);
bool WalkToNextPortal(RaidWalkAction& walk, Player* bot);

inline TwinEssenceWant GetWantedEssence(PlayerbotAI* botAI) { return NotedWant(botAI->GetBot()); }
inline Creature* GetEssencePortal(Player* bot, TwinColour colour) { return EssencePortalOf(bot, colour, false); }
inline bool TwinValkyrArrived(PlayerbotAI* botAI) { return !FightOf(botAI->GetBot()).portals.empty(); }
inline bool TwinValkyrMustSwapEssence(PlayerbotAI* botAI, bool urgentOnly)
{
    return MustSwap(botAI->GetBot(), NotedWant(botAI->GetBot()), urgentOnly);
}

template <bool Vortex>
bool NeedsEssence(Player* bot)
{
    TwinEssenceWant const want = NotedWant(bot);
    return (want.reason == TwinEssenceReason::Vortex) == Vortex && ClickDue(bot, want);
}

bool TakeEssence(RaidWalkAction& walk, Player* bot, bool vortex);
}

#endif
