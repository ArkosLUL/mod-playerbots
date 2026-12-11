/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenFear.h"

#include <algorithm>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidAntiFear.h"
#include "ShamanTriggers.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "Totem.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 FEAR_LEAD_MS = 8000;
constexpr uint32 INCITE_TERROR_MS = 4000;
constexpr uint32 FEAR_HOLD_SLACK_MS = 500;
constexpr int32 CENTER_WALK_GUESS_MS = 2700;

constexpr int32 TREMOR_PULSE_MS = 3000;
constexpr int32 TREMOR_PULSE_LAG_MS = 500;
constexpr uint32 TREMOR_FRESH_MS = 10000;

constexpr size_t KEEPER_MIN_PRIESTS = 2;
constexpr int32 KEEPER_TRAIL_MIN_MS = 500;
constexpr int32 KEEPER_RUSH_SLACK_MS = 1000;

constexpr float MASS_DISPEL_RANGE = 30.0f;
constexpr float MASS_DISPEL_RADIUS = 15.0f;
constexpr uint32 MASS_DISPEL_MAX = 10;
constexpr uint32 MASS_DISPEL_MIN = 3;
constexpr int32 MASS_DISPEL_CAST_MS = 1500;

constexpr uint32 SPELL_BERSERKER_RAGE = 18499;
constexpr uint32 SPELL_ANTI_MAGIC_SHELL = 48707;
constexpr uint32 SPELL_LICHBORNE = 49039;
constexpr uint32 SPELL_CLOAK_OF_SHADOWS = 31224;
constexpr uint32 SPELL_DIVINE_SHIELD = 642;
constexpr uint32 CARRIER_FEAR_GUARDS[] = {SPELL_BERSERKER_RAGE,   SPELL_ANTI_MAGIC_SHELL, SPELL_LICHBORNE,
                                          SPELL_CLOAK_OF_SHADOWS, SPELL_FEAR_WARD,        SPELL_DIVINE_SHIELD};

bool IsFeared(Player* member) { return member->HasAuraType(SPELL_AURA_MOD_FEAR); }

int32 CarryLeftMs(Player* bot)
{
    if (Aura* trail = bot->GetAura(SPELL_BQL_SHADOWS_TRAIL))
        return trail->GetDuration();

    Aura* warning = bot->GetAura(SPELL_BQL_SHADOWS_WARNING);
    SpellInfo const* trail = sSpellMgr->GetSpellInfo(SPELL_BQL_SHADOWS_TRAIL);
    return warning && trail ? warning->GetDuration() + trail->GetMaxDuration() : 0;
}

int32 ArrivalLeftMs(Creature* queen)
{
    return queen->movespline->Finalized() ? 0 : queen->movespline->Duration() - queen->movespline->timePassed();
}

int32 FearLandsInMs(BqlState const& st, Creature* queen, uint32 now)
{
    switch (PhaseOf(queen))
    {
        case IccBqlPhase::Center:
            return ArrivalLeftMs(queen);
        case IccBqlPhase::Air:
            return 0;
        default:
            return std::max(0, static_cast<int32>(st.nextCenterMs - now)) + CENTER_WALK_GUESS_MS;
    }
}

bool FearGuardUp(Player* member)
{
    return std::any_of(std::begin(CARRIER_FEAR_GUARDS), std::end(CARRIER_FEAR_GUARDS),
                       [member](uint32 guard) { return member->HasAura(guard); });
}

uint32 OwnFearGuard(PlayerbotAI* ai, Player* member)
{
    for (uint32 guard : CARRIER_FEAR_GUARDS)
        if (ai->CanCastSpell(guard, member))
            return guard;

    return 0;
}

bool TremorAhead(BqlState const* st, Creature* queen, Player* bot)
{
    return st && st->tremor.count(bot->GetGUID()) && PhaseOf(queen) == IccBqlPhase::Center &&
           !queen->movespline->Finalized() && !HasFreshTremor(bot);
}
}

bool FearLeadOpen(BqlState const& st, uint32 now)
{
    return st.nextCenterMs && static_cast<int32>(st.nextCenterMs - now) <= static_cast<int32>(FEAR_LEAD_MS);
}

