/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaDream.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <vector>

#include "Creature.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"

namespace IccValithria
{
namespace
{
constexpr int32 DESCENT_MS = 3500;
constexpr int32 REFRESHED_MS = 19000;
constexpr float GATHER_RANGE = 6.0f;
constexpr float CLOUD_ARRIVE = 3.0f;
constexpr uint32 CLOUD_POP_MS = 1300;
constexpr uint32 CLOUD_FORGET_MS = 5000;
constexpr float LAND_HEIGHT = 1.0f;

Player* LowestGuid(std::vector<Player*> const& players)
{
    Player* lowest = nullptr;
    for (Player* player : players)
        if (!lowest || player->GetGUID() < lowest->GetGUID())
            lowest = player;

    return lowest;
}

bool Refreshed(Player* player)
{
    Aura* dream = player->GetAura(SPELL_DREAM_STATE);
    Aura* vigor = player->GetAura(VigorId(player));
    return dream && vigor && vigor->GetDuration() - dream->GetDuration() >= REFRESHED_MS;
}
}

void UpdateDream(VdState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<Player*> group;
    for (Player* member : members)
        if (IsDutyBot(member) && Dreaming(member) && Refreshed(member))
            group.push_back(member);

    for (auto itr = st.popped.begin(); itr != st.popped.end();)
        itr = getMSTimeDiff(itr->second, now) > CLOUD_FORGET_MS ? st.popped.erase(itr) : std::next(itr);

    Player* leader = LowestGuid(group);
    st.dreamLeader = leader ? leader->GetGUID() : ObjectGuid::Empty;
    ObjectGuid const before = st.dreamCloud;
    if (!leader)
    {
        st.dreamCloud = ObjectGuid::Empty;
        st.cloudArrivedMs = 0;
        if (!before.IsEmpty())
            NoteDerived(bot, "vd.cloud", "none");
        return;
    }

    std::vector<Creature*> clouds = Resolve(bot, st.clouds);
    Creature* target = nullptr;
    for (Creature* cloud : clouds)
        if (cloud->GetGUID() == st.dreamCloud)
            target = cloud;

    if (target && leader->GetExactDist(target) <= CLOUD_ARRIVE)
    {
        if (!st.cloudArrivedMs)
            st.cloudArrivedMs = now;
        else if (getMSTimeDiff(st.cloudArrivedMs, now) >= CLOUD_POP_MS)
        {
            st.popped[target->GetGUID()] = now;
            target = nullptr;
        }
    }
    else
        st.cloudArrivedMs = 0;

    if (!target)
    {
        st.cloudArrivedMs = 0;
        for (Creature* cloud : clouds)
            if (!st.popped.count(cloud->GetGUID()) &&
                (!target || leader->GetExactDist(cloud) < leader->GetExactDist(target)))
                target = cloud;
    }

    st.dreamCloud = target ? target->GetGUID() : ObjectGuid::Empty;
    if (st.dreamCloud != before)
        NoteDerived(bot, "vd.cloud",
                    target ? "cloud " + RaidObs::DescribeAssignment(target->GetGUID()) : std::string("none"));
}

VdFlight GetVdFlight(PlayerbotAI* botAI, Position& dest)
{
    Player* bot = botAI->GetBot();
    if (LandingPending(bot))
    {
        NoteDerived(bot, "vd.dream", "land");
        return VdFlight::Land;
    }

    Creature* valithria = GetVdValithria(botAI);
    if (!valithria)
        return VdFlight::None;

    Aura* dream = bot->GetAura(SPELL_DREAM_STATE);
    if (!dream)
    {
        if (IsDutyBot(bot) && IsHealer(bot))
            NoteDerived(bot, "vd.dream", "none");
        return VdFlight::None;
    }

    if (dream->GetDuration() <= DESCENT_MS)
    {
        float const angle = valithria->GetAngle(bot);
        float const radius = std::min(valithria->GetExactDist2d(bot), VD_KITE_RADIUS);
        dest.Relocate(valithria->GetPositionX() + radius * std::cos(angle),
                      valithria->GetPositionY() + radius * std::sin(angle), valithria->GetPositionZ() + LAND_HEIGHT);
        NoteDerived(bot, "vd.dream", "descend");
        return VdFlight::Descend;
    }

    std::vector<Player*> humans;
    for (Player* member : MembersOnMap(bot))
        if (!IsDutyBot(member) && Dreaming(member))
            humans.push_back(member);
    if (Player* human = LowestGuid(humans))
    {
        dest = human->GetPosition();
        NoteDerived(bot, "vd.dream", "human");
        return VdFlight::Human;
    }

    VdState const* st = VdStateOf(bot);
    std::vector<Creature*> clouds = st ? Resolve(bot, st->clouds) : std::vector<Creature*>();
    if (st && !Refreshed(bot))
    {
        Creature* nearest = nullptr;
        for (Creature* cloud : clouds)
            if (!st->popped.count(cloud->GetGUID()) &&
                (!nearest || bot->GetExactDist(cloud) < bot->GetExactDist(nearest)))
                nearest = cloud;

        if (nearest)
        {
            dest = nearest->GetPosition();
            NoteDerived(bot, "vd.dream", "refresh");
            return VdFlight::Refresh;
        }
    }
    else if (st)
    {
        Player* leader = st->dreamLeader.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, st->dreamLeader);
        if (leader && leader != bot && bot->GetExactDist(leader) > GATHER_RANGE)
        {
            dest = leader->GetPosition();
            NoteDerived(bot, "vd.dream", "gather");
            return VdFlight::Gather;
        }

        for (Creature* cloud : clouds)
            if (cloud->GetGUID() == st->dreamCloud)
            {
                dest = cloud->GetPosition();
                NoteDerived(bot, "vd.dream", "cloud");
                return VdFlight::Cloud;
            }
    }

    dest = bot->GetPosition();
    NoteDerived(bot, "vd.dream", "hover");
    return VdFlight::Hover;
}

bool IsVdDreamAuraHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_PALADIN && IsDutyBot(bot) && IsVdDreaming(botAI);
}

bool WantsVdDreamAura(PlayerbotAI* botAI)
{
    return IsVdDreamAuraHeld(botAI) && !botAI->GetBot()->HasAura(SPELL_VD_CRUSADER_AURA) &&
           botAI->CanCastSpell("crusader aura", botAI->GetBot());
}
}
