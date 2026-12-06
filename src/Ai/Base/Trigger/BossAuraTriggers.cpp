/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BossAuraTriggers.h"

#include <initializer_list>

#include "GenericBuffUtils.h"
#include "Group.h"
#include "ObjectGuid.h"
#include "PaladinBuffStrategies.h"
#include "Playerbots.h"
#include "Unit.h"

namespace
{
bool IsFirstAlivePaladinOfRaid(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group || !group->isRaidGroup())
        return false;

    for (GroupReference* gref = group->GetFirstMember(); gref; gref = gref->next())
    {
        Player* member = gref->GetSource();
        if (member && member->IsAlive() && member->getClass() == CLASS_PALADIN)
            return member == bot;
    }

    return false;
}

bool KnowsAnyRank(Player* bot, std::initializer_list<uint32> ranks)
{
    for (uint32 rank : ranks)
        if (bot->HasActiveSpell(rank))
            return true;

    return false;
}

bool BossUp(PlayerbotAI* botAI, Player* bot, std::string const& bossName)
{
    Unit* boss = ai::buff::FindBossByName(botAI, bossName);
    return boss && boss->IsAlive() && !boss->IsFriendlyTo(bot);
}
}  // namespace

bool BossFireResistanceTrigger::IsActive()
{
    if (bot->getClass() != CLASS_PALADIN || !IsFirstAlivePaladinOfRaid(bot))
        return false;

    if (!KnowsAnyRank(bot, {SPELL_FIRE_RESISTANCE_AURA_RANK_5, SPELL_FIRE_RESISTANCE_AURA_RANK_4,
                            SPELL_FIRE_RESISTANCE_AURA_RANK_3, SPELL_FIRE_RESISTANCE_AURA_RANK_2,
                            SPELL_FIRE_RESISTANCE_AURA_RANK_1}))
        return false;

    if (botAI->HasAura("fire resistance aura", bot))
        return false;

    PaladinFireResistanceStrategy paladinFireResistanceStrategy(botAI);
    if (botAI->HasStrategy(paladinFireResistanceStrategy.getName(), BotState::BOT_STATE_COMBAT))
        return false;

    return BossUp(botAI, bot, bossName);
}

bool BossFrostResistanceTrigger::IsActive()
{
    if (bot->getClass() != CLASS_PALADIN || !IsFirstAlivePaladinOfRaid(bot))
        return false;

    if (!KnowsAnyRank(bot, {SPELL_FROST_RESISTANCE_AURA_RANK_5, SPELL_FROST_RESISTANCE_AURA_RANK_4,
                            SPELL_FROST_RESISTANCE_AURA_RANK_3, SPELL_FROST_RESISTANCE_AURA_RANK_2,
                            SPELL_FROST_RESISTANCE_AURA_RANK_1}))
        return false;

    if (botAI->HasAura("frost resistance aura", bot))
        return false;

    PaladinFrostResistanceStrategy paladinFrostResistanceStrategy(botAI);
    if (botAI->HasStrategy(paladinFrostResistanceStrategy.getName(), BotState::BOT_STATE_COMBAT))
        return false;

    return BossUp(botAI, bot, bossName);
}

bool BossMarkSkullTrigger::IsActive()
{
    // Only a tank bot assigns the raid target marker
    if (!PlayerbotAI::IsTank(bot))
        return false;

    // Check boss and it is alive
    Unit* boss = ai::buff::FindBossByName(botAI, bossName);
    if (!boss || !boss->IsAlive())
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    int8 skullIndex = 7;  // Skull
    if (group->GetTargetIcon(skullIndex) == boss->GetGUID())
        return false;

    return true;
}

bool BossNatureResistanceTrigger::IsActive()
{
    if (bot->getClass() != CLASS_HUNTER || !bot->IsAlive() || botAI->HasAura("aspect of the wild", bot))
        return false;

    // The knows-the-spell and raid-group checks live in the helper. Its gate must stay identical to
    // BossNatureAspectHoldMultiplier's, or the holder would be told to cast Wild while its own
    // Dragonhawk node is no longer suppressed, and the two would thrash every tick.
    return ai::buff::GetNatureResistanceHunter(botAI, bot) == bot && BossUp(botAI, bot, bossName);
}

bool BossShadowResistanceTrigger::IsActive()
{
    if (bot->getClass() != CLASS_PALADIN || !IsFirstAlivePaladinOfRaid(bot))
        return false;

    if (!KnowsAnyRank(bot, {SPELL_SHADOW_RESISTANCE_AURA_RANK_5, SPELL_SHADOW_RESISTANCE_AURA_RANK_4,
                            SPELL_SHADOW_RESISTANCE_AURA_RANK_3, SPELL_SHADOW_RESISTANCE_AURA_RANK_2,
                            SPELL_SHADOW_RESISTANCE_AURA_RANK_1}))
        return false;

    if (botAI->HasAura("shadow resistance aura", bot))
        return false;

    PaladinShadowResistanceStrategy paladinShadowResistanceStrategy(botAI);
    if (botAI->HasStrategy(paladinShadowResistanceStrategy.getName(), BotState::BOT_STATE_COMBAT))
        return false;

    return BossUp(botAI, bot, bossName);
}
