/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenFear.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidAntiFear.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 FEAR_LEAD_MS = 8000;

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
            return st->nextCenterMs &&
                   static_cast<int32>(st->nextCenterMs - getMSTime()) <= static_cast<int32>(FEAR_LEAD_MS);
    }
}

bool IsBqlSelfWardDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PRIEST || bot->HasAura(SPELL_FEAR_WARD) || !IsBqlFearWindow(botAI))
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
        IsFrenzied(bot) || CarryLeftMs(bot) <= ArrivalLeftMs(queen))
        return 0;

    for (uint32 guard : CARRIER_FEAR_GUARDS)
        if (bot->HasAura(guard))
            return 0;

    for (uint32 guard : CARRIER_FEAR_GUARDS)
        if (botAI->CanCastSpell(guard, bot))
            return guard;

    return 0;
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
