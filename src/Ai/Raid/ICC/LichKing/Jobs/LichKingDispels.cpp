/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingDispels.h"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "LichKingPlague.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr int32 PLAGUE_TICK_MARGIN_MS = 1000;
constexpr float PLAGUE_LOW_PCT = 35.0f;
constexpr float CURE_RANGE = 30.0f;
constexpr float DISPEL_RANGE = 30.0f;
constexpr uint32 SPELL_CLEANSING_TOTEM = 8170;
constexpr char const* WATER_TOTEM_SWAPS[] = {"mana spring totem", "healing stream totem"};

bool HasSoulShriek(Unit* unit)
{
    return unit->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SOUL_SHRIEK, unit));
}

uint32 CureSpellFor(Player* curer, Player* carrier)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(curer);
    if (!ai)
        return 0;

    std::vector<char const*> names;
    switch (curer->getClass())
    {
        case CLASS_PRIEST:
            names = {"cure disease", "abolish disease"};
            break;
        case CLASS_PALADIN:
            names = {"cleanse"};
            break;
        case CLASS_SHAMAN:
            names = {"cleanse spirit", "cure toxins"};
            break;
        default:
            return 0;
    }

    if (carrier != curer && (curer->GetExactDist(carrier) > CURE_RANGE || !curer->IsWithinLOSInMap(carrier)))
        return 0;

    for (char const* name : names)
    {
        uint32 const spellId = SpellIdOf(ai, name);
        if (KnownReady(curer, spellId) && ai->CanCastSpell(spellId, carrier))
            return spellId;
    }

    return 0;
}

uint32 SilenceDispelFor(Player* dispeller, Player* member)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(dispeller);
    if (!ai)
        return 0;

    char const* name = dispeller->getClass() == CLASS_PRIEST    ? "dispel magic"
                       : dispeller->getClass() == CLASS_PALADIN ? "cleanse"
                                                                : nullptr;
    if (dispeller->getClass() == CLASS_PALADIN && HasPlague(member))
        return 0;

    if (!name || (member != dispeller &&
                  (dispeller->GetExactDist(member) > DISPEL_RANGE || !dispeller->IsWithinLOSInMap(member))))
        return 0;

    uint32 const spellId = SpellIdOf(ai, name);
    return KnownReady(dispeller, spellId) && ai->CanCastSpell(spellId, member) ? spellId : 0;
}

std::vector<Player*> CurerOrder(std::vector<Player*> const& members)
{
    std::vector<Player*> curers;
    for (Player* member : members)
    {
        uint8 const cls = member->getClass();
        if (IsLkDutyBot(member) && !UnableToAct(member) && !HasSoulShriek(member) &&
            (cls == CLASS_PRIEST || cls == CLASS_PALADIN || cls == CLASS_SHAMAN))
            curers.push_back(member);
    }

    std::sort(curers.begin(), curers.end(),
              [](Player* a, Player* b)
              {
                  bool const ha = IsLkHealer(a);
                  bool const hb = IsLkHealer(b);
                  return ha != hb ? ha : a->GetGUID() < b->GetGUID();
              });
    return curers;
}

CureRule DueRule(LkState const& st, Player* carrier, std::vector<Player*> const& members)
{
    JumpPick const jump = NearestJumpUnit(st, carrier, members);
    bool const pile = PileBound(st, carrier, jump);
    if (pile && jump.found && jump.add)
        return carrier->GetGUID() == st.freeTank || carrier->GetGUID() == st.standIn ? CureRule::AddTank
                                                                                      : CureRule::Delivered;

    if (!pile && !jump.found)
        return CureRule::Isolated;

    Aura* aura = PlagueAura(carrier);
    AuraEffect const* effect = aura ? aura->GetEffect(EFFECT_0) : nullptr;
    if ((effect && effect->GetPeriodicTimer() < PLAGUE_TICK_MARGIN_MS) || carrier->GetHealthPct() < PLAGUE_LOW_PCT)
        return CureRule::Emergency;

    return CureRule::None;
}
}

