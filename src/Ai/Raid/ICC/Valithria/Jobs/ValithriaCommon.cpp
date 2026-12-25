/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaCommon.h"

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "HunterTriggers.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidResistAura.h"
#include "SpellAuras.h"
#include "Valithria.h"

namespace IccValithria
{
namespace
{
constexpr float LIVE_RANGE = 100.0f;
}

bool InProgress(Player* bot)
{
    InstanceScript* instance = IccInstance(bot);
    return instance && instance->GetBossState(ICC_BOSS_VALITHRIA_DREAMWALKER) == IN_PROGRESS;
}

bool Dreaming(Player* player) { return player->HasAura(SPELL_DREAM_STATE); }

uint32 VigorId(Player* bot) { return sSpellMgr->GetSpellIdForDifficulty(SPELL_EMERALD_VIGOR, bot); }

bool StacksCapped(Player* player)
{
    Aura const* vigor = IcecrownHelpers::IsHeroic(player) ? player->GetAura(VigorId(player)) : nullptr;
    return vigor && vigor->GetStackAmount() >= VD_STACK_CAP;
}

bool VigorCarries(Player* bot, Aura const* dream)
{
    Aura const* vigor = bot->GetAura(VigorId(bot));
    return vigor && vigor->GetDuration() >= dream->GetDuration() + VD_VIGOR_CARRY_MS;
}

int8 SideOfY(Creature* valithria, float y) { return y >= valithria->GetPositionY() ? VD_WEST : VD_EAST; }

Position SideStand(Creature* valithria, int8 side)
{
    return Position(valithria->GetPositionX(), valithria->GetPositionY() + side * VD_SIDE_STAND,
                    valithria->GetPositionZ());
}

Position PillarStand(Creature* valithria, int8 side)
{
    return Position(valithria->GetPositionX(),
                    valithria->GetPositionY() + (side == VD_WEST ? VD_PILLAR_WEST : -VD_PILLAR_EAST),
                    valithria->GetPositionZ());
}

Position RaidStand(Creature* valithria)
{
    return Position(valithria->GetPositionX() + VD_RAID_STAND, valithria->GetPositionY(), valithria->GetPositionZ());
}

bool LandingPending(Player* bot)
{
    if (!bot->HasUnitMovementFlag(MOVEMENTFLAG_FLYING | MOVEMENTFLAG_DISABLE_GRAVITY) || bot->HasFlyAura() ||
        bot->HasAura(SPELL_DREAM_STATE))
        return false;

    return bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(VD_HOME_X, VD_HOME_Y) <= LIVE_RANGE;
}

Creature* GetVdValithria(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    Creature* valithria = SlotCreature(bot, VD_DATA_VALITHRIA_GUID);
    return valithria && valithria->IsAlive() && bot->GetExactDist2d(valithria) <= LIVE_RANGE ? valithria : nullptr;
}

bool IsVdLive(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && InProgress(bot) && GetVdValithria(botAI);
}

bool IsVdDreaming(PlayerbotAI* botAI) { return IsVdLive(botAI) && Dreaming(botAI->GetBot()); }

bool VdGateOpen(PlayerbotAI* botAI, uint32 encounterId)
{
    if (BossStateGateOpen(botAI, encounterId))
        return true;

    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !LandingPending(bot))
        return false;

    InstanceScript* instance = IccInstance(bot);
    return instance && instance->GetBossState(ICC_BOSS_VALITHRIA_DREAMWALKER) == DONE;
}

namespace
{
bool NatureHunterFree(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && member->getClass() == CLASS_HUNTER &&
            member->GetMapId() == bot->GetMapId() && !botAI->HasAura("aspect of the viper", member) &&
            member->GetPowerPct(POWER_MANA) >= HUNTER_VIPER_ENTER_MANA_PCT)
            return true;
    }

    return false;
}
}

uint8 IccValithriaResistSchools(PlayerbotAI* botAI, uint8 /*previous*/)
{
    uint8 const schools = RAID_RESIST_FIRE | RAID_RESIST_FROST;
    return NatureHunterFree(botAI) ? schools | RAID_RESIST_NATURE : schools;
}
}
