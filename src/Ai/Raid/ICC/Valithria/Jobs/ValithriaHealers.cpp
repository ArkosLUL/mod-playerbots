/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaHealers.h"

#include <algorithm>
#include <string>
#include <tuple>
#include <unordered_set>
#include <vector>

#include "AiFactory.h"
#include "CharmInfo.h"
#include "Creature.h"
#include "DBCStores.h"
#include "ICCSharedHelpers.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "PetDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaDream.h"
#include "ValithriaHazards.h"
#include "ValithriaKite.h"

namespace IccValithria
{
namespace
{
constexpr float PORTAL_AT = 2.0f;
constexpr float PORTAL_SKIP_PCT = 97.0f;
constexpr float HEAL_CHECK_RANGE = 40.0f;
constexpr float RAID_TANK_TOPPED_PCT = 85.0f;
constexpr float RAID_HURT_PCT = 65.0f;

constexpr float DREAMER_LOW_PCT = 50.0f;
constexpr float DREAMER_LOW_SECONDS = 4.0f;
constexpr float DREAMER_DIRE_PCT = 25.0f;
constexpr float DREAMER_DIRE_SECONDS = 2.0f;
constexpr uint32 LEFT_DREAM_MS = 10000;

constexpr uint8 HEALER_RAID = 1;
constexpr uint8 HEALER_PORTAL = 2;
constexpr size_t RAID_HEALERS = 1;

constexpr float BEACON_RANGE = 60.0f;
constexpr int32 BEACON_REFRESH_MS = 5000;

constexpr uint32 SPELL_INNERVATE = 29166;
constexpr float INNERVATE_MANA_PCT = 60.0f;

constexpr float RAID_STAND_SLACK = 5.0f;

constexpr float PET_PARK_OFFSET = 2.0f;
constexpr float PET_PARKED = 3.0f;
constexpr int32 PET_TENACITY = 1;
constexpr float HOLY_LIGHT_RANGE = 40.0f;

using IcecrownHelpers::IsHeroic;

Pet* LivePet(Player* hunter)
{
    Pet* pet = hunter->getClass() == CLASS_HUNTER ? hunter->GetPet() : nullptr;
    return pet && pet->IsAlive() && pet->IsInWorld() && pet->GetCharmInfo() ? pet : nullptr;
}

bool Tenacity(Pet* pet)
{
    CreatureFamilyEntry const* family = sCreatureFamilyStore.LookupEntry(pet->GetCreatureTemplate()->family);
    return family && family->petTalentType == PET_TENACITY;
}

Position PetPark(float x, float y, float z) { return Position(x + PET_PARK_OFFSET, y, z); }

Position PetPark(Creature* valithria)
{
    return PetPark(valithria->GetPositionX(), valithria->GetPositionY(), valithria->GetPositionZ());
}

bool PetOnPark(Pet* pet, Position const& spot)
{
    CharmInfo* charmInfo = pet->GetCharmInfo();
    if (!pet->HasReactState(REACT_PASSIVE) || !charmInfo->HasCommandState(COMMAND_STAY))
        return false;

    return pet->GetExactDist2d(spot) <= PET_PARKED ||
           (charmInfo->IsReturning() && pet->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE);
}

ReactStates DefaultReact()
{
    switch (sPlayerbotAIConfig.DefaultPetStance)
    {
        case 0:
            return REACT_PASSIVE;
        case 2:
            return REACT_AGGRESSIVE;
        default:
            return REACT_DEFENSIVE;
    }
}

bool DiscPriest(Player* member)
{
    return member->getClass() == CLASS_PRIEST && AiFactory::GetPlayerSpecTab(member) == PRIEST_TAB_DISCIPLINE;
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

bool HurtInReach(Player* bot, std::vector<Player*> const& members)
{
    for (Player* member : members)
    {
        if (Dreaming(member) || bot->GetExactDist(member) > HEAL_CHECK_RANGE)
            continue;

        float const least = IsTankPlayer(member) ? RAID_TANK_TOPPED_PCT : RAID_HURT_PCT;
        if (member->GetHealthPct() < least)
            return true;
    }

    return false;
}

float NightmareDps(Player* player)
{
    AuraEffect const* dot = player->GetAuraEffect(SPELL_VD_TWISTED_NIGHTMARES, EFFECT_0);
    return dot && dot->GetAmplitude() > 0
               ? static_cast<float>(dot->GetAmount()) * IN_MILLISECONDS / static_cast<float>(dot->GetAmplitude())
               : 0.0f;
}

float Margin(Player* player, float pct, float seconds)
{
    float const line =
        std::max(static_cast<float>(player->GetMaxHealth()) * pct / 100.0f, NightmareDps(player) * seconds);
    return line > 0.0f ? static_cast<float>(player->GetHealth()) / line : 1.0f;
}

float LowMargin(Player* player) { return Margin(player, DREAMER_LOW_PCT, DREAMER_LOW_SECONDS); }

bool Dire(Player* player)
{
    return player->HasAura(SPELL_VD_TWISTED_NIGHTMARES) &&
           Margin(player, DREAMER_DIRE_PCT, DREAMER_DIRE_SECONDS) < 1.0f;
}

void NoteKiteHeal(Player* bot, bool self)
{
    NoteDerived(bot, "vd.lowheal", self ? "kite " + RaidObs::DescribeAssignment(bot->GetGUID()) : std::string("none"));
}

bool LeftDreamLately(VdState const& st, Player* player, uint32 now)
{
    auto const left = st.dreamLeftMs.find(player->GetGUID());
    return left != st.dreamLeftMs.end() && getMSTimeDiff(left->second, now) <= LEFT_DREAM_MS;
}

Unit* HealUnderway(Player* caster)
{
    for (CurrentSpellTypes type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
    {
        Spell* spell = caster->GetCurrentSpell(type);
        if (spell && spell->GetSpellInfo()->IsPositive())
            if (Unit* target = ObjectAccessor::GetUnit(*caster, spell->m_targets.GetUnitTargetGUID()))
                return target;
    }

    return nullptr;
}

Player* LowDreamer(VdState const& st, Player* bot, std::vector<Player*> const& members, uint32 now, bool leftOnly)
{
    bool const dreaming = Dreaming(bot);
    Player* lowest = nullptr;
    float lowestMargin = 1.0f;
    for (Player* member : members)
    {
        if (Dreaming(member) != dreaming || bot->GetExactDist(member) > HEAL_CHECK_RANGE)
            continue;

        auto const duty = st.healer.find(member->GetGUID());
        bool const dreamer = dreaming || (duty != st.healer.end() && duty->second == HEALER_PORTAL) ||
                             member->HasAura(SPELL_VD_TWISTED_NIGHTMARES) || st.dreamLeftMs.count(member->GetGUID());
        if (!dreamer || (leftOnly && !LeftDreamLately(st, member, now)))
            continue;

        float const margin = LowMargin(member);
        if (margin >= lowestMargin || (member != bot && !bot->IsWithinLOSInMap(member)))
            continue;

        bool const healed = std::any_of(members.begin(), members.end(),
                                        [&](Player* other) { return other != bot && HealUnderway(other) == member; });
        if (healed)
            continue;

        lowest = member;
        lowestMargin = margin;
    }

    return lowest;
}

Position PortalStand(Player* bot, Position const& portal)
{
    float const gap = bot->GetExactDist2d(portal);
    if (gap <= VD_PORTAL_STAND)
        return portal;

    float const scale = VD_PORTAL_STAND / gap;
    return Position(portal.GetPositionX() + (bot->GetPositionX() - portal.GetPositionX()) * scale,
                    portal.GetPositionY() + (bot->GetPositionY() - portal.GetPositionY()) * scale,
                    portal.GetPositionZ());
}
}

bool NightmaresLow(Player* player)
{
    return player->HasAura(SPELL_VD_TWISTED_NIGHTMARES) && LowMargin(player) < 1.0f;
}

Creature* ClaimedOpenPortal(VdState const& st, Player* bot)
{
    auto const claim = st.claimSpot.find(bot->GetGUID());
    return claim != st.claimSpot.end() ? RealPortalAt(st, bot, claim->second) : nullptr;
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
                  return std::make_tuple(!DiscPriest(a), a->getClass() == CLASS_PALADIN, a->GetGUID()) <
                         std::make_tuple(!DiscPriest(b), b->getClass() == CLASS_PALADIN, b->GetGUID());
              });