bool HasFreshTremor(Player* bot)
{
    Creature* totem = bot->GetMap()->GetCreature(bot->m_SummonSlot[SUMMON_SLOT_TOTEM_EARTH]);
    SpellInfo const* tremor = sSpellMgr->GetSpellInfo(SPELL_TREMOR_TOTEM_RANK_1);
    if (!totem || !totem->IsTotem() || !tremor || totem->GetUInt32Value(UNIT_CREATED_BY_SPELL) != SPELL_TREMOR_TOTEM_RANK_1)
        return false;

    return static_cast<Totem*>(totem)->GetTotemDuration() + TREMOR_FRESH_MS > static_cast<uint32>(tremor->GetMaxDuration());
}

void AssignWardKeeper(BqlState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> priests;
    for (Player* member : members)
        if (IsDutyBot(member) && member->getClass() == CLASS_PRIEST && member->HasSpell(SPELL_FEAR_WARD))
            priests.push_back(member);

    for (Player* priest : priests)
        if (st.wardKeeper.count(priest->GetGUID()))
            return;

    std::vector<ObjectGuid> const gone(st.wardKeeper.begin(), st.wardKeeper.end());
    for (ObjectGuid const& guid : gone)
        st.wardKeeper.erase(guid);

    if (priests.size() < KEEPER_MIN_PRIESTS)
        return;

    Player* pick = nullptr;
    for (Player* priest : priests)
    {
        if (priest->GetSpellHistory()->HasCooldown(SPELL_FEAR_WARD))
            continue;

        bool const healer = PlayerbotAI::IsHeal(priest);
        if (!pick || (healer != PlayerbotAI::IsHeal(pick) ? !healer : priest->GetGUID() < pick->GetGUID()))
            pick = priest;
    }

    if (pick)
        st.wardKeeper.insert(pick->GetGUID());
}

void UpdateMassDispel(BqlState& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    ObjectGuid const guid = bot->GetGUID();
    Player* pick = nullptr;
    if (st.phase != IccBqlPhase::Ground && bot->getClass() == CLASS_PRIEST && IsDutyBot(bot) && !IsFeared(bot) &&
        !OnSideDuty(bot) && botAI->GetAiObjectContext()->GetValue<uint32>("spell id", "mass dispel")->Get())
    {
        std::vector<Position> taken;
        for (auto const& [priest, centre] : st.massDispel)
        {
            Player* other = priest != guid ? ObjectAccessor::GetPlayer(*bot, priest) : nullptr;
            Player* held = other ? ObjectAccessor::GetPlayer(*bot, centre) : nullptr;
            if (held && other->IsAlive() && !IsFeared(other))
                taken.push_back(held->GetPosition());
        }

        std::vector<Player*> feared;
        for (Player* member : MembersOnMap(bot))
        {
            Aura* fear = member->GetAura(SPELL_BQL_INCITE_TERROR);
            if (fear && fear->GetDuration() > MASS_DISPEL_CAST_MS &&
                std::none_of(taken.begin(), taken.end(), [member](Position const& centre)
                             { return member->GetExactDist2d(centre) <= MASS_DISPEL_RADIUS; }))
                feared.push_back(member);
        }

        bool bestCarrier = false;
        uint32 bestCount = 0;
        float bestDistance = 0.0f;
        for (Player* centre : feared)
        {
            float const distance = bot->GetExactDist(centre);
            if (distance > MASS_DISPEL_RANGE || !bot->IsWithinLOSInMap(centre))
                continue;

            auto const inside = [centre](Player* other) { return other->GetExactDist2d(centre) <= MASS_DISPEL_RADIUS; };
            uint32 const count = std::min(
                MASS_DISPEL_MAX, static_cast<uint32>(std::count_if(feared.begin(), feared.end(), inside)));
            bool const carrier = IsCarrier(centre);
            bool const better = count > bestCount || (count == bestCount && distance < bestDistance);
            if (carrier != bestCarrier ? carrier : better)
            {
                pick = centre;
                bestCarrier = carrier;
                bestCount = count;
                bestDistance = distance;
            }
        }

        if (!bestCarrier && bestCount < MASS_DISPEL_MIN)
            pick = nullptr;
    }

    if (pick)
        st.massDispel[guid] = pick->GetGUID();
    else if (st.massDispel.count(guid))
        st.massDispel.erase(guid);
}

