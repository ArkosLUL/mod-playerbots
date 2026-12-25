/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FreyaTargets.h"

#include <algorithm>

#include "FreyaBurn.h"
#include "FreyaHazards.h"
#include "FreyaKite.h"
#include "FreyaLashers.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "StringFormat.h"
#include "Timer.h"

namespace UldFreya
{
namespace
{
constexpr float ULDUAR_FREYA_TRIO_HARD_FLOOR_PCT = 10.0f;
constexpr uint32 ULDUAR_FREYA_GIFT_SHARE = 5;
constexpr uint32 ULDUAR_FREYA_GIFT_SHARE_MS = 5000;
constexpr float ULDUAR_FREYA_SNAPLASHER_THREAT_SHED_PCT = 80.0f;
constexpr float ULDUAR_FREYA_SNAPLASHER_THREAT_RETURN_PCT = 60.0f;
constexpr uint32 ULDUAR_FREYA_SNAPLASHER_TANK_LEAD_MS = 5000;
constexpr float LASHER_SWITCH_MARGIN = 10.0f;

Unit* TrioAssignment(Player* bot)
{
    FreyaWave const& wave = WaveOf(bot);
    std::vector<Unit*> candidates = wave.Trio();
    std::erase_if(candidates, [&wave](Unit* member) { return TrioSuppressed(wave, member); });
    if (candidates.empty())
        candidates = wave.Trio();

    if (candidates.empty())
        return nullptr;

    std::vector<uint32> assigned(candidates.size(), 0);
    for (Player* member : Raiders(bot))
    {
        if (!member->IsAlive() || !PlayerbotAI::IsDps(member))
            continue;

        std::size_t pick = 0;
        for (std::size_t i = 1; i < candidates.size(); ++i)
            if (float(candidates[i]->GetHealth()) / float(assigned[i] + 1) >
                float(candidates[pick]->GetHealth()) / float(assigned[pick] + 1))
                pick = i;

        ++assigned[pick];
        if (member == bot)
            return candidates[pick];
    }

    return nullptr;
}

bool BackLine(Player* player)
{
    return !PlayerbotAI::IsTank(player) && (PlayerbotAI::IsRangedDps(player) || PlayerbotAI::IsHeal(player));
}

Unit* LowLasherOnPlayer(Player* bot, bool backLineOnly)
{
    std::vector<Unit*> low = Lashers(bot);
    std::erase_if(low,
                  [&](Unit* lasher)
                  {
                      Player* victim = HeldBy(lasher);
                      return lasher->GetHealthPct() >= ULDUAR_FREYA_LASHER_BAIL_PCT || !victim ||
                             bot->GetExactDist2d(lasher) > sPlayerbotAIConfig.SpellDistance ||
                             (backLineOnly && !BackLine(victim));
                  });
    return WeakestLasher(low);
}

Unit* LowLasherChasing(Player* bot)
{
    std::vector<Unit*> chasing = Lashers(bot);
    std::erase_if(chasing, [bot](Unit* lasher) { return !ChasedByLow(bot, lasher); });
    return WeakestLasher(chasing);
}

bool LasherTail(Player* bot)
{
    uint64 summed = 0;
    uint32 oneLasher = 0;
    for (Unit* lasher : Lashers(bot))
    {
        summed += lasher->GetHealth();
        oneLasher = std::max(oneLasher, lasher->GetMaxHealth());
    }
    return summed < oneLasher;
}

Unit* LasherToTake(Player* bot)
{
    Unit* current = CurrentTargetOf(bot);
    if (!ViewOf(bot).rangedDps)
        return LocalLasher(bot, current, ULDUAR_FREYA_MELEE_LASHER_RANGE);

    Unit* lasher = LowLasherOnPlayer(bot, false);
    if (!lasher)
        lasher = RangedLasherAim(bot);

    return lasher && bot->GetExactDist2d(lasher) <= sPlayerbotAIConfig.SpellDistance
               ? lasher
               : LocalLasher(bot, current, sPlayerbotAIConfig.SpellDistance);
}

bool FillsGift(Player* bot, Unit* gift)
{
    if (!ViewOf(bot).dps)
        return false;

    float const ownDistance = bot->GetExactDist2d(gift);
    uint32 takers = 0;
    for (Player* member : LivingRaiders(bot))
    {
        if (member == bot)
            continue;

        float const distance = member->GetExactDist2d(gift);
        if (PlayerbotAI::IsRangedDps(member) ||
            (AiOf(member) && PlayerbotAI::IsDps(member) &&
             (distance < ownDistance || (distance == ownDistance && member->GetGUID() < bot->GetGUID()))))
            ++takers;
    }
    return takers < ULDUAR_FREYA_GIFT_SHARE;
}

uint32 RangedDpsRank(Player* bot)
{
    return std::ranges::count_if(LivingRaiders(bot),
                                 [bot](Player* member)
                                 {
                                     return AiOf(member) && PlayerbotAI::IsRangedDps(member) &&
                                            member->GetGUID() < bot->GetGUID();
                                 });
}

bool TakesGift(Player* bot)
{
    FreyaScan& memory = MemoryOf(bot);
    Unit* gift = WaveOf(bot).gift;
    if (!gift)
    {
        memory.seenGift.Clear();
        return false;
    }

    if (!ViewOf(bot).rangedDps)
    {
        if (memory.filledGift != gift->GetGUID() && FillsGift(bot, gift))
            memory.filledGift = gift->GetGUID();

        return memory.filledGift == gift->GetGUID();
    }

    if (Lashers(bot).empty())
        return true;

    if (memory.seenGift != gift->GetGUID())
    {
        memory.seenGift = gift->GetGUID();
        memory.giftSeenMs = getMSTime();
    }

    return GetMSTimeDiffToNow(memory.giftSeenMs) >= ULDUAR_FREYA_GIFT_SHARE_MS ||
           RangedDpsRank(bot) < ULDUAR_FREYA_GIFT_SHARE;
}

void CutWalkAwayFrom(Player* bot, Unit* gift)
{
    FreyaScan& memory = MemoryOf(bot);
    if (memory.walkCutGift == gift->GetGUID())
        return;

    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!last.msTime || last.priority > MovementPriority::MOVEMENT_COMBAT || !bot->isMoving())
        return;