    size_t const raid = healers.size() > 1 ? RAID_HEALERS : 0;

    std::vector<ObjectGuid> gone;
    for (auto const& [guid, duty] : st.healer)
        if (std::none_of(healers.begin(), healers.end(), [&](Player* healer) { return healer->GetGUID() == guid; }))
            gone.push_back(guid);
    for (ObjectGuid const& guid : gone)
        st.healer.erase(guid);

    for (size_t i = 0; i < healers.size(); ++i)
        st.healer.Set(healers[i]->GetGUID(), i < raid ? HEALER_RAID : HEALER_PORTAL);
}

void LatchPortalSkip(VdState& st, Creature* valithria)
{
    bool const open = !st.portals.empty();
    if (open == st.portalsOpen)
        return;

    st.portalsOpen = open;
    float const pct = valithria->GetHealthPct();
    st.portalSkip = open && pct >= PORTAL_SKIP_PCT ? static_cast<uint8>(pct) : 0;
    if (!st.portalSkip)
        return;

    std::vector<ObjectGuid> claimed;
    for (auto const& [guid, portal] : st.portalClaim)
        claimed.push_back(guid);
    for (ObjectGuid const& guid : claimed)
        st.portalClaim.erase(guid);
    st.claimSpot.clear();
}

void AssignPortals(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    if (st.portalSkip)
        return;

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

    auto const taken = [&st](Creature* portal)
    {
        for (auto const& [guid, spot] : st.claimSpot)
            if (portal->GetExactDist2d(spot) <= PORTAL_AT)
                return true;

        return false;
    };

    std::vector<Player*> chased;
    for (Player* member : members)
        if (st.claimSpot.count(member->GetGUID()) && !Dreaming(member) && ChasingZombie(st, member))
            chased.push_back(member);
    std::sort(chased.begin(), chased.end(), IccGuidLess());

    std::vector<Creature*> const open = Resolve(bot, st.portals);
    for (Player* healer : chased)
    {
        Creature* zombie = ChasingZombie(st, healer);
        Creature* claimed = ClaimedOpenPortal(st, healer);
        if (!claimed || ReachesPortal(st, healer, zombie, claimed))
            continue;

        Creature* best = nullptr;
        for (Creature* portal : open)
            if (!taken(portal) && ReachesPortal(st, healer, zombie, portal) &&
                (!best || healer->GetExactDist2d(portal) < healer->GetExactDist2d(best)))
                best = portal;

        if (best)
        {
            st.portalClaim[healer->GetGUID()] = best->GetGUID();
            st.claimSpot[healer->GetGUID()] = best->GetPosition();
        }
    }

    std::vector<Player*> healers;
    for (Player* member : members)
    {
        auto const duty = st.healer.find(member->GetGUID());
        if (duty == st.healer.end() || duty->second != HEALER_PORTAL || st.portalClaim.count(member->GetGUID()) ||
            Dreaming(member))
            continue;

        healers.push_back(member);
    }
    std::sort(healers.begin(), healers.end(), IccGuidLess());

    std::vector<Creature*> spots = Resolve(bot, st.preEffects);
    spots.insert(spots.end(), open.begin(), open.end());

    for (Player* healer : healers)
    {
        Creature* best = nullptr;
        for (Creature* portal : spots)
            if (!taken(portal) && (!best || healer->GetExactDist2d(portal) < healer->GetExactDist2d(best)))
                best = portal;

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

void NoteDreamExits(VdState& st, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_set<ObjectGuid> dreaming;
    for (Player* member : members)
    {
        if (Dreaming(member))
            dreaming.insert(member->GetGUID());
        else if (st.inDream.count(member->GetGUID()))
            st.dreamLeftMs[member->GetGUID()] = now;
    }

    st.inDream.swap(dreaming);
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

    spot = PortalStand(bot, claim->second);
    portal = RealPortalAt(*st, bot, claim->second);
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

Unit* GetVdHealTarget(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsHealer(bot) || Dreaming(bot))
        return nullptr;

    if (Kiting(*st, bot))
    {
        NoteKiteHeal(bot, NightmaresLow(bot));
        return nullptr;
    }

    std::vector<Player*> const members = MembersOnMap(bot);
    uint32 const now = getMSTime();
    bool const raid = RaidDuty(*st, bot);
    Player* low = LowDreamer(*st, bot, members, now, raid);
    if (!low && raid && !HurtInReach(bot, members))
        low = LowDreamer(*st, bot, members, now, false);

    NoteDerived(bot, "vd.lowheal", low ? "out " + RaidObs::DescribeAssignment(low->GetGUID()) : std::string("none"));
    if (low)
        return low;

    return raid && HurtInReach(bot, members) ? nullptr : valithria;
}

VdDreamHeal GetVdDreamHeal(PlayerbotAI* botAI, Player*& target, int32& castWithinMs)
{
    target = nullptr;
    castWithinMs = 0;
    Player* bot = botAI->GetBot();
    Aura* dream = IsDutyBot(bot) && IsHealer(bot) ? bot->GetAura(SPELL_DREAM_STATE) : nullptr;
    VdState const* st = dream ? LiveState(botAI) : nullptr;
    if (!st)
        return VdDreamHeal::None;

    VdDreamHeal heal = VdDreamHeal::None;
    bool const descent = dream->GetDuration() <= VD_DESCENT_MS;
    int32 const still = VdDreamStillMs(bot, dream);
    Unit* underway = HealUnderway(bot);
    Player* healed = underway ? underway->ToPlayer() : nullptr;
    bool dire = false;
    if (!descent && healed && Dreaming(healed) && LowMargin(healed) < 1.0f && (still > 0 || Dire(healed)))
        heal = VdDreamHeal::Hold;
    else if ((target = LowDreamer(*st, bot, MembersOnMap(bot), getMSTime(), false)))
    {
        dire = !descent && still <= 0 && Dire(target);
        heal = descent ? VdDreamHeal::Descent : still > 0 || dire ? VdDreamHeal::Heal : VdDreamHeal::Fly;
    }

    castWithinMs = still > 0 ? still : dream->GetDuration() - VD_DESCENT_MS;
    std::string const pick = target ? " " + RaidObs::DescribeAssignment(target->GetGUID()) : std::string();
    NoteDerived(bot, "vd.lowheal",
                heal == VdDreamHeal::Hold      ? std::string("hold")
                : heal == VdDreamHeal::Heal    ? (dire ? "dire" : "dream") + pick
                : heal == VdDreamHeal::Fly     ? "fly" + pick
                : heal == VdDreamHeal::Descent ? "descent" + pick
                                               : std::string("none"));
    return heal;
}

Player* GetVdKiteSelfHeal(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsHealer(bot) || Dreaming(bot) || !Kiting(*st, bot))
        return nullptr;

    bool const self = NightmaresLow(bot);
    NoteKiteHeal(bot, self);
    return self ? bot : nullptr;
}

bool IsVdRaidHealer(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return OnDuty(st, bot) && RaidDuty(*st, bot);
}

bool GetVdRaidStand(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!OnDuty(st, bot) || !RaidDuty(*st, bot))
        return false;

    spot = RaidStand(valithria);
    return bot->GetExactDist2d(spot) > RAID_STAND_SLACK && !SpotInHazard(*st, bot, spot);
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
    return duty != st->healer.end() && (duty->second == HEALER_RAID || IsHeroic(bot) || !st->petHunter.IsEmpty());
}

void AssignPet(VdState& st, std::vector<Player*> const& members)
{
    bool const paladin = std::any_of(members.begin(), members.end(),
                                     [](Player* member)
                                     {
                                         return member->getClass() == CLASS_PALADIN && IsHealer(member) &&
                                                member->IsAlive();
                                     });

    Player* hunter = nullptr;
    for (Player* member : members)
    {
        Pet* pet = paladin && IsDutyBot(member) ? LivePet(member) : nullptr;
        if (pet && (!hunter || std::make_tuple(!Tenacity(pet), member->GetGUID()) <
                                   std::make_tuple(!Tenacity(LivePet(hunter)), hunter->GetGUID())))
            hunter = member;
    }

    st.petHunter = hunter ? hunter->GetGUID() : ObjectGuid::Empty;
}

Pet* GetVdPetToPark(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_HUNTER || !IsDutyBot(bot))
        return nullptr;

    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Pet* pet = st && st->petHunter == bot->GetGUID() ? LivePet(bot) : nullptr;
    NoteDerived(bot, "vd.pet", pet ? "park " + RaidObs::DescribeAssignment(pet->GetGUID()) : std::string("none"));
    if (!pet)
        return nullptr;

