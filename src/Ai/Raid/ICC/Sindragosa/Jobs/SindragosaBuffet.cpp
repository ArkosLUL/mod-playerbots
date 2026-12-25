/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaBuffet.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr int32 TICK_SAME_MS = BUFFET_TICK_MS / 2;
constexpr uint32 LATE_CUT_STACKS = 3;
constexpr int32 LATE_CUT_LEAST_MS = 300;

Aura const* BuffetOf(Player* member, Unit* boss)
{
    return member->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_MYSTIC_BUFFET, boss));
}

uint32 HitMs(Aura const* buffet, uint32 now)
{
    return now - static_cast<uint32>(std::max(buffet->GetMaxDuration() - buffet->GetDuration(), 0));
}

int32 CastMs(Player* bot, SpellInfo const* info)
{
    return info->IsChanneled()
               ? static_cast<int32>(static_cast<float>(info->GetDuration()) * bot->GetFloatValue(UNIT_MOD_CAST_SPEED))
               : static_cast<int32>(info->CalcCastTime(bot));
}

bool StepDue(SgBotState const& bs, uint32 now)
{
    return bs.buffetTomb ? bs.walk == WalkKind::BuffetHide && !bs.walkParked
                         : bs.stepMs && static_cast<int32>(now - bs.stepMs) >= 0;
}
}

void UpdateBuffetTick(SgState& st, Creature* boss, uint32 now)
{
    bool const last = st.phase == IccSindragosaPhaseId::Last && boss->IsInCombat();
    Aura const* buffet = last ? boss->GetAura(SPELL_SG_MYSTIC_BUFFET_PULSE) : nullptr;
    AuraEffect const* pulse = buffet ? buffet->GetEffect(EFFECT_0) : nullptr;
    if (!pulse)
    {
        st.tickMs = 0;
        return;
    }

    uint32 const tickMs = now + static_cast<uint32>(pulse->GetPeriodicTimer()) - BUFFET_TICK_MS;
    int32 const later = static_cast<int32>(tickMs - st.tickMs);
    if (st.tickMs && later >= 0 && later <= TICK_SAME_MS)
        return;

    if (st.tickMs && later > 0)
        st.tick = st.tick.Get() + 1;

    st.tickMs = tickMs;
}

int32 NextTickMs(SgState const& st, uint32 now) { return static_cast<int32>(st.tickMs - now) + BUFFET_TICK_MS; }

bool TickPassed(SgState const& st, uint32 tickMs) { return static_cast<int32>(st.tickMs - tickMs) > -TICK_SAME_MS; }

bool TickCovered(SgState const& st, int32 inMs, uint32 now)
{
    return FindTomb(st, st.newestTomb) && static_cast<int32>(st.tombUntilMs - now) >= inMs;
}

bool HitByTick(Player* member, Unit* boss, uint32 tickMs, uint32 now)
{
    Aura const* buffet = BuffetOf(member, boss);
    return buffet && static_cast<int32>(HitMs(buffet, now) - tickMs) > -TICK_SAME_MS;
}

uint32 StacksAtTick(Player* member, Unit* boss, int32 inMs)
{
    Aura const* buffet = BuffetOf(member, boss);
    return buffet && buffet->GetDuration() > inMs ? buffet->GetStackAmount() : 0;
}

void CutLateCasts(SgState const& st, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    if (!st.tickMs)
        return;

    for (Player* member : members)
    {
        SgBotState const* bs = BotOf(st, member);
        int32 const left = bs ? static_cast<int32>(bs->hideTickMs - now) : 0;
        if (!bs || !StepDue(*bs, now) || left < LATE_CUT_LEAST_MS || BuffetStacks(member, boss) < LATE_CUT_STACKS ||
            !TickCovered(st, left, now))
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        Spell* channel = member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
        bool const precast = spell && spell->getState() == SPELL_STATE_PREPARING;
        PlayerbotAI* ai = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (ai && ((precast && spell->GetCastTimeRemaining() > LATE_CUT_LEAST_MS) ||
                   (channel && !channel->GetSpellInfo()->IsPositive())))
            ai->RequestSpellInterrupt();
    }
}

bool IsSgCastLate(PlayerbotAI* botAI, SpellInfo const* info)
{
    SgState const* st = info && !info->IsAutoRepeatRangedSpell() ? LiveStateOf(botAI) : nullptr;
    Player* bot = botAI->GetBot();
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || !bs->stepMs || bs->buffetTomb)
        return false;

    int32 const castMs = CastMs(bot, info);
    return castMs > 0 && castMs > static_cast<int32>(bs->stepMs - getMSTime());
}
}