    float const from = bot->GetExactDist2d(gift);
    float const to = gift->GetExactDist2d(last.lastMoveShort);
    if (to <= from)
        return;

    memory.walkCutGift = gift->GetGUID();
    bot->GetMotionMaster()->Clear();
    bot->StopMoving();
    last.clear();

    NoteDerived(bot, "freya.giftcut", Acore::StringFormat("{:.0f} of {:.0f} yd", from, to));
}

bool ShedsThreat(Player* bot, Unit* snaplasher, FreyaScan const& memory)
{
    if (GetMSTimeDiffToNow(memory.snaplasherSeenMs) < ULDUAR_FREYA_SNAPLASHER_TANK_LEAD_MS)
        return true;

    Player* addTank = EncounterHelpers::GetGroupAssistTank(bot, 0);
    float const tankThreat = addTank ? snaplasher->GetThreatMgr().GetThreat(addTank) : 0.0f;
    return tankThreat > 0.0f && snaplasher->GetThreatMgr().GetThreat(bot) * 100.0f / tankThreat >=
                                    (memory.snaplasherShed ? ULDUAR_FREYA_SNAPLASHER_THREAT_RETURN_PCT
                                                           : ULDUAR_FREYA_SNAPLASHER_THREAT_SHED_PCT);
}

Unit* OffSnaplasher(Player* bot, Unit* assigned)
{
    FreyaScan& memory = MemoryOf(bot);
    FreyaWave const& wave = WaveOf(bot);
    ObjectGuid const seen = wave.snaplasher ? wave.snaplasher->GetGUID() : ObjectGuid::Empty;
    if (memory.seenSnaplasher != seen)
    {
        memory.seenSnaplasher = seen;
        memory.snaplasherSeenMs = getMSTime();
        memory.snaplasherShed = false;
    }

    if (!assigned || assigned != wave.snaplasher)
        return assigned;

    Unit* sibling = Lowest(
        wave.Trio(), [&](Unit* member) { return member != assigned && !TrioSuppressed(wave, member); },
        [](Unit* member) { return -int64(member->GetHealth()); });
    if (ViewOf(bot).melee && KitedSnaplasher(bot) == assigned)
        return sibling;

    if (!sibling)
        return assigned;

    memory.snaplasherShed = ShedsThreat(bot, assigned, memory);
    return memory.snaplasherShed ? sibling : assigned;
}

Unit* PriorityTarget(Player* bot)
{
    FreyaView const& view = ViewOf(bot);
    FreyaWave const& wave = WaveOf(bot);
    bool const locked = wave.TrioLocked();
    std::vector<Unit*> order;
    if (!view.rangedDps)
        order.push_back(LowLasherChasing(bot));

    if (TakesGift(bot) && !wave.TrioReleased())
    {
        if (view.rangedDps && !locked)
            order.push_back(LowLasherOnPlayer(bot, true));

        order.push_back(wave.gift);
    }

    if (!locked && !TakesFreyaInBurn(bot))
        order.push_back(wave.conservator);

    if (view.rangedDps && !locked && !wave.Trio().empty() && LasherTail(bot))
        order.push_back(LasherToTake(bot));

    order.push_back(OffSnaplasher(bot, TrioAssignment(bot)));
    order.push_back(locked ? wave.conservator : LasherToTake(bot));
    order.push_back(view.freya);
    return *std::ranges::find_if(order, [](Unit* unit) { return unit != nullptr; });
}
}

bool TrioSuppressed(FreyaWave const& wave, Unit* target)
{
    std::vector<Unit*> const living = wave.Trio();
    return living.size() == 3 && std::ranges::count(living, target) &&
           target->GetHealthPct() <= ULDUAR_FREYA_TRIO_HARD_FLOOR_PCT &&
           std::ranges::any_of(living,
                               [target](Unit* member)
                               {
                                   return member != target &&
                                          member->GetHealthPct() > ULDUAR_FREYA_TRIO_FLOOR_RELEASE_PCT;
                               });
}

Unit* LocalLasher(Player* bot, Unit* current, float range)
{
    bool const keeps = current && current->IsAlive() && current->GetEntry() == NPC_DETONATING_LASHER &&
                       bot->GetExactDist2d(current) <= range;
    Unit* selected = keeps ? current : nullptr;
    for (Unit* lasher : Lashers(bot))
    {
        float const distance = bot->GetExactDist2d(lasher);
        if (distance <= range && (!selected || distance + LASHER_SWITCH_MARGIN < bot->GetExactDist2d(selected)))
            selected = lasher;
    }
    return selected;
}

bool PicksTargets(Player* bot) { return ViewOf(bot).freya && ViewOf(bot).dps; }

bool AttackPriority(RaidTankAction& act, Player* bot)
{
    Unit* target = PicksTargets(bot) ? PriorityTarget(bot) : nullptr;
    if (!target)
        return false;

    if (target->GetEntry() == NPC_EONARS_GIFT)
        CutWalkAwayFrom(bot, target);

    EncounterHelpers::CommandPetAttack(AiOf(bot), target);
    bool const swings = !ViewOf(bot).melee || bot->HasUnitState(UNIT_STATE_MELEE_ATTACKING);
    return (CurrentTargetOf(bot) != target || !swings) && act.Attack(target);
}
}
