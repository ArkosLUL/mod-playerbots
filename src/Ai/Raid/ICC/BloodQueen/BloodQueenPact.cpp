/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenPact.h"

#include <algorithm>
#include <string>
#include <vector>

#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float PACT_PARK = 1.0f;
constexpr float PACT_SPOT_CLEAR = SHADOW_RADIUS + 2.0f;
constexpr uint32 PACT_HUMAN_WAIT_MS = 3000;
constexpr float PACT_HUMAN_AWAY = 4.0f;
constexpr float PACT_HUMAN_PARK = 2.0f;
}

void UpdatePactSpot(BqlState& st, std::vector<Player*> const& members, uint32 now)
{
    bool const up = std::any_of(members.begin(), members.end(),
                                [](Player* member) { return member->HasAura(SPELL_BQL_PACT); });
    if (!up)
    {
        st.pactSpot = 0;
        st.pactSinceMs = 0;
        st.pactHuman.Clear();
        return;
    }

    if (!st.pactSinceMs)
        st.pactSinceMs = now;

    if (!st.pactSpot || InShadow(st, ICC_BQL_PACT_SPOTS[st.pactSpot - 1], PACT_SPOT_CLEAR))
    {
        st.pactSpot = 1;
        for (uint8 i = 0; i < BQL_PACT_SPOT_COUNT; ++i)
            if (!InShadow(st, ICC_BQL_PACT_SPOTS[i], PACT_SPOT_CLEAR))
            {
                st.pactSpot = i + 1;
                break;
            }
    }

    if (st.pactHuman)
    {
        auto const held = std::find_if(members.begin(), members.end(),
                                       [&st](Player* member) { return member->GetGUID() == st.pactHuman; });
        if (held == members.end() || !(*held)->HasAura(SPELL_BQL_PACT))
            st.pactHuman.Clear();
    }

    if (st.pactHuman || getMSTimeDiff(st.pactSinceMs, now) < PACT_HUMAN_WAIT_MS)
        return;

    Position const& spot = ICC_BQL_PACT_SPOTS[st.pactSpot - 1];
    for (Player* member : members)
        if (!IsDutyBot(member) && member->HasAura(SPELL_BQL_PACT) && member->GetExactDist2d(spot) > PACT_HUMAN_AWAY &&
            (!st.pactHuman || member->GetGUID() < st.pactHuman))
            st.pactHuman = member->GetGUID();
}

void NotePact(BqlState const& st, Player* bot)
{
    if (!RaidObs::Active() || !IsDutyBot(bot))
        return;

    std::string value = "none";
    if (IsPactWalker(bot) && st.pactSpot)
        value = st.pactHuman ? "human" : "spot " + std::to_string(st.pactSpot);

    NoteDerived(bot, "bql.pact", value);
}

bool IsBqlPactMember(PlayerbotAI* botAI) { return IsBqlLive(botAI) && IsPactWalker(botAI->GetBot()); }

bool GetBqlPactWalk(PlayerbotAI* botAI, Position& spot)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->pactSpot || !IsPactWalker(bot))
        return false;

    if (Player* human = st->pactHuman ? ObjectAccessor::GetPlayer(*bot, st->pactHuman) : nullptr)
    {
        if (!human->IsAlive() || !IccSameInstance(bot, human) || bot->GetExactDist2d(human) <= PACT_HUMAN_PARK)
            return false;

        spot = human->GetPosition();
        return true;
    }

    Position const& pact = ICC_BQL_PACT_SPOTS[st->pactSpot - 1];
    if (bot->GetExactDist2d(pact) <= PACT_PARK)
        return false;

    spot = pact;
    return true;
}
}
