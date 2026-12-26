/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AlgalonBuffs.h"

#include <algorithm>
#include <cstring>
#include <iterator>
#include <tuple>
#include <utility>
#include <vector>

#include "AiObjectContext.h"
#include "AlgalonHealing.h"
#include "AlgalonState.h"
#include "Creature.h"
#include "Group.h"
#include "PaladinBlessingHelper.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SharedDefines.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace UldAlgalon
{
namespace
{
bool JudgedByOther(Creature* boss, uint32 judgement, ObjectGuid const& judge)
{
    auto const range = boss->GetAppliedAuras().equal_range(judgement);
    return std::any_of(range.first, range.second,
                       [&](auto const& applied) { return applied.second->GetBase()->GetCasterGUID() != judge; });
}
}

namespace
{
struct RaidBuff
{
    uint8 playerClass;
    char const* spell;
    uint32 single;
    uint32 group;
};

constexpr RaidBuff RAID_BUFFS[] = {
    {CLASS_PALADIN, "blessing of kings", SPELL_ALGALON_BLESSING_OF_KINGS, SPELL_ALGALON_GREATER_BLESSING_OF_KINGS},
    {CLASS_PRIEST, "power word: fortitude", SPELL_ALGALON_POWER_WORD_FORTITUDE, SPELL_ALGALON_PRAYER_OF_FORTITUDE},
    {CLASS_DRUID, "mark of the wild", SPELL_ALGALON_MARK_OF_THE_WILD, SPELL_ALGALON_GIFT_OF_THE_WILD},
};

bool Wears(Player* member, RaidBuff const& buff)
{
    for (auto const& applied : member->GetAppliedAuras())
    {
        uint32 const first = sSpellMgr->GetFirstSpellInChain(applied.first);
        if (first == buff.single || first == buff.group)
            return true;
    }

    return false;
}

bool BlessedBy(Player* member, Player* paladin)
{
    auto const& auras = member->GetAppliedAuras();
    return std::any_of(auras.begin(), auras.end(),
                       [paladin](auto const& applied)
                       {
                           return ai::blessing::CategoryOfSpell(applied.first) != ai::blessing::BASE_NONE &&
                                  applied.second->GetBase()->GetCasterGUID() == paladin->GetGUID();
                       });
}

uint32 RebuffSpell(AlgalonEncounterState const& state, Player* caster, Player* target, RaidBuff const& buff)
{
    PlayerbotAI* casterAI = GET_PLAYERBOT_AI(caster);
    if (!casterAI || caster->getClass() != buff.playerClass || !CanStayOut(caster) || PlayerbotAI::IsTank(caster) ||
        state.finisher.Get() == caster->GetGUID() || state.finishHelp.count(caster->GetGUID()))
        return 0;

    uint32 const spellId = casterAI->GetAiObjectContext()->GetValue<uint32>("spell id", buff.spell)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !CanPay(caster, info) || info->CheckShapeshift(caster->GetShapeshiftForm()) != SPELL_CAST_OK ||
        !caster->IsWithinDistInMap(target, info->GetMaxRange(true, caster)) || !caster->IsWithinLOSInMap(target))
        return 0;

    return buff.playerClass == CLASS_PALADIN && BlessedBy(target, caster) ? 0 : spellId;
}
}

void TrackRevived(Group* group, AlgalonEncounterState& state)
{
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsInWorld() || member->GetMapId() != ULDUAR_MAP_ID)
            continue;

        ObjectGuid const guid = member->GetGUID();
        if (!member->IsAlive())
        {
            state.fallen.insert(guid);
            state.revived.erase(guid);
        }
        else if (state.fallen.erase(guid))
            state.revived.insert(guid);
    }
}

AlgalonRebuff GetAlgalonRebuff(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    AlgalonEncounterState const* state = FindState(bot);
    Group* group = bot ? bot->GetGroup() : nullptr;
    if (!state || !group || !state->engaged || state->revived.empty() || state->bigBangCasting)
        return {};

    RaidBuff const* buff = std::find_if(std::begin(RAID_BUFFS), std::end(RAID_BUFFS),
                                        [bot](RaidBuff const& entry) { return entry.playerClass == bot->getClass(); });
    if (buff == std::end(RAID_BUFFS))
        return {};

    for (ObjectGuid const& guid : state->revived)
    {
        Player* target = FindGroupMember(group, guid);
        if (!CanStayOut(target) || Wears(target, *buff) || !RebuffSpell(*state, bot, target, *buff))
            continue;

        auto const rank = [](Player* caster)
        { return std::make_tuple(IsAlgalonTankHealer(caster), PlayerbotAI::IsHeal(caster), caster->GetGUID()); };
        bool first = true;
        for (GroupReference* ref = group->GetFirstMember(); ref && first; ref = ref->next())
        {
            Player* other = ref->GetSource();
            first = !other || other == bot || rank(bot) < rank(other) || !RebuffSpell(*state, other, target, *buff);
        }

        uint32 const spellId = first ? RebuffSpell(*state, bot, target, *buff) : 0;
        if (spellId && botAI->CanCastSpell(spellId, target))
            return {target, spellId};
    }

    return {};
}

