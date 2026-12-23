/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironRaidCover.h"

#include <utility>

#include "Group.h"
#include "MimironCommon.h"
#include "MimironState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "UldTargets.h"

namespace UldMimiron
{
namespace
{
constexpr uint32 SPELL_DIVINE_GUARDIAN = 70940;

MimironSacrificeSlots const* GetSacrificeSlots(PlayerbotAI* botAI)
{
    if (IsMimironPhase2(botAI))
        return &ULDUAR_MIMIRON_PHASE2_SACRIFICES;

    return IsMimironPhase4(botAI->GetBot()) ? &ULDUAR_MIMIRON_PHASE4_SACRIFICES : nullptr;
}

int32 GetMsSinceBarrage(MimironState const& state)
{
    return static_cast<int32>(getMSTime() - state.fight.barrageEndsMs);
}

uint32 GetReadySacrifice(Player* member)
{
    PlayerbotAI* memberAI = member->getClass() == CLASS_PALADIN ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!memberAI || !member->IsAlive() || !RaidHasDivineGuardian(member))
        return 0;

    uint32 const spellId = RaidCoverSpellId(memberAI, RaidCover::DivineSacrifice);
    return spellId && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) ? spellId : 0;
}

bool IsDivineGuardianUp(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return bot->HasAura(SPELL_DIVINE_GUARDIAN);

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsInMap(bot) && member->HasAura(SPELL_DIVINE_GUARDIAN))
            return true;
    }

    return false;
}

Player* PickSacrificeCaster(Player* bot, bool phase4)
{
    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    auto const rank = [](Player* player) { return std::make_pair(PlayerbotAI::IsTank(player), player->GetGUID()); };

    Player* pick = nullptr;
    Player* holder = nullptr;
    bool otherHasIt = false;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsInMap(bot) || !GetReadySacrifice(member))
            continue;

        bool const holds =
            phase4 && (PlayerbotAI::IsMainTank(member) || PlayerbotAI::IsAssistTankOfIndex(member, 0, true));
        otherHasIt = otherHasIt || !holds;

        Player*& best = holds ? holder : pick;
        if (member->GetHealthPct() >= ULDUAR_MIMIRON_SACRIFICE_MIN_PCT && (!best || rank(member) < rank(best)))
            best = member;
    }

    return otherHasIt ? pick : holder;
}
}

uint8 GetMimironSacrificeDue(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->getClass() != CLASS_PALADIN)
        return 0;

    MimironState const* state = MimironStateOf(bot);
    if (!state || !state->fight.barrageEndsMs)
        return 0;

    UldTargetReadScope const share(botAI);
    MimironSacrificeSlots const* slots = GetSacrificeSlots(botAI);
    if (!slots)
        return 0;

    int32 const since = GetMsSinceBarrage(*state);
    uint8 due = 0;
    for (uint8 slot = 1; slot <= slots->size() && !due; ++slot)
    {
        MimironSacrificeSlot const& window = (*slots)[slot - 1];
        if (!(state->fight.sacrificesSpent & (1 << slot)) && since >= window.opensMs && since < window.closesMs)
            due = slot;
    }

    if (!due || IsDivineGuardianUp(bot) ||
        PickSacrificeCaster(bot, slots == &ULDUAR_MIMIRON_PHASE4_SACRIFICES) != bot)
        return 0;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(GetReadySacrifice(bot));
    return info && !bot->GetSpellHistory()->HasGlobalCooldown(info) ? due : 0;
}

bool IsMimironSacrificeKept(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->getClass() != CLASS_PALADIN || !RaidHasDivineGuardian(bot))
        return false;

    UldTargetReadScope const share(botAI);
    MimironSacrificeSlots const* slots = GetSacrificeSlots(botAI);
    if (!slots)
        return false;

    MimironState const* state = MimironStateOf(bot);
    return !state || !state->fight.barrageEndsMs || GetMsSinceBarrage(*state) < slots->back().closesMs ||
           IsDivineGuardianUp(bot);
}
}
