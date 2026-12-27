/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionAuras.h"
#include "Creature.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidResistAura.h"
#include <algorithm>
#include <vector>

namespace RsHalion
{
namespace
{
constexpr uint32 SPELL_FIRE_RESISTANCE_AURA_RANK_1 = 19891;
constexpr uint32 SPELL_SHADOW_RESISTANCE_AURA_RANK_1 = 19876;
constexpr uint32 SPELL_JUDGEMENT_OF_LIGHT_DEBUFF = 20185;
constexpr float AURA_BEFORE_WAKE_PCT = 53.0f;

RaidResistSchool SchoolOf(HalionRealm realm)
{
    return realm == HalionRealm::Twilight ? RaidResistSchool::Shadow : RaidResistSchool::Fire;
}

uint32 RankOne(RaidResistSchool school)
{
    return school == RaidResistSchool::Shadow ? SPELL_SHADOW_RESISTANCE_AURA_RANK_1 : SPELL_FIRE_RESISTANCE_AURA_RANK_1;
}

bool Wanted(HalionState const& state, HalionRealm realm)
{
    if (realm == HalionRealm::Twilight)
        return state.twilight.active;

    return state.physical.active || (state.twilight.active && state.twilight.healthPct <= AURA_BEFORE_WAKE_PCT);
}

bool RunsAura(Player* paladin, RaidResistSchool school)
{
    return paladin->GetAuraOfRankedSpell(RankOne(school), paladin->GetGUID()) != nullptr;
}

bool CanHold(Player* player, HalionRealm realm)
{
    if (!player || !IsDutyBot(player) || player->getClass() != CLASS_PALADIN || RealmOf(player) != realm)
        return false;

    PlayerbotAI* ai = GET_PLAYERBOT_AI(player);
    return ai->GetAiObjectContext()->GetValue<uint32>("spell id", RaidResistAuraName(SchoolOf(realm)))->Get() != 0;
}

bool CanJudgeLight(Player* player)
{
    if (!IsDutyBot(player) || player->getClass() != CLASS_PALADIN || IsTankPlayer(player) || IsHealer(player))
        return false;

    PlayerbotAI* ai = GET_PLAYERBOT_AI(player);
    return ai->GetAiObjectContext()->GetValue<uint32>("spell id", "judgement of light")->Get() != 0;
}

bool JudgedByAnother(Creature* dragon, Player* bot)
{
    Unit::AuraApplicationMapBounds const range = dragon->GetAppliedAuras().equal_range(SPELL_JUDGEMENT_OF_LIGHT_DEBUFF);
    return std::any_of(range.first, range.second,
                       [bot](auto const& applied)
                       { return applied.second->GetBase()->GetCasterGUID() != bot->GetGUID(); });
}

void DealAura(HalionState& state, Player* bot, std::vector<Player*> const& members, HalionRealm realm)
{
    uint32 const mark = static_cast<uint32>(SchoolOf(realm));
    ObjectGuid holder;
    for (auto const& [guid, school] : state.aura)
        if (school == mark)
            holder = guid;

    bool const wanted = Wanted(state, realm);
    if (holder && (!wanted || !CanHold(PlayerOf(bot, holder), realm)))
    {
        state.aura.erase(holder);
        holder.Clear();
    }

    if (holder || !wanted)
        return;

    Player* best = nullptr;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) && RealmOf(member) == realm && RunsAura(member, SchoolOf(realm)))
            return;

        if (CanHold(member, realm) && !state.aura.count(member->GetGUID()) &&
            (!best || member->GetGUID() < best->GetGUID()))
            best = member;
    }

    if (best)
        state.aura.Set(best->GetGUID(), mark);
}
}

void UpdateAuras(HalionState& state, Player* bot, std::vector<Player*> const& members)
{
    DealAura(state, bot, members, HalionRealm::Physical);
    DealAura(state, bot, members, HalionRealm::Twilight);
}

bool RunsHalionAura(Player* paladin, HalionRealm realm) { return RunsAura(paladin, SchoolOf(realm)); }

char const* GetHalionAura(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || (state->stage == HalionStage::Physical && !state->physical.released))
        return nullptr;

    auto const itr = state->aura.find(bot->GetGUID());
    if (itr == state->aura.end())
        return nullptr;

    RaidResistSchool const school = static_cast<RaidResistSchool>(itr->second);
    return RunsAura(bot, school) ? nullptr : RaidResistAuraName(school);
}

bool JudgesHalionLight(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || state->stage != HalionStage::Both || RealmOf(bot) != HalionRealm::Twilight || !CanJudgeLight(bot))
        return false;

    std::vector<Player*> const inside = LivingIn(MembersOf(bot), HalionRealm::Twilight);
    bool const first = std::none_of(inside.begin(), inside.end(), [bot](Player* mate)
                                    { return mate->GetGUID() < bot->GetGUID() && CanJudgeLight(mate); });
    Creature* dragon = first ? DragonUnit(*state, bot) : nullptr;
    return dragon && !JudgedByAnother(dragon, bot);
}

bool IsHalionAuraHolder(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    return state && state->aura.count(botAI->GetBot()->GetGUID());
}
}
