/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaHealers.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ValithriaKite.h"

namespace IccValithria
{
namespace
{
constexpr float PORTAL_AT = 2.0f;
constexpr float HEAL_CHECK_RANGE = 40.0f;
constexpr float RAID_LOW_PCT = 40.0f;
constexpr float RAID_TANK_TOPPED_PCT = 85.0f;
constexpr float RAID_HURT_PCT = 65.0f;

constexpr uint8 HEALER_RAID = 1;
constexpr uint8 HEALER_PORTAL = 2;
constexpr size_t RAID_HEALERS = 1;

constexpr float BEACON_RANGE = 60.0f;
constexpr int32 BEACON_REFRESH_MS = 5000;

constexpr uint32 SPELL_INNERVATE = 29166;
constexpr float INNERVATE_MANA_PCT = 60.0f;

using IcecrownHelpers::IsHeroic;

uint8 NightmareStacks(Player* bot)
{
    if (!IsHeroic(bot))
        return 0;

    Aura* nightmares = bot->GetAura(VigorId(bot));
    return nightmares ? nightmares->GetStackAmount() : 0;
}

Creature* RealPortalAt(VdState const& st, Player* bot, Position const& spot)
{
    for (Creature* portal : Resolve(bot, st.portals))
        if (portal->GetExactDist2d(spot) <= PORTAL_AT)
            return portal;

    return nullptr;
}

bool TakesInnervate(VdState const& st, Player* member)
{
    if (!IsHealer(member) || !member->GetMaxPower(POWER_MANA) || Dreaming(member) ||
        member->HasAura(SPELL_INNERVATE) || member->HasAura(VigorId(member)) ||
        member->GetPowerPct(POWER_MANA) >= INNERVATE_MANA_PCT)
        return false;

    auto const duty = st.healer.find(member->GetGUID());
    return duty == st.healer.end() || duty->second != HEALER_PORTAL;
}

bool OnDuty(VdState const* st, Player* bot)
{
    return st && IsDutyBot(bot) && IsHealer(bot) && !Dreaming(bot) && !Kiting(*st, bot);
}

bool RaidDuty(VdState const& st, Player* bot)
{
    auto const duty = st.healer.find(bot->GetGUID());
    return duty != st.healer.end() && duty->second == HEALER_RAID;
}

bool HurtInReach(Player* bot, std::vector<Player*> const& members, bool raid)
{
    for (Player* member : members)
    {
        if (Dreaming(member) || bot->GetExactDist(member) > HEAL_CHECK_RANGE)
            continue;

        float const least = !raid ? RAID_LOW_PCT : IsTankPlayer(member) ? RAID_TANK_TOPPED_PCT : RAID_HURT_PCT;
        if (member->GetHealthPct() < least)
            return true;
    }

    return false;
}

Player* HurtTankOutOfReach(Player* bot, std::vector<Player*> const& members)
{
    Player* lowest = nullptr;
    for (Player* member : members)
    {
        if (!IsTankPlayer(member) || Dreaming(member) || bot->GetExactDist(member) <= HEAL_CHECK_RANGE ||
            member->GetHealthPct() >= RAID_TANK_TOPPED_PCT)
            continue;

        if (!lowest || member->GetHealthPct() < lowest->GetHealthPct())
            lowest = member;
    }

    return lowest;
}
}

void AssignHealers(VdState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> healers;
    for (Player* member : members)
        if (IsDutyBot(member) && IsHealer(member))
            healers.push_back(member);

    std::sort(healers.begin(), healers.end(),
              [](Player* a, Player* b)
              {
                  return std::make_tuple(a->getClass() == CLASS_PALADIN, a->GetGUID()) <
                         std::make_tuple(b->getClass() == CLASS_PALADIN, b->GetGUID());
              });

    size_t const raid = healers.size() > 1 ? RAID_HEALERS : 0;

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, duty] : st.healer)
        if (std::none_of(healers.begin(), healers.end(), [&](Player* healer) { return healer->GetGUID() == guid; }))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        st.healer.erase(guid);

    for (size_t i = 0; i < healers.size(); ++i)
    {
        uint8 const duty = i < raid ? HEALER_RAID : HEALER_PORTAL;
        auto const itr = st.healer.find(healers[i]->GetGUID());
        if (itr == st.healer.end() || itr->second != duty)
            st.healer[healers[i]->GetGUID()] = duty;
    }
}

void AssignPortals(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<ObjectGuid> lapsed;
    for (auto const& [guid, portal] : st.portalClaim)
    {
        Player* healer = ObjectAccessor::GetPlayer(*bot, guid);
        auto const spot = st.claimSpot.find(guid);
        auto const duty = st.healer.find(guid);
        bool const waiting = std::find(st.preEffects.begin(), st.preEffects.end(), portal) != st.preEffects.end();
        bool const open = spot != st.claimSpot.end() && RealPortalAt(st, bot, spot->second);
        if (!healer || !healer->IsAlive() || Dreaming(healer) || duty == st.healer.end() ||
            duty->second != HEALER_PORTAL || (!waiting && !open))
            lapsed.push_back(guid);
    }
    for (ObjectGuid const& guid : lapsed)
    {
        st.portalClaim.erase(guid);
        st.claimSpot.erase(guid);
    }

    std::vector<Player*> healers;
    for (Player* member : members)
    {
        auto const duty = st.healer.find(member->GetGUID());
        if (duty == st.healer.end() || duty->second != HEALER_PORTAL || st.portalClaim.count(member->GetGUID()) ||
            Dreaming(member) || Kiting(st, member) || NightmareStacks(member) >= VD_NIGHTMARE_STACK_CAP)
            continue;

        healers.push_back(member);
    }
    std::sort(healers.begin(), healers.end(), IccGuidLess());

    std::vector<Creature*> spots = Resolve(bot, st.preEffects);
    for (Creature* portal : Resolve(bot, st.portals))
        spots.push_back(portal);

    for (Player* healer : healers)
    {
        Creature* best = nullptr;
        for (Creature* portal : spots)
        {
            bool taken = false;
            for (auto const& [guid, spot] : st.claimSpot)
                taken = taken || portal->GetExactDist2d(spot) <= PORTAL_AT;
            if (taken)
                continue;

            if (!best || healer->GetExactDist2d(portal) < healer->GetExactDist2d(best))
                best = portal;
        }

        if (!best)
            break;

        st.portalClaim[healer->GetGUID()] = best->GetGUID();
        st.claimSpot[healer->GetGUID()] = best->GetPosition();
    }
}