Player* ElectShadowAuraPaladin(Group* group, ObjectGuid const& current)
{
    Player* kept = nullptr;
    Player* ready = nullptr;
    Player* lowest = nullptr;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        if (!memberAI || !InFight(member) || member->getClass() != CLASS_PALADIN ||
            !member->HasActiveSpell(SPELL_ALGALON_AURA_MASTERY) ||
            !memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "shadow resistance aura")->Get())
            continue;

        if (member->GetGUID() == current)
            kept = member;

        if (!lowest || member->GetGUID() < lowest->GetGUID())
            lowest = member;

        if (!member->GetSpellHistory()->HasCooldown(SPELL_ALGALON_AURA_MASTERY) &&
            (!ready || member->GetGUID() < ready->GetGUID()))
            ready = member;
    }

    if (kept && (kept->HasAura(SPELL_ALGALON_AURA_MASTERY) ||
                 !kept->GetSpellHistory()->HasCooldown(SPELL_ALGALON_AURA_MASTERY)))
        return kept;

    if (ready)
        return ready;

    return kept ? kept : lowest;
}

Player* ElectFireTotemShaman(Group* group, ObjectGuid const& current)
{
    static char const* const waters[] = {"mana spring", "healing stream", "cleansing"};
    std::vector<std::pair<Player*, char const*>> shamans;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        if (!memberAI || !InFight(member) || member->getClass() != CLASS_SHAMAN ||
            !memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "fire resistance totem")->Get())
            continue;

        for (char const* water : waters)
        {
            if (memberAI->HasStrategy(water, BOT_STATE_COMBAT))
            {
                shamans.emplace_back(member, water);
                break;
            }
        }
    }

    Player* best = nullptr;
    for (auto const& [shaman, water] : shamans)
    {
        bool const duplicate = std::any_of(shamans.begin(), shamans.end(), [&](auto const& other)
                                           { return other.first != shaman && std::strcmp(other.second, water) == 0; });
        if (!duplicate)
            continue;

        if (shaman->GetGUID() == current)
            return shaman;

        auto const rank = [](Player* candidate)
        { return std::make_pair(PlayerbotAI::IsHeal(candidate), candidate->GetGUID()); };
        if (!best || rank(shaman) < rank(best))
            best = shaman;
    }

    return best;
}

Player* ElectLightJudge(Group* group, Creature* boss, ObjectGuid const& current)
{
    Player* best = nullptr;
    uint32 judges = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        if (!memberAI || !InFight(member) || member->getClass() != CLASS_PALADIN)
            continue;

        if (PlayerbotAI::IsHeal(member))
            return nullptr;

        if (!memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "judgement of light")->Get())
            continue;

        ++judges;
        auto const rank = [&current](Player* candidate)
        {
            ObjectGuid const guid = candidate->GetGUID();
            return std::make_tuple(guid != current, PlayerbotAI::IsTank(candidate), guid);
        };
        if (!best || rank(member) < rank(best))
            best = member;
    }

    if (!best || JudgedByOther(boss, SPELL_ALGALON_JUDGEMENT_OF_LIGHT, best->GetGUID()))
        return nullptr;

    return judges > 1 || JudgedByOther(boss, SPELL_ALGALON_JUDGEMENT_OF_WISDOM, best->GetGUID()) ? best : nullptr;
}

bool IsAlgalonShadowAuraPaladin(Player* bot)
{
    AlgalonEncounterState const* state = FindState(bot);
    return state && state->engaged && state->shadowAuraPaladin.Get() == bot->GetGUID();
}

bool IsAlgalonFireTotemShaman(Player* bot)
{
    AlgalonEncounterState const* state = FindState(bot);
    return state && state->engaged && state->fireTotemShaman.Get() == bot->GetGUID();
}

bool IsAlgalonLightJudge(Player* bot)
{
    AlgalonEncounterState const* state = FindState(bot);
    return state && state->engaged && state->lightJudge.Get() == bot->GetGUID();
}

bool IsAlgalonShadowAuraDue(PlayerbotAI* botAI, Player* bot)
{
    return IsAlgalonShadowAuraPaladin(bot) && AlgalonInPhaseOne(botAI) &&
           !botAI->HasAura("shadow resistance aura", bot, false, true) &&
           botAI->CanCastSpell("shadow resistance aura", bot);
}

bool IsAlgalonFireTotemDue(PlayerbotAI* botAI, Player* bot)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    return IsAlgalonFireTotemShaman(bot) && !IsAlgalonPhased(bot) && !AlgalonBigBangCasting(botAI) &&
           !AI_VALUE2(bool, "has totem", "fire resistance totem") && botAI->CanCastSpell("fire resistance totem", bot);
}

bool IsAlgalonLightJudgeDue(PlayerbotAI* botAI, Player* bot)
{
    if (!IsAlgalonLightJudge(bot) || IsAlgalonPhased(bot))
        return false;

    Unit* boss = GetAlgalon(botAI);
    return boss && botAI->CanCastSpell("judgement of light", boss);
}
}