    spot = PetPark(valithria);
    return PetOnPark(pet, spot) ? nullptr : pet;
}

void ParkVdPet(Pet* pet, Position const& spot)
{
    CharmInfo* charmInfo = pet->GetCharmInfo();
    pet->AttackStop();
    pet->CastStop();
    pet->SetReactState(REACT_PASSIVE);
    charmInfo->SetPlayerReactState(REACT_PASSIVE);
    charmInfo->SetCommandState(COMMAND_STAY);
    charmInfo->SetIsCommandAttack(false);
    charmInfo->SetIsCommandFollow(false);
    charmInfo->SetIsFollowing(false);
    charmInfo->SetIsAtStay(false);
    charmInfo->SetIsReturning(true);
    pet->GetMotionMaster()->Clear(false);
    // point id must be the pet's guid counter or PetAI never marks it at stay
    pet->GetMotionMaster()->MovePoint(pet->GetGUID().GetCounter(), spot.GetPositionX(), spot.GetPositionY(),
                                      spot.GetPositionZ());
}

void ReleaseVdPets(Player* bot)
{
    Position const spot = PetPark(VD_HOME_X, VD_HOME_Y, bot->GetPositionZ());
    for (Player* member : MembersOnMap(bot))
    {
        Pet* pet = IsDutyBot(member) ? LivePet(member) : nullptr;
        if (!pet || !pet->HasReactState(REACT_PASSIVE) || !pet->GetCharmInfo()->HasCommandState(COMMAND_STAY) ||
            pet->GetExactDist2d(spot) > PET_PARKED)
            continue;

        CharmInfo* charmInfo = pet->GetCharmInfo();
        ReactStates const react = DefaultReact();
        pet->SetReactState(react);
        charmInfo->SetPlayerReactState(react);
        charmInfo->SetCommandState(COMMAND_FOLLOW);
        charmInfo->SetIsCommandAttack(false);
        charmInfo->SetIsAtStay(false);
        charmInfo->SetIsReturning(true);
        charmInfo->SetIsCommandFollow(true);
        charmInfo->SetIsFollowing(false);
        charmInfo->RemoveStayPosition();
        pet->GetMotionMaster()->MoveFollow(member, PET_FOLLOW_DIST, pet->GetFollowAngle());
    }
}

Creature* GetVdParkedPet(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || st->petHunter.IsEmpty() || !valithria->HasAura(SPELL_VD_BEACON_OF_LIGHT, bot->GetGUID()))
        return nullptr;

    Player* hunter = ObjectAccessor::GetPlayer(*bot, st->petHunter);
    Pet* pet = hunter ? LivePet(hunter) : nullptr;
    return pet && pet->GetExactDist2d(PetPark(valithria)) <= PET_PARKED &&
                   bot->IsWithinDistInMap(pet, HOLY_LIGHT_RANGE) && bot->IsWithinLOSInMap(pet)
               ? pet
               : nullptr;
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
