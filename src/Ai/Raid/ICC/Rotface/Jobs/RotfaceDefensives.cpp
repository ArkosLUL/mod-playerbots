/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceDefensives.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float OOZE_REACH = 6.0f;
constexpr float GAS_OOZE_NEAR = 20.0f;
constexpr int32 INFECTED_COVER_MS = 5000;
constexpr uint32 SPELL_RF_DIVINE_PROTECTION = 498;
constexpr uint32 SPELL_RF_CLOAK_OF_SHADOWS = 31224;

bool GassedWithOozeNear(RfState const& st, Player* member, std::vector<Creature*> const& oozes)
{
    if (std::find(st.gasCarriers.begin(), st.gasCarriers.end(), member->GetGUID()) == st.gasCarriers.end())
        return false;

    return std::any_of(oozes.begin(), oozes.end(), [member](Creature* ooze)
                       { return ooze->GetVictim() == member && ooze->GetExactDist2d(member) <= GAS_OOZE_NEAR; });
}
}

uint32 GetRfTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot))
        return 0;

    bool const tank = IsTankPlayer(bot);
    bool const kiter = IsKiterBot(bot, *st);
    if (!tank && !kiter)
        return 0;

    std::vector<Creature*> const oozes = Resolve(bot, st->bigOozes);
    bool window = bot->GetHealthPct() < RF_TANK_DEFENSIVE_PCT || (kiter && GassedWithOozeNear(*st, bot, oozes));
    for (Creature* ooze : oozes)
        window = window || (ooze->GetVictim() == bot && (!tank || Stacks(ooze) >= RF_OOZE_DEFENSIVE_STACKS) &&
                            ooze->GetExactDist2d(bot) <= OOZE_REACH);

    if (!window)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return tank ? NextTankDefensive(botAI, bot, noteKind, false) : NextPhysicalDefensive(botAI, bot, noteKind, 0);
}

uint32 GetRfInfectedDefensive(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || IsTankPlayer(bot) || IsKiterBot(bot, *st))
        return 0;

    Aura const* infection = bot->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_RF_MUTATED_INFECTION, boss));
    if (!infection)
        return 0;

    uint32 const needMs = static_cast<uint32>(std::clamp(infection->GetDuration(), 0, INFECTED_COVER_MS));
    uint32 const spellId = NextMagicDefensive(botAI, bot, nullptr, needMs);
    return spellId == SPELL_RF_DIVINE_PROTECTION || spellId == SPELL_RF_CLOAK_OF_SHADOWS ? 0 : spellId;
}

bool IsRfTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsRfLive(botAI) && botAI->GetBot()->GetHealthPct() >= RF_TANK_LAST_RESORT_PCT;
}

void CallHumanTank(RfState& st, Player* sender, Creature* boss, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;

    std::vector<Creature*> const oozes = Resolve(sender, st.bigOozes);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        bool oozeHit = false;
        bool hit = boss->GetVictim() == member;
        for (Creature* ooze : oozes)
            if (ooze->GetVictim() == member)
            {
                hit = true;
                oozeHit = oozeHit ||
                          (Stacks(ooze) >= RF_OOZE_DEFENSIVE_STACKS && ooze->GetExactDist2d(member) <= OOZE_REACH);
            }

        bool const low = hit && member->GetHealthPct() < RF_TANK_DEFENSIVE_PCT;
        bool const gassed = GassedWithOozeNear(st, member, oozes);
        if (!oozeHit && !low && !gassed)
            continue;

        char const* why = low ? "you are low" : oozeHit ? "the Big Ooze is at full strength"
                                                        : "Vile Gas has you and the Big Ooze is closing";
        uint32 const spellId = ReadyTankDefensiveSpell(member, false, 0, 0);
        if (spellId)
            CallHumanTankDefensive(sender, member, spellId, 0, why, "rf.humancall");
    }
}
}
