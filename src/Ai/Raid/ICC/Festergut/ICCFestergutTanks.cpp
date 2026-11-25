/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCFestergutTanks.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr uint32 SPELL_AVENGING_WRATH_MARKER = 61987;

char const* TauntName(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_PALADIN:
            return "hand of reckoning";
        case CLASS_DEATH_KNIGHT:
            return "dark command";
        case CLASS_DRUID:
            return "growl";
        case CLASS_WARRIOR:
            return "taunt";
        default:
            return nullptr;
    }
}

uint32 TauntSpellId(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PALADIN:
            return SPELL_TAUNT_PALADIN;
        case CLASS_DEATH_KNIGHT:
            return SPELL_TAUNT_DK;
        case CLASS_DRUID:
            return SPELL_TAUNT_DRUID;
        case CLASS_WARRIOR:
            return SPELL_TAUNT_WARRIOR;
        default:
            return 0;
    }
}

bool TauntUsable(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    char const* taunt = memberAI ? TauntName(member) : nullptr;
    uint32 const spellId = taunt ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", taunt)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !member->HasSpellCooldown(spellId) &&
           info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

bool OnTankSpot(FgState const* state, Player* member)
{
    if (!state)
        return true;

    auto const held = state->slot.find(member->GetGUID());
    return held != state->slot.end() && held->second >= FG_STAND_TANK;
}

Player* SwapTaunter(FgState const* state, Player* bot, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    if (!victim || boss->HasAuraType(SPELL_AURA_MOD_TAUNT))
        return nullptr;

    uint32 const bloat = BloatId(boss);
    Player* holder = victim->ToPlayer();
    if (holder && IsTankPlayer(holder) && Stacks(holder, bloat) < FG_SWAP_STACKS)
        return nullptr;

    Player* pick = nullptr;
    std::tuple<bool, uint32, ObjectGuid> pickRank;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == victim || !IsDutyBot(member) || !IsTankPlayer(member) ||
            member->GetExactDist2d(boss) > TAUNT_RANGE || !TauntUsable(member))
            continue;

        uint32 const stacks = Stacks(member, bloat);
        if (stacks > FG_TAUNTER_MAX_STACKS)
            continue;

        auto const rank = std::make_tuple(!OnTankSpot(state, member), stacks, member->GetGUID());
        if (!pick || rank < pickRank)
        {
            pick = member;
            pickRank = rank;
        }
    }

    return pick;
}

Player* HumanTaunter(Player* sender, Unit* holder, Creature* boss)
{
    uint32 const bloat = BloatId(boss);
    for (Player* member : MembersOnMap(sender))
    {
        uint32 const taunt = IsDutyBot(member) ? 0 : TauntSpellId(member);
        if (taunt && member != holder && IsTankPlayer(member) && Stacks(member, bloat) <= FG_TAUNTER_MAX_STACKS &&
            member->HasSpell(taunt) && !member->HasSpellCooldown(taunt))
            return member;
    }

    return nullptr;
}

bool NobodyTakesHim(FgState const* state, Player* bot, Creature* boss)
{
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    return holder && IsTankPlayer(holder) && Stacks(holder, BloatId(boss)) >= FG_SWAP_STACKS &&
           !boss->HasAuraType(SPELL_AURA_MOD_TAUNT) && !SwapTaunter(state, bot, boss);
}
}

void UpdateBrake(Player* bot, Creature* boss, FgState& state)
{
    bool hold = false;
    Unit* holder = boss->GetVictim();
    if (IsDutyBot(bot) && IsTankPlayer(bot) && holder && holder != bot)
    {
        float const top = boss->GetThreatMgr().GetThreat(holder);
        float const own = boss->GetThreatMgr().GetThreat(bot);
        float const share = state.brake.count(bot->GetGUID()) ? FG_BRAKE_RELEASE : FG_BRAKE_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        state.brake.insert(bot->GetGUID());
    else
        state.brake.erase(bot->GetGUID());
}

void CallHumanTank(FgState& state, Player* sender, Creature* boss, uint32 now)
{
    if (state.humanCallRan && getMSTimeDiff(state.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    state.humanCallRan = true;
    state.humanCallMs = now;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !holder->IsAlive() || !IsTankPlayer(holder))
        return;

    if (IsDutyBot(holder))
    {
        Player* human = NobodyTakesHim(&state, sender, boss) ? HumanTaunter(sender, holder, boss) : nullptr;
        if (human)
            CallHumanTankDefensive(sender, human, TauntSpellId(human), 0, "Gastric Bloat is at 9 on your partner",
                                   "fg.humancall");

        return;
    }

    if (holder->getClass() == CLASS_PALADIN && holder->HasSpell(SPELL_FG_DIVINE_SHIELD) &&
        !holder->HasSpellCooldown(SPELL_FG_DIVINE_SHIELD) && !holder->HasAura(SPELL_FORBEARANCE) &&
        !holder->HasAura(SPELL_AVENGING_WRATH_MARKER) && NobodyTakesHim(&state, sender, boss) &&
        CallHumanTankDefensive(sender, holder, SPELL_FG_DIVINE_SHIELD, 0,
                               "Gastric Bloat is at 9 and nobody can take him: bubble, then cancel it", "fg.humancall"))
        return;

    uint32 const stacks = BlightStacks(boss);
    bool const minor = stacks >= FG_BLIGHT_MINOR && stacks < FG_BLIGHT_MAJOR &&
                       state.humanMinorCall != state.blightCycle + 1;
    bool const major = stacks >= FG_BLIGHT_MAJOR;
    bool const low = holder->GetHealthPct() < FG_TANK_DEFENSIVE_PCT;
    if (!minor && !major && !low)
        return;

    uint32 const spellId = ReadyTankDefensiveSpell(holder, true, 0, 0);
    char const* why = low ? "you are low" : "Inhaled Blight is stacking";
    if (CallHumanTankDefensive(sender, holder, spellId, 0, why, "fg.humancall") && minor)
        state.humanMinorCall = state.blightCycle + 1;
}

bool IsFgSwapTaunter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    bool const elected = SwapTaunter(LiveState(botAI), bot, boss) == bot;
    Note(bot, "fg.swap", elected ? "1" : "0");
    return elected;
}

bool IsFgBraked(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    return state && state->brake.count(botAI->GetBot()->GetGUID());
}

bool IsFgBloatClear(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot) || bot->getClass() != CLASS_PALADIN)
        return false;

    bool clear = false;
    Aura const* bloat = boss->GetVictim() == bot ? bot->GetAura(BloatId(boss)) : nullptr;
    if (bloat && NobodyTakesHim(LiveState(botAI), bot, boss))
    {
        std::vector<Player*> const members = MembersOnMap(bot);
        bool const partner = std::any_of(members.begin(), members.end(), [bot](Player* member)
                                         { return member != bot && IsTankPlayer(member); });
        int32 const since = std::max(bloat->GetMaxDuration() - bloat->GetDuration(), 0);
        clear = (!partner || static_cast<uint32>(since) >= FG_BLOAT_CLEAR_GRACE_MS) &&
                botAI->CanCastSpell(SPELL_FG_DIVINE_SHIELD, bot);
    }

    Note(bot, "fg.bloatclear", clear ? "1" : "0");
    return clear;
}
}
