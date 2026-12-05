/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangProtect.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SaurfangState.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace IccSaurfang
{
namespace
{
bool CanBeProtected(Player* member)
{
    return IsDutyBot(member) && !IsTankPlayer(member) && !PlayerbotAI::IsMelee(member) &&
           member->getClass() != CLASS_HUNTER;
}

bool CanCastProtection(Player* paladin, Player* target)
{
    PlayerbotAI* paladinAI = GET_PLAYERBOT_AI(paladin);
    uint32 const spellId =
        paladinAI ? paladinAI->GetAiObjectContext()->GetValue<uint32>("spell id", "hand of protection")->Get() : 0;
    return spellId && !paladin->GetSpellHistory()->HasCooldown(spellId) && !target->HasAura(SPELL_DBS_FORBEARANCE) &&
           paladin->GetExactDist2d(target) <= DBS_PROTECT_RANGE && paladin->IsWithinLOSInMap(target) &&
           paladinAI->CanCastSpell(spellId, target);
}
}

void UpdateProtect(DbsState& state, Creature* boss, std::vector<Player*> const& members)
{
    uint32 const boiling = sSpellMgr->GetSpellIdForDifficulty(SPELL_DBS_BOILING_BLOOD, boss);
    std::vector<Player*> targets;
    std::vector<Player*> paladins;
    for (Player* member : members)
    {
        if (member->getClass() == CLASS_PALADIN && IsDutyBot(member) && !IsTankPlayer(member))
            paladins.push_back(member);

        Aura const* aura = member->HasAura(SPELL_DBS_MARK) ? member->GetAura(boiling) : nullptr;
        if (aura && aura->GetDuration() >= DBS_PROTECT_MIN_LEFT_MS && CanBeProtected(member) &&
            !member->HasAura(SPELL_DBS_FORBEARANCE))
            targets.push_back(member);
    }

    auto const find = [](std::vector<Player*> const& list, ObjectGuid guid) -> Player*
    {
        auto const found = std::find_if(list.begin(), list.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == list.end() ? nullptr : *found;
    };

    std::vector<ObjectGuid> released;
    for (auto const& [paladinGuid, targetGuid] : state.protect.Raw())
    {
        Player* paladin = find(paladins, paladinGuid);
        Player* member = find(targets, targetGuid);
        if (!paladin || !member || !CanCastProtection(paladin, member))
            released.push_back(paladinGuid);
    }
    for (ObjectGuid const& paladin : released)
        state.protect.erase(paladin);

    std::sort(targets.begin(), targets.end(), IccGuidLess());
    for (Player* target : targets)
    {
        bool covered = false;
        for (auto const& [paladin, held] : state.protect.Raw())
            covered = covered || held == target->GetGUID();
        if (covered)
            continue;

        Player* best = nullptr;
        float bestDistance = 0.0f;
        for (Player* paladin : paladins)
        {
            if (state.protect.count(paladin->GetGUID()) || !CanCastProtection(paladin, target))
                continue;

            float const distance = paladin->GetExactDist2d(target);
            if (!best || distance < bestDistance)
            {
                best = paladin;
                bestDistance = distance;
            }
        }

        if (best)
            state.protect.Set(best->GetGUID(), target->GetGUID());
    }
}

Player* GetDbsProtectTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    if (!state || !bot->IsAlive() || bot->getClass() != CLASS_PALADIN)
        return nullptr;

    auto const duty = state->protect.find(bot->GetGUID());
    Player* target = duty == state->protect.end() ? nullptr : ObjectAccessor::GetPlayer(*bot, duty->second);
    return target && target->IsAlive() && CanCastProtection(bot, target) ? target : nullptr;
}
}
