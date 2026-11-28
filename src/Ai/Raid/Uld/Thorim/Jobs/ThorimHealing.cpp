/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimHealing.h"

#include <algorithm>
#include <limits>
#include <string>

#include "AiObjectContext.h"
#include "Group.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThorimCamp.h"
#include "ThorimOpening.h"
#include "ThorimRing.h"
#include "ThorimState.h"
#include "Timer.h"

namespace UldThorim
{
namespace
{
bool ThorimStrikeDueWithin(ThorimEncounterState const& state, uint32& untilMs)
{
    if (!state.unbalancingStrikeMs)
        return false;

    uint32 const now = getMSTime();
    uint32 const since = getMSTimeDiff(state.unbalancingStrikeMs, now);
    uint32 const late = since > ULDUAR_THORIM_STRIKE_HEAL_SLACK_MS ? since - ULDUAR_THORIM_STRIKE_HEAL_SLACK_MS : 0;
    uint32 const period = ULDUAR_THORIM_UNBALANCING_STRIKE_PERIOD_MS;
    uint32 const periods = std::max<uint32>(1, (late + period - 1) / period);
    int32 const ahead = static_cast<int32>(state.unbalancingStrikeMs + periods * period - now);
    if (ahead > static_cast<int32>(ULDUAR_THORIM_STRIKE_HEAL_LEAD_MS))
        return false;

    untilMs = ahead > 0 ? static_cast<uint32>(ahead) : 0;
    return true;
}

bool ThorimHealHeldForChain(PlayerbotAI* botAI, Player* bot)
{
    return ThorimCampWaitingOnChain(botAI, bot) || ThorimRingWaitingOnChain(botAI, bot);
}
}

void ThorimTickUnbalancingStrike(ThorimEncounterState& state, PlayerbotAI* botAI)
{
    if (!ThorimPhase2Active(botAI))
    {
        state.unbalancingStrikeMs = 0;
        state.strikeScanMs = 0;
        return;
    }

    uint32 const now = getMSTime();
    if (state.strikeScanMs && getMSTimeDiff(state.strikeScanMs, now) < ULDUAR_THORIM_STRIKE_SCAN_INTERVAL_MS)
        return;

    state.strikeScanMs = now;

    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group)
        return;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!MemberCounts(member, bot->GetInstanceId()))
            continue;

        Aura const* strike = member->GetAura(SPELL_UNBALANCING_STRIKE);
        if (!strike || strike->GetMaxDuration() <= 0)
            continue;

        int32 const sinceMs = std::max(0, strike->GetMaxDuration() - strike->GetDuration());
        uint32 const struckMs = now - static_cast<uint32>(sinceMs);
        if (!state.unbalancingStrikeMs ||
            static_cast<int32>(struckMs - state.unbalancingStrikeMs) > static_cast<int32>(ULDUAR_THORIM_STRIKE_NEW_MS))
            state.unbalancingStrikeMs = struckMs;
    }
}

Player* ThorimStrikeHealTarget(PlayerbotAI* botAI, Player* bot, uint32& untilMs)
{
    if (!bot || !PlayerbotAI::IsHeal(bot))
        return nullptr;

    Player* holder = nullptr;
    ThorimEncounterState const* state = ThorimStateOf(bot);
    Unit* boss = GetThorim(botAI);
    uint32 elapsedMs = 0;
    if (state && boss && bot->IsAlive() && ThorimPhase2ElapsedMs(botAI, elapsedMs) &&
        ThorimStrikeDueWithin(*state, untilMs) && elapsedMs + untilMs >= ULDUAR_THORIM_STRIKE_HEAL_FROM_MS &&
        bot->GetHealthPct() > static_cast<float>(sPlayerbotAIConfig.CriticalHealth))
    {
        Unit* victim = boss->GetVictim();
        Player* tank = victim ? victim->ToPlayer() : nullptr;
        if (tank && tank != bot && tank->IsAlive() && PlayerbotAI::IsTank(tank) &&
            tank->GetHealthPct() < ULDUAR_THORIM_STRIKE_HEAL_TOP_PCT &&
            bot->GetExactDist(tank) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(tank))
            holder = tank;
    }

    RaidObs::NoteDerived(bot, "thorim.strikeheal", holder ? "holder" : "free");
    return holder;
}

bool CastThorimStrikeHeal(PlayerbotAI* botAI, Player* holder, uint32 untilMs)
{
    Player* bot = botAI->GetBot();
    if (!botAI->HasAura("power word: shield", holder) && !botAI->HasAura("weakened soul", holder) &&
        botAI->CanCastSpell("power word: shield", holder))
        return botAI->CastSpell("power word: shield", holder);

    bool const held = ThorimHealHeldForChain(botAI, bot);
    auto const skipped = [botAI, bot, held](std::string const& heal, uint32 lateMs)
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", heal)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info)
            return false;

        uint32 const castMs = info->IsChanneled() ? 0 : info->CalcCastTime(bot);
        return (held && (castMs > 0 || info->IsChanneled())) || castMs > lateMs;
    };

    if (CastRaidThroughputHeal(botAI, holder,
                               [&skipped, untilMs](std::string const& heal) { return skipped(heal, untilMs); }))
        return true;

    return CastRaidThroughputHeal(botAI, holder, [&skipped](std::string const& heal)
                                  { return skipped(heal, std::numeric_limits<uint32>::max()); });
}
}
