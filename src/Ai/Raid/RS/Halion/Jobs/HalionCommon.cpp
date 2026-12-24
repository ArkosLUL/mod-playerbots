/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionCommon.h"

#include "Group.h"
#include "HalionState.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RSShared.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
Unit* RsHalionFindBoss(PlayerbotAI* botAI, std::string const& name, uint32 entry)
{
    Unit* boss = botAI->GetAiObjectContext()->GetValue<Unit*>("find target", name)->Get();
    if (boss && boss->IsAlive() && boss->GetEntry() == entry)
        return boss;

    return RsFindTarget(botAI, [entry](Unit* unit) { return unit->GetEntry() == entry; });
}

struct TankMemo
{
    uint32 instanceId = 0;
    ObjectGuid group;
    uint32 ms = 0;
    ObjectGuid tank;
};

Player* MemoTank(PlayerbotAI* botAI, TankMemo& memo, Player* (*find)(PlayerbotAI* botAI))
{
    Player* self = botAI->GetBot();
    Group* group = self->GetGroup();
    if (!group)
        return find(botAI);

    uint32 const now = getMSTime();
    if (memo.ms == now && memo.instanceId == self->GetInstanceId() && memo.group == group->GetGUID())
    {
        if (memo.tank.IsEmpty())
            return nullptr;
        if (Player* cached = botAI->GetPlayer(memo.tank); cached && cached->IsAlive())
            return cached;
    }

    Player* result = find(botAI);
    memo = {self->GetInstanceId(), group->GetGUID(), now, result ? result->GetGUID() : ObjectGuid::Empty};
    return result;
}

Player* RsHalionTwilightTankUncached(PlayerbotAI* botAI)
{
    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
    {
        Player* bot = botAI->GetBot();
        return (PlayerbotAI::IsTank(bot) && bot->IsAlive() && RsHalionInTwilight(bot)) ? bot : nullptr;
    }

    return RsHalionPickTank(group, [](Player* member) { return RsHalionInTwilight(member); });
}

Player* RsHalionLiveMainTank(PlayerbotAI* botAI)
{
    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
    {
        Player* bot = botAI->GetBot();
        return (PlayerbotAI::IsMainTank(bot) && bot->IsAlive()) ? bot : nullptr;
    }

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (member && member->IsAlive() && PlayerbotAI::IsMainTank(member))
            return member;
    }

    return nullptr;
}

Player* RsHalionBossTankUncached(PlayerbotAI* botAI)
{
    if (Player* mt = RsHalionLiveMainTank(botAI))
        return mt;

    Group* group = botAI->GetBot()->GetGroup();
    if (!group)
        return nullptr;

    Player* anyTank = nullptr;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || !PlayerbotAI::IsTank(member))
            continue;

        if (!anyTank || member->GetGUID() < anyTank->GetGUID())
            anyTank = member;
    }

    return anyTank;
}
}

bool RsHalionEngaged(PlayerbotAI* botAI)
{
    Unit* boss = botAI->GetAiObjectContext()->GetValue<Unit*>("find target", "halion")->Get();
    return boss && boss->IsAlive() && boss->IsInCombat() &&
           (boss->GetEntry() == NPC_HALION || boss->GetEntry() == NPC_TWILIGHT_HALION);
}

bool RsHalionInTwilight(Player* bot)
{
    return bot && bot->HasAura(SPELL_TWILIGHT_REALM);
}

Unit* RsHalionTwilightBoss(PlayerbotAI* botAI)
{
    HalionState const* state = StateOf(botAI->GetBot());
    ObjectGuid const guid = state ? state->cutterTiming.bossGuid : ObjectGuid::Empty;

    if (!guid.IsEmpty())
        if (Unit* boss = botAI->GetUnit(guid); boss && boss->IsAlive() && boss->GetEntry() == NPC_TWILIGHT_HALION)
            return boss;

    return RsHalionFindBoss(botAI, "twilight halion", NPC_TWILIGHT_HALION);
}

Unit* RsHalionAnyPhysicalBoss(PlayerbotAI* botAI)
{
    HalionState const* state = StateOf(botAI->GetBot());
    ObjectGuid const guid = state ? state->corporeality.physicalGuid : ObjectGuid::Empty;

    if (!guid.IsEmpty())
        if (Unit* boss = botAI->GetUnit(guid); boss && boss->IsAlive() && boss->GetEntry() == NPC_HALION)
            return boss;

    return RsHalionFindBoss(botAI, "halion", NPC_HALION);
}

bool RsHalionIsPhase3(PlayerbotAI* botAI)
{
    Unit* physical = RsHalionAnyPhysicalBoss(botAI);
    if (!physical || physical->HealthAbovePct(50))
        return false;
    return RsHalionTwilightBoss(botAI) != nullptr;
}

Player* RsHalionPickTank(Group* group, bool (*filter)(Player* member))
{
    Player* assist = nullptr;
    Player* anyTank = nullptr;
    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || !PlayerbotAI::IsTank(member) || !filter(member))
            continue;

        if (!anyTank || member->GetGUID() < anyTank->GetGUID())
            anyTank = member;

        if (PlayerbotAI::IsAssistTank(member) && (!assist || member->GetGUID() < assist->GetGUID()))
            assist = member;
    }

    return assist ? assist : anyTank;
}

Player* RsHalionTwilightTank(PlayerbotAI* botAI)
{
    thread_local TankMemo memo;
    return MemoTank(botAI, memo, &RsHalionTwilightTankUncached);
}

Player* RsHalionBossTank(PlayerbotAI* botAI)
{
    thread_local TankMemo memo;
    return MemoTank(botAI, memo, &RsHalionBossTankUncached);
}
}
