/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionCurse.h"
#include "AiFactory.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include <algorithm>
#include <vector>

namespace RsHalion
{
namespace
{
constexpr float LAST_CURSE_PCT = 52.0f;
constexpr int32 LAST_CURSE_LEFT_MS = 100000;

bool CanCurse(Player* player)
{
    return IsDutyBot(player) && player->getClass() == CLASS_WARLOCK &&
           AiFactory::GetPlayerSpecTab(player) != WARLOCK_TAB_DESTRUCTION;
}

bool CursesBefore(Player* a, Player* b)
{
    bool const first = AiFactory::GetPlayerSpecTab(a) == WARLOCK_TAB_AFFLICTION;
    bool const second = AiFactory::GetPlayerSpecTab(b) == WARLOCK_TAB_AFFLICTION;
    return first != second ? first : a->GetGUID() < b->GetGUID();
}

bool WarriorHolds(HalionState const& state, Player* bot)
{
    HalionRealm const realm = RealmOf(bot);
    Player* tank = PlayerOf(bot, DragonIn(state, realm).victim);
    if (!IsTankPlayer(tank))
        tank = HolderOf(state, bot, realm == HalionRealm::Twilight ? Duty::TwilightTank : Duty::PhysicalTank);

    return tank && tank->getClass() == CLASS_WARRIOR && RealmOf(tank) == realm;
}

bool IsWeakened(Creature* dragon)
{
    Unit::AuraEffectList const& effects = dragon->GetAuraEffectsByType(SPELL_AURA_MOD_ATTACK_POWER);
    return std::any_of(effects.begin(), effects.end(), [](AuraEffect const* effect) { return effect->GetAmount() < 0; });
}
}

bool KeepsHalionWeak(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARLOCK)
        return false;

    HalionState const* state = LiveState(botAI);
    if (!state || !CanCurse(bot) || WarriorHolds(*state, bot))
        return false;

    std::vector<Player*> const mates = LivingIn(MembersOf(bot), RealmOf(bot));
    return std::none_of(mates.begin(), mates.end(),
                        [bot](Player* mate) { return mate != bot && CanCurse(mate) && CursesBefore(mate, bot); });
}

Creature* GetHalionCurseTarget(PlayerbotAI* botAI)
{
    if (!KeepsHalionWeak(botAI))
        return nullptr;

    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    HalionMine const* mine = MineOf(bot);
    Creature* dragon = DragonUnit(*state, bot);
    if (!dragon || !mine || mine->hold == HalionHold::Opener)
        return nullptr;

    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", "curse of weakness")->Get();
    if (!spellId || !EncounterHelpers::IsInSpellReach(bot, dragon, spellId))
        return nullptr;

    if (!IsWeakened(dragon))
        return dragon;

    Aura const* own = dragon->GetAura(spellId, bot->GetGUID());
    bool const last = state->stage == HalionStage::Twilight && state->twilight.healthPct <= LAST_CURSE_PCT;
    return last && own && own->GetDuration() < LAST_CURSE_LEFT_MS ? dragon : nullptr;
}
}
