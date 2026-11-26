/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletHazards.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSvalna
{
namespace
{
constexpr float WHIRLWIND_RADIUS = 8.0f;
constexpr float ORB_RADIUS = 6.0f;
constexpr int32 ORB_LEAD_MS = 3000;
constexpr float ORB_SPEED = 5.0f;
constexpr int32 ORB_LAUNCH_MS = 600;
constexpr uint32 ORB_LAND_GRACE_MS = 500;
constexpr uint32 SPELL_SS_FROZEN_ORB_BLAST = 71286;
constexpr float DANGER_PAD = 0.75f;
constexpr float CLEAR_PAD = 2.5f;
constexpr float DODGE_SWEEP = 15.0f;
constexpr float MELEE_KEEP = 3.0f;

struct GauntletHazard
{
    Position centre;
    float radius;
    char const* kind;
};

struct ReachMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, bool> held;
};

std::vector<GauntletHazard> GauntletHazardsAround(GauntletState const& st, Player* bot)
{
    std::vector<GauntletHazard> hazards;
    if (!IsTankPlayer(bot))
        for (ObjectGuid const& guid : st.adds)
            if (Creature* add = bot->GetMap()->GetCreature(guid))
                if (add->IsAlive() && add->GetEntry() == NPC_SS_WARLORD && Casting(add, SPELL_SS_WHIRLWIND))
                    hazards.push_back({add->GetPosition(), WHIRLWIND_RADIUS, "whirlwind"});

    for (auto const& entry : st.orbs)
    {
        Player* holder = entry.first != bot->GetGUID() ? ObjectAccessor::GetPlayer(*bot, entry.first) : nullptr;
        Aura* orb = holder && holder->IsAlive() ? holder->GetAura(SPELL_SS_FROZEN_ORB) : nullptr;
        if (orb && orb->GetDuration() <= ORB_LEAD_MS)
            hazards.push_back({holder->GetPosition(), ORB_RADIUS, "orb"});
    }

    uint32 const now = getMSTime();
    for (OrbBlast const& blast : st.blasts)
        if (getMSTimeDiff(blast.launchMs, now) < blast.lifeMs)
            hazards.push_back({blast.spot, ORB_RADIUS, "orb"});

    return hazards;
}

std::vector<HazardCircle> GauntletHazards(GauntletState const& st, Player* bot, float pad)
{
    std::vector<HazardCircle> circles;
    for (GauntletHazard const& hazard : GauntletHazardsAround(st, bot))
        circles.emplace_back(hazard.centre, hazard.radius + pad);

    return circles;
}

char const* GauntletDanger(GauntletState const& st, Player* bot)
{
    for (GauntletHazard const& hazard : GauntletHazardsAround(st, bot))
        if (bot->GetExactDist2d(hazard.centre) < hazard.radius + DANGER_PAD)
            return hazard.kind;

    return nullptr;
}
}

void TrackOrbs(GauntletState& st, Player* bot, uint32 now)
{
    std::unordered_map<ObjectGuid, OrbMark> orbs;
    for (Player* member : MembersOnMap(bot))
        if (Aura* orb = member->GetAura(SPELL_SS_FROZEN_ORB))
            orbs[member->GetGUID()] = {member->GetPosition(), orb->GetCasterGUID(), orb->GetDuration()};

    for (auto const& [holder, mark] : st.orbs)
    {
        Player* player = ObjectAccessor::GetPlayer(*bot, holder);
        if (orbs.count(holder) || mark.leftMs > ORB_LAUNCH_MS || !player || !player->IsAlive())
            continue;

        Creature* caster = bot->GetMap()->GetCreature(mark.caster);
        float const flightMs = caster ? caster->GetExactDist(mark.spot) / ORB_SPEED * IN_MILLISECONDS : 0.0f;
        uint32 const lifeMs = static_cast<uint32>(flightMs) + ORB_LAND_GRACE_MS;
        st.blasts.push_back({mark.spot, now, lifeMs});
        if (RaidObs::Active())
            RaidObs::NoteHazardCircle(bot->GetMap(),
                                      sSpellMgr->GetSpellIdForDifficulty(SPELL_SS_FROZEN_ORB_BLAST, bot),
                                      mark.spot, ORB_RADIUS, lifeMs);
    }
    st.orbs.swap(orbs);

    st.blasts.erase(std::remove_if(st.blasts.begin(), st.blasts.end(),
                                   [now](OrbBlast const& blast)
                                   { return getMSTimeDiff(blast.launchMs, now) >= blast.lifeMs; }),
                    st.blasts.end());
}

bool IsSsGauntletInDanger(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    bool const danger = GauntletDanger(*st, bot) != nullptr;
    if (!danger)
        NoteDerived(bot, "ss.gauntlet.dodge", "none");

    return danger;
}

bool FindSsGauntletDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    char const* danger = st ? GauntletDanger(*st, bot) : nullptr;
    if (!danger)
        return false;

    std::vector<HazardCircle> const hazards = GauntletHazards(*st, bot, CLEAR_PAD);
    Position const from = bot->GetPosition();
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Position found;
    if (target && !PlayerbotAI::IsRanged(bot))
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  &from,
                                                  [target](float x, float y)
                                                  {
                                                      return target->GetExactDist2d(x, y) <=
                                                             target->GetCombatReach() + MELEE_KEEP;
                                                  });

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  &from);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "ss.gauntlet.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "ss.gauntlet.dodge", danger);
    spot = found;
    return true;
}

bool IsSsGauntletReachHeld(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    if (!st || PlayerbotAI::IsRanged(bot))
        return false;

    thread_local ReachMemo memo;
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.held.clear();
    }

    auto const cached = memo.held.find(bot->GetGUID());
    if (cached != memo.held.end())
        return cached->second;

    bool held = false;
    if (Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get())
        for (HazardCircle const& hazard : GauntletHazards(*st, bot, CLEAR_PAD))
            held = held || target->GetExactDist2d(hazard.first) < hazard.second;

    memo.held[bot->GetGUID()] = held;
    return held;
}
}
