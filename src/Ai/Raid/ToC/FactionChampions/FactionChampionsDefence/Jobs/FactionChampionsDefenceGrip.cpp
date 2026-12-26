/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefenceGrip.h"

#include "Creature.h"
#include "FactionChampionsTargets.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "Pet.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCData.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float GRIP_GOAL = 45.0f;
constexpr float CHAMPION_HEAL_REACH = 40.0f;
constexpr float GRIP_ARRIVE = 2.0f;
constexpr float GRIP_SAME_STAND = 0.5f;

bool WantsPull(Unit* target, std::vector<Unit*> const& champions, Position const& packCentre)
{
    return target->GetExactDist2d(&packCentre) < GRIP_GOAL ||
           std::ranges::any_of(champions,
                               [target](Unit* champion)
                               {
                                   return champion != target && IsHealer(KindOf(champion)) &&
                                          champion->GetExactDist2d(target) <= CHAMPION_HEAL_REACH;
                               });
}

bool GripsFromHere(Player* dk, Unit* target, Position const& packCentre)
{
    return dk->GetExactDist2d(&packCentre) >= target->GetExactDist2d(&packCentre) + GRIP_MIN_GAIN &&
           dk->IsWithinCombatRange(target, GRIP_RANGE) && dk->IsWithinLOSInMap(target);
}

template <class InPlace>
Player* ElectGripper(std::vector<Member> const& members, InPlace const& inPlace)
{
    return Lowest(
               members, [&inPlace](Member const& member)
               { return CanGrip(member.player) && GripReadyIn(member.player) && inPlace(member.player); },
               [](Member const& member)
               { return std::pair(HasIceDuty(member.player), member->GetGUID().GetRawValue()); })
        .player;
}

bool HoldsDirectly(uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && (info->HasAura(SPELL_AURA_MOD_ROOT) || info->HasAura(SPELL_AURA_MOD_STUN) ||
                    info->HasAura(SPELL_AURA_MOD_FEAR) || info->HasAura(SPELL_AURA_MOD_CONFUSE) ||
                    info->HasEffect(SPELL_EFFECT_CHARGE) || info->HasEffect(SPELL_EFFECT_KNOCK_BACK));
}

bool TauntsOrThreatens(SpellInfo const* info)
{
    return info->HasAura(SPELL_AURA_MOD_TAUNT) || info->HasEffect(SPELL_EFFECT_ATTACK_ME) ||
           info->HasEffect(SPELL_EFFECT_THREAT);
}

std::vector<uint32> AutocastSpells(Pet* pet)
{
    std::vector<uint32> spells;
    for (uint8 pos = 0; pos < pet->GetPetAutoSpellSize(); ++pos)
        spells.push_back(pet->GetPetAutoSpellOnPos(pos));

    return spells;
}

std::optional<bool> StillWalking(ChampionsWalk& walk, Player* bot, Position const& stand)
{
    if (bot->GetExactDist2d(&stand) <= GRIP_ARRIVE)
    {
        walk.Stop();
        return std::nullopt;
    }

    if (walk.HeadsFor(stand, GRIP_SAME_STAND))
        return true;

    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (last.priority != MovementPriority::MOVEMENT_FORCED &&
        stand.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) >= GRIP_SAME_STAND)
        last.clear();

    return walk.WalkTo(stand);
}
}

void UpdateGrip(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                std::vector<Unit*> const& champions, Unit* killTarget, uint32 now)
{
    GripDuty& duty = state.grip;
    std::optional<Position> const centre = PackCentre(bot);
    Unit* target = centre && killTarget && !ChainTarget(bot) && !MidJump(killTarget) &&
                           ChampionIs(bot, killTarget, &Champion::pulled) && GripLands(killTarget) &&
                           WantsPull(killTarget, champions, *centre)
                       ? killTarget
                       : nullptr;

    ObjectGuid const heldBy = duty.dk;
    ObjectGuid const heldOn = duty.target;
    if (!heldBy.IsEmpty())
    {
        Member const* holder = FindMember(members, heldBy);
        Player* dk = holder ? holder->player : nullptr;
        if (dk && target && target->GetGUID() == heldOn && InControl(dk) && GripReadyIn(dk) &&
            getMSTimeDiff(duty.sinceMs, now) < GRIP_DUTY_MS &&
            (duty.fromHere ? GripsFromHere(dk, target, *centre)
                           : target->GetExactDist2d(&duty.stand) <= GRIP_KEEP_RANGE))
        {
            if (duty.fromHere)
                duty.stand = dk->GetPosition();

            return;
        }

        duty = GripDuty();
    }

    std::optional<Position> stand;
    Player* dk = nullptr;
    if (target)
        dk = ElectGripper(members, [&](Player* player) { return GripsFromHere(player, target, *centre); });

    bool const fromHere = dk;
    if (target && !dk)
        if (stand = GripStand(target, *centre); stand)
            dk = ElectGripper(members,
                              [target](Player* player) { return player->GetExactDist2d(target) <= GRIP_ELECT_REACH; });

    if (!heldBy.IsEmpty() && (!dk || dk->GetGUID() != heldBy || target->GetGUID() != heldOn))
        state.grips.erase(heldBy);

    if (!dk)
        return;

    duty = {dk->GetGUID(), target->GetGUID(), fromHere ? dk->GetPosition() : *stand, now, fromHere};
    state.grips.Set(duty.dk, duty.target);
}