void UpdateStand(VdState& st, Player* bot)
{
    Stand& stand = st.stands[bot->GetGUID()];
    auto const spot = st.claimSpot.find(bot->GetGUID());
    if (spot == st.claimSpot.end() || Dreaming(bot))
    {
        stand.set = false;
        return;
    }

    if (!stand.set || stand.spot.GetExactDist2d(spot->second) > 0.5f)
    {
        stand.set = true;
        stand.spot = spot->second;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= VD_STAND_UNPARK : distance <= VD_STAND_PARK;
}

void NoteWave(VdState const& st, Player* bot)
{
    if (!RaidObs::Active() || !IsDutyBot(bot) || !IsHealer(bot) || Dreaming(bot))
        return;

    NoteDerived(bot, "vd.wave", !st.portals.empty() ? "open" : !st.preEffects.empty() ? "pre" : "none");
}

bool GetVdPortalWalk(PlayerbotAI* botAI, Position& spot, Creature*& portal)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    portal = nullptr;
    if (!st || Dreaming(bot))
        return false;

    auto const claim = st->claimSpot.find(bot->GetGUID());
    if (claim == st->claimSpot.end())
        return false;

    spot = claim->second;
    portal = RealPortalAt(*st, bot, spot);
    if (portal)
        return true;

    for (Position const& manaVoid : st->voids)
        if (manaVoid.GetExactDist2d(spot) < VOID_RADIUS + DANGER_PAD)
            return false;

    auto const stand = st->stands.find(bot->GetGUID());
    return stand == st->stands.end() || !stand->second.set || !stand->second.parked;
}

bool IsVdHoldingPortal(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && st->claimSpot.count(bot->GetGUID()) && !Dreaming(bot);
}

Creature* GetVdHealTarget(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!OnDuty(st, bot))
        return nullptr;

    bool const raid = RaidDuty(*st, bot);
    std::vector<Player*> const members = MembersOnMap(bot);
    if (HurtInReach(bot, members, raid) || (raid && HurtTankOutOfReach(bot, members)))
        return nullptr;

    return valithria;
}

Player* GetVdTankToReach(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!OnDuty(st, bot) || !RaidDuty(*st, bot))
        return nullptr;

    std::vector<Player*> const members = MembersOnMap(bot);
    return HurtInReach(bot, members, true) ? nullptr : HurtTankOutOfReach(bot, members);
}

Player* GetVdInnervateTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DRUID || !IsDutyBot(bot) || PlayerbotAI::IsTank(bot) || Dreaming(bot) ||
        !bot->HasSpell(SPELL_INNERVATE) || bot->GetSpellHistory()->HasCooldown(SPELL_INNERVATE))
        return nullptr;

    VdState const* st = LiveState(botAI);
    SpellInfo const* info = st ? sSpellMgr->GetSpellInfo(SPELL_INNERVATE) : nullptr;
    if (!info)
        return nullptr;

    float const range = info->GetMaxRange(true, bot);
    Player* driest = nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        if (!TakesInnervate(*st, member) || !bot->IsWithinDistInMap(member, range) || !bot->IsWithinLOSInMap(member))
            continue;

        if (!driest || member->GetPowerPct(POWER_MANA) < driest->GetPowerPct(POWER_MANA))
            driest = member;
    }

    return driest && botAI->CanCastSpell(SPELL_INNERVATE, driest) ? driest : nullptr;
}

bool IsVdBeaconOnHer(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PALADIN || !IsDutyBot(bot) || !IsHealer(bot))
        return false;

    VdState const* st = LiveState(botAI);
    if (!st)
        return false;

    auto const duty = st->healer.find(bot->GetGUID());
    return duty != st->healer.end() && (duty->second == HEALER_RAID || IsHeroic(bot));
}

Creature* GetVdBeaconTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PALADIN || !IsDutyBot(bot) || !IsHealer(bot))
        return nullptr;

    bool const onHer = IsVdBeaconOnHer(botAI);
    NoteDerived(bot, "vd.beacon", onHer ? "her" : "none");
    Creature* valithria = onHer ? GetVdValithria(botAI) : nullptr;
    if (!valithria || Dreaming(bot) || bot->GetExactDist(valithria) > BEACON_RANGE)
        return nullptr;

    Aura* beacon = valithria->GetAura(SPELL_VD_BEACON_OF_LIGHT, bot->GetGUID());
    if (beacon && beacon->GetDuration() > BEACON_REFRESH_MS)
        return nullptr;

    return botAI->CanCastSpell("beacon of light", valithria) && bot->IsWithinLOSInMap(valithria) ? valithria
                                                                                                 : nullptr;
}
}