void AssignCures(LkState& st, std::vector<Player*> const& members)
{
    st.carriers.clear();
    std::vector<Player*> carriers;
    for (Player* member : members)
        if (HasPlague(member))
        {
            st.carriers.insert(member->GetGUID());
            carriers.push_back(member);
        }

    std::sort(carriers.begin(), carriers.end(), IccGuidLess());

    std::unordered_map<ObjectGuid, ObjectGuid> previous;
    for (auto const& entry : st.cures)
        previous[entry.second.carrier] = entry.first;

    st.cures.clear();
    if (carriers.empty())
        return;

    std::vector<Player*> const curers = CurerOrder(members);
    std::unordered_set<ObjectGuid> busy;
    for (Player* carrier : carriers)
    {
        Player* curer = nullptr;
        auto const kept = previous.find(carrier->GetGUID());
        if (kept != previous.end())
            for (Player* candidate : curers)
                if (candidate->GetGUID() == kept->second && CureSpellFor(candidate, carrier))
                    curer = candidate;

        for (auto itr = curers.begin(); !curer && itr != curers.end(); ++itr)
            if (!busy.count((*itr)->GetGUID()) && CureSpellFor(*itr, carrier))
                curer = *itr;

        if (!curer)
            continue;

        busy.insert(curer->GetGUID());
        st.cures[curer->GetGUID()] = {carrier->GetGUID(), DueRule(st, carrier, members)};
    }
}

void AssignSilence(LkState& st, std::vector<Player*> const& members)
{
    st.silence.clear();
    std::vector<Player*> silenced;
    for (Player* member : members)
        if (HasSoulShriek(member))
            silenced.push_back(member);

    if (silenced.empty())
        return;

    std::sort(silenced.begin(), silenced.end(),
              [](Player* a, Player* b)
              {
                  bool const ha = IsLkHealer(a);
                  bool const hb = IsLkHealer(b);
                  return ha != hb ? ha : a->GetGUID() < b->GetGUID();
              });

    std::vector<Player*> dispellers;
    for (Player* member : CurerOrder(members))
        if (member->getClass() != CLASS_SHAMAN)
            dispellers.push_back(member);

    std::unordered_set<ObjectGuid> busy;
    for (Player* member : silenced)
        for (Player* dispeller : dispellers)
            if (!busy.count(dispeller->GetGUID()) && SilenceDispelFor(dispeller, member))
            {
                busy.insert(dispeller->GetGUID());
                st.silence[dispeller->GetGUID()] = member->GetGUID();
                break;
            }
}

char const* TotemSwapFor(LkState const& st, Player* bot)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(bot);
    if (!ai || st.carriers.empty() || bot->getClass() != CLASS_SHAMAN || !IsLkDutyBot(bot))
        return nullptr;

    ObjectGuid const guid = bot->m_SummonSlot[SUMMON_SLOT_TOTEM_WATER];
    Creature* totem = guid.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(guid);
    if (!totem || totem->GetUInt32Value(UNIT_CREATED_BY_SPELL) != SPELL_CLEANSING_TOTEM)
        return nullptr;

    for (char const* name : WATER_TOTEM_SWAPS)
        if (ai->CanCastSpell(name, bot))
            return name;

    return nullptr;
}

Unit* GetLkCureTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot))
        return nullptr;

    auto const itr = st->cures.find(bot->GetGUID());
    if (itr == st->cures.end() || itr->second.rule == CureRule::None)
        return nullptr;

    Player* carrier = PlayerOf(bot, itr->second.carrier);
    if (!carrier || !HasPlague(carrier))
        return nullptr;

    spellId = CureSpellFor(bot, carrier);
    return spellId ? carrier : nullptr;
}

Unit* GetLkSilenceDispelTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot))
        return nullptr;

    auto const itr = st->silence.find(bot->GetGUID());
    Player* member = itr != st->silence.end() ? PlayerOf(bot, itr->second) : nullptr;
    if (!member || !HasSoulShriek(member))
        return nullptr;

    spellId = SilenceDispelFor(bot, member);
    return spellId ? member : nullptr;
}

bool IsLkCureHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && !st->carriers.empty();
}

char const* GetLkTotemSwap(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st ? TotemSwapFor(*st, botAI->GetBot()) : nullptr;
}

bool IsLkPlagueCarrier(Unit* unit) { return unit && HasPlague(unit); }
}
