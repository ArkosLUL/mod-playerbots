/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DogsTanks.h"

#include <algorithm>

#include "Creature.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "Timer.h"

namespace IccDogs
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;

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
}

bool Yields(DogsState const* state, Player* bot, Creature* dog)
{
    return IsDutyBot(bot) && IsTankPlayer(bot) && dog->GetVictim() != bot &&
           (bot->HasAura(SPELL_DOGS_MORTAL_WOUND) || (state && state->brake.count(bot->GetGUID())));
}

void UpdateBrake(DogsState& state, Player* bot, Creature* dog)
{
    bool hold = false;
    Unit* holder = dog->GetVictim();
    if (bot->IsAlive() && IsDutyBot(bot) && IsTankPlayer(bot) && holder && holder != bot)
    {
        float const top = dog->GetThreatMgr().GetThreat(holder);
        float const own = dog->GetThreatMgr().GetThreat(bot);
        float const share = state.brake.count(bot->GetGUID()) ? DOGS_BRAKE_RELEASE : DOGS_BRAKE_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        state.brake.insert(bot->GetGUID());
    else
        state.brake.erase(bot->GetGUID());
}

Player* SwapTaunter(Player* bot, Creature* dog)
{
    Unit* victim = dog->GetVictim();
    if (!victim || dog->HasAuraType(SPELL_AURA_MOD_TAUNT))
        return nullptr;

    Player* holder = victim->ToPlayer();
    bool const tankHolds = holder && IsTankPlayer(holder);
    uint32 const held = tankHolds ? Wounds(holder) : 0;
    if (tankHolds && held < DOGS_SWAP_STACKS)
        return nullptr;

    Player* pick = nullptr;
    uint32 pickWounds = 0;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == victim || !IsDutyBot(member) || !IsTankPlayer(member) ||
            member->GetExactDist2d(dog) > TAUNT_RANGE || !TauntUsable(member))
            continue;

        uint32 const wounds = Wounds(member);
        if (tankHolds && wounds + DOGS_SWAP_LEAD > held)
            continue;

        if (!pick || wounds < pickWounds || (wounds == pickWounds && member->GetGUID() < pick->GetGUID()))
        {
            pick = member;
            pickWounds = wounds;
        }
    }

    return pick;
}

void CallHumanTank(DogsState& state, Player* sender, Creature* dog, uint32 now)
{
    if (state.humanCallRan && getMSTimeDiff(state.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    state.humanCallRan = true;
    state.humanCallMs = now;

    Unit* victim = dog->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !holder->IsAlive() || !IsTankPlayer(holder))
        return;

    if (IsDutyBot(holder))
    {
        uint32 const held = Wounds(holder);
        if (held < DOGS_SWAP_STACKS || dog->HasAuraType(SPELL_AURA_MOD_TAUNT) || SwapTaunter(sender, dog))
            return;

        for (Player* member : MembersOnMap(sender))
        {
            uint32 const taunt = IsDutyBot(member) ? 0 : TauntSpellId(member);
            if (taunt && member != holder && IsTankPlayer(member) && Wounds(member) + DOGS_SWAP_LEAD <= held &&
                member->HasSpell(taunt) && !member->HasSpellCooldown(taunt))
            {
                CallHumanTankDefensive(sender, member, taunt, 0, "Mortal Wound is stacking on your partner",
                                       "dogs.humancall");
                return;
            }
        }

        return;
    }

    bool const decimate = CastingDecimate(dog);
    bool const low = holder->GetHealthPct() < DOGS_TANK_DEFENSIVE_PCT;
    if (!decimate && !low)
        return;

    Spell* spell = dog->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    uint32 const hitIn = decimate && spell ? static_cast<uint32>(std::max(spell->GetCastTimeRemaining(), 0)) : 0;
    CallHumanTankDefensive(sender, holder, ReadyTankDefensiveSpell(holder, true, 0, 0), hitIn,
                           decimate ? "Decimate" : "you are low", "dogs.humancall");
}

bool IsDogsSwapTaunter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* dog = GetDogsBoss(botAI);
    if (!dog || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    bool const elected = SwapTaunter(bot, dog) == bot;
    Note(bot, "dogs.swap", elected ? "1" : "0");
    return elected;
}

bool IsDogsYielding(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* dog = GetDogsBoss(botAI);
    if (!dog || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    DogsState const* state = bot->GetInstanceId() ? dogsStates.Find(bot->GetInstanceId()) : nullptr;
    bool const yielding = Yields(state, bot, dog);
    Note(bot, "dogs.yield", yielding ? "1" : "0");
    return yielding;
}
}
