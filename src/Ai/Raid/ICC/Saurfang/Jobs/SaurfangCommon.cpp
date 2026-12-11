/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangCommon.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Saurfang.h"
#include "SaurfangState.h"

namespace IccSaurfang
{
namespace
{
constexpr float ROOM_RADIUS = 80.0f;
}

Player* LooseVictim(Unit* beast)
{
    Unit* victim = beast->GetVictim();
    Player* player = victim ? victim->ToPlayer() : nullptr;
    return player && !IsTankPlayer(player) ? player : nullptr;
}

bool HoldsDbsSlot(DbsState const& state, Player* member)
{
    auto const held = state.slot.find(member->GetGUID());
    return held != state.slot.end() && held->second >= 1 && held->second <= DBS_SLOT_COUNT;
}

uint32 ReadyDbsSpell(Player* member, char const* name)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    uint32 const spellId = memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get() : 0;
    return spellId && !member->GetSpellHistory()->HasCooldown(spellId) ? spellId : 0;
}

uint32 BloodPowerPeakFor(Player* tank)
{
    return tank->HasAura(SPELL_DBS_MARK) ? DBS_BLOOD_POWER_PEAK_MARKED : DBS_BLOOD_POWER_PEAK;
}

bool IsDbsLive(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != ICC_MAP_ID)
        return false;

    InstanceScript* instance = bot->GetInstanceScript();
    return instance && instance->GetBossState(ICC_BOSS_DEATHBRINGER_SAURFANG) == IN_PROGRESS;
}

Creature* GetDbsBoss(PlayerbotAI* botAI)
{
    if (!IsDbsLive(botAI))
        return nullptr;

    Player* bot = botAI->GetBot();
    InstanceScript* instance = bot->GetInstanceScript();
    Creature* boss = ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_DEATHBRINGER_SAURFANG));
    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}

bool InDbsRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(ICC_DBS_BOSS_SPOT) <= ROOM_RADIUS;
}

bool IsDbsArmyHeld(PlayerbotAI* botAI) { return IsDbsLive(botAI) || InDbsRoom(botAI); }

bool IsDbsBaitPaladin(Player* member)
{
    return IsDutyBot(member) && member->getClass() == CLASS_PALADIN && IcecrownHelpers::IsHealer(member);
}

RaidBurstWindow IccSaurfangBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* boss = GetDbsBoss(botAI);
    DbsState const* state = boss ? LiveState(botAI) : nullptr;
    window.allowLust = state && boss->HasAura(SPELL_DBS_FRENZY) && state->beasts.empty();
    return window;
}

std::vector<uint32> const& GetDbsOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_DBS_SAURFANG};
    return bosses;
}
}
