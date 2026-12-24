/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashDefensives.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RSMinibossRows.h"
#include "RaidTankDefensive.h"
#include "TrashPack.h"

using namespace RsMiniboss;

namespace RsTrash
{
namespace
{
constexpr float ELITE_DEFENSIVE_PCT = 50.0f;
constexpr uint32 RALLIED_MOBS = 2;
constexpr uint32 ELITE_PAIR = 2;

char const* DefensiveNeed(TrashState const& state, Player* tank)
{
    uint32 elites = 0;
    uint32 rallied = 0;
    for (Creature* mob : TrashMobs(state, tank))
    {
        if (mob->GetVictim() != tank)
            continue;

        elites += IsElite(mob) ? 1 : 0;
        rallied += mob->HasAura(SPELL_TR_RALLYING_SHOUT) ? 1 : 0;
    }

    if (elites >= ELITE_PAIR)
        return "both Elites are on you";

    if (rallied >= RALLIED_MOBS)
        return "the pack is rallied";

    if (elites && tank->GetHealthPct() < ELITE_DEFENSIVE_PCT)
        return "the Elite hits hard";

    return tank->GetHealthPct() < RS_TANK_DEFENSIVE_PCT ? "you are low" : nullptr;
}
}

void CallTrashHumanTanks(TrashState const& state, Player* sender)
{
    for (auto const& [guid, duty] : state.duty)
    {
        Player* tank = PlayerOf(sender, guid);
        char const* why = tank && !IsDutyBot(tank) ? DefensiveNeed(state, tank) : nullptr;
        if (why && CallHumanTank(sender, tank, ReadyTankDefensiveSpell(tank, false, 0, 0), why, "rs.humancall"))
            return;
    }
}

bool GetTrashDefensive(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = bot->IsAlive() && IsDutyTank(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    if (!DefensiveNeed(*state, bot))
    {
        NoteDerived(bot, "rs.defensive", "idle");
        return false;
    }

    cast.spellId = NextTankDefensive(botAI, bot, "rs.defensive");
    cast.target = bot;
    return cast.spellId != 0;
}

bool IsTrashDefensiveHeld(PlayerbotAI* botAI)
{
    return IsTrashLive(botAI) && botAI->GetBot()->GetHealthPct() >= RS_TANK_LAST_RESORT_PCT;
}

RaidBurstWindow TrashBurst(PlayerbotAI* /*botAI*/)
{
    RaidBurstWindow window;
    window.allowLust = false;
    return window;
}
}