void UpdateGuard(FactionChampionsDefenceState& state, Player* bot, std::vector<Unit*> const& champions)
{
    state.guarded = ChainGuards(bot);
    if (!state.grip.dk.IsEmpty())
        state.guarded.push_back(state.grip.target);

    for (Unit* champion : champions)
        if (MidJump(champion))
            state.guarded.push_back(champion->GetGUID());
}

std::optional<Position> GripStand(Unit* target, Position const& packCentre)
{
    std::optional<Position> stand;
    for (uint32 bearing = 0; bearing < GRIP_BEARINGS; ++bearing)
    {
        Position const spot = RingSpot(target, GRIP_STAND_DIST, bearing);
        if (ARENA_CENTER.GetExactDist2d(spot) <= ARENA_FLOOR_RADIUS &&
            (!stand || packCentre.GetExactDist2d(spot) > packCentre.GetExactDist2d(*stand)))
            stand = spot;
    }

    return stand;
}

GripOrder DeathGripOrder(Player* bot)
{
    FactionChampionsDefenceState const* state = bot->getClass() == CLASS_DEATH_KNIGHT ? DefenceOf(bot) : nullptr;
    if (!state || state->grip.dk != bot->GetGUID())
        return {};

    return {AliveCreature(bot, state->grip.target), state->grip.stand};
}

bool GripPending(Player* bot)
{
    FactionChampionsDefenceState const* state = DefenceOf(bot);
    Unit* killTarget = state ? KillTarget(bot) : nullptr;
    return killTarget && !state->grip.dk.IsEmpty() && state->grip.target == killTarget->GetGUID() &&
           !ChampionIs(bot, killTarget, &Champion::pulled);
}

bool GripHeld(Player* bot) { return DeathGripOrder(bot) || HasChainLink(bot); }

bool WalkToDeathGrip(ChampionsWalk& walk, Player* bot)
{
    GripOrder const grip = DeathGripOrder(bot);
    if (!grip)
        return walk.Stop();

    if (std::optional<bool> const walked = StillWalking(walk, bot, grip.stand))
        return *walked;

    return AiOf(bot)->CastSpell("death grip", grip.target);
}

bool WalkToChainGrip(ChampionsWalk& walk, Player* bot)
{
    GripOrder const grip = ChainGripOrder(bot);
    if (!grip)
        return walk.Stop();

    if (std::optional<bool> const walked = StillWalking(walk, bot, grip.stand))
        return *walked;

    if (grip.walkOnly || !AiOf(bot)->CastSpell("death grip", grip.target))
        return false;

    TrackChainGrip(bot, grip.target);
    return true;
}

bool SpellHolds(uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info)
        return false;

    if (HoldsDirectly(spellId) || std::ranges::any_of(info->Effects, [](SpellEffectInfo const& effect)
                                                      { return HoldsDirectly(effect.TriggerSpell); }))
        return true;

    for (int32 key : {static_cast<int32>(spellId), static_cast<int32>(spellId) + SPELL_LINK_HIT})
        if (std::vector<int32> const* linked = sSpellMgr->GetSpellLinked(key))
            if (std::ranges::any_of(*linked, [](int32 next) { return next > 0 && HoldsDirectly(next); }))
                return true;

    return false;
}

std::optional<std::pair<uint32, bool>> PetAutocastSwitch(Player* bot)
{
    Pet* pet = bot->GetPet();
    FactionChampionsDefenceState const* state = pet && pet->IsAlive() ? DefenceOf(bot) : nullptr;
    std::vector<uint32>* held = state ? PetHoldsOf(bot) : nullptr;
    if (!held)
        return std::nullopt;

    std::vector<uint32> const autocast = AutocastSpells(pet);
    std::erase_if(*held, [&](uint32 spellId)
                  { return !pet->HasSpell(spellId) || std::ranges::find(autocast, spellId) != autocast.end(); });

    Map* map = bot->FindMap();
    bool const heroic = map && map->IsHeroic();
    bool const guard = !state->guarded.empty();
    for (uint32 spellId : autocast)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info)
            continue;

        if (heroic && TauntsOrThreatens(info))
            return std::pair(spellId, false);

        if (guard && SpellHolds(spellId))
        {
            held->push_back(spellId);
            return std::pair(spellId, false);
        }
    }

    return guard || held->empty() ? std::nullopt : std::optional(std::pair(held->front(), true));
}

bool TogglePetAutocast(Player* bot)
{
    auto const change = PetAutocastSwitch(bot);
    SpellInfo const* info = change ? sSpellMgr->GetSpellInfo(change->first) : nullptr;
    if (info)
        bot->GetPet()->ToggleAutocast(info, change->second);

    return false;
}
}