bool IsBqlFearWindow(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    if (!st)
        return false;

    switch (PhaseOf(queen))
    {
        case IccBqlPhase::Center:
            return true;
        case IccBqlPhase::Air:
            return false;
        default:
            return FearLeadOpen(*st, getMSTime());
    }
}

bool IsBqlWardKeeper(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && st->wardKeeper.count(botAI->GetBot()->GetGUID());
}

bool IsBqlSelfWardDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PRIEST || bot->HasAura(SPELL_FEAR_WARD) || !IsBqlFearWindow(botAI) ||
        IsBqlWardKeeper(botAI))
        return false;

    AiObjectContext* context = botAI->GetAiObjectContext();
    uint32 const ward = context->GetValue<uint32>("spell id", "fear ward")->Get();
    return ward && context->GetValue<uint32>("spell id", "mass dispel")->Get() && !bot->GetSpellHistory()->HasCooldown(ward) &&
           botAI->CanCastSpell(ward, bot);
}

uint32 GetBqlCarrierFearGuard(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || st->centerArrived || PhaseOf(queen) != IccBqlPhase::Center || !IsDutyBot(bot) || !IsCarrier(bot) ||
        IsFrenzied(bot) || CarryLeftMs(bot) <= ArrivalLeftMs(queen) || FearGuardUp(bot))
        return 0;

    return OwnFearGuard(botAI, bot);
}

Player* GetBqlKeeperWardTarget(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || !st->wardKeeper.count(bot->GetGUID()) || IsFeared(bot) || OnSideDuty(bot) || !IsBqlFearWindow(botAI) ||
        bot->GetSpellHistory()->HasCooldown(SPELL_FEAR_WARD))
        return nullptr;

    int32 const fearIn = FearLandsInMs(*st, queen, getMSTime());
    if (fearIn <= 0)
        return nullptr;

    Player* pick = nullptr;
    float pickDistance = 0.0f;
    for (Player* member : MembersOnMap(bot))
    {
        if (member == bot || !IsCarrier(member) || FearGuardUp(member) ||
            CarryLeftMs(member) <= fearIn + KEEPER_TRAIL_MIN_MS)
            continue;

        PlayerbotAI* ai = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (ai && OwnFearGuard(ai, member))
            continue;

        float const distance = bot->GetExactDist(member);
        if (!pick || distance < pickDistance)
        {
            pick = member;
            pickDistance = distance;
        }
    }

    return pick;
}

bool IsBqlKeeperRush(PlayerbotAI* botAI, float walkYards)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    float const speed = botAI->GetBot()->GetSpeed(MOVE_RUN);
    if (!st || speed <= 0.0f)
        return false;

    int32 const walkMs = static_cast<int32>(std::max(walkYards, 0.0f) / speed * IN_MILLISECONDS);
    return FearLandsInMs(*st, queen, getMSTime()) < walkMs + KEEPER_RUSH_SLACK_MS;
}

bool IsBqlTremorPending(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    return TremorAhead(st, queen, botAI->GetBot());
}

bool IsBqlTremorDue(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    return TremorAhead(st, queen, bot) && ArrivalLeftMs(queen) <= TREMOR_PULSE_MS - TREMOR_PULSE_LAG_MS &&
           botAI->CanCastSpell("tremor totem", bot);
}

bool IsBqlTremorHeld(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    if (!st || !st->tremor.count(botAI->GetBot()->GetGUID()))
        return false;

    switch (PhaseOf(queen))
    {
        case IccBqlPhase::Center:
            return true;
        case IccBqlPhase::Air:
            return st->centerArrivedMs &&
                   getMSTimeDiff(st->centerArrivedMs, getMSTime()) < INCITE_TERROR_MS + FEAR_HOLD_SLACK_MS;
        default:
            return false;
    }
}

Player* GetBqlMassDispelTarget(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || IsFeared(bot))
        return nullptr;

    auto const itr = st->massDispel.find(bot->GetGUID());
    Player* centre = itr != st->massDispel.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    return centre && centre->IsAlive() && IccSameInstance(bot, centre) && centre->HasAura(SPELL_BQL_INCITE_TERROR) &&
                   bot->GetExactDist(centre) <= MASS_DISPEL_RANGE
               ? centre
               : nullptr;
}
}
