/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperKite.h"

#include <algorithm>
#include <iterator>
#include <tuple>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_KITE_MARGIN = 6.0f;
constexpr float LDW_KITE_HOP = 12.0f;
constexpr float LDW_KITE_SWEEP = 20.0f;
constexpr float LDW_KITE_OPEN = 45.0f;
constexpr float LDW_PLATFORM_EDGE_X = -625.0f;
constexpr float LDW_PLATFORM_SOUTH_Y = 2198.0f;
constexpr float LDW_PLATFORM_NORTH_Y = 2225.0f;
constexpr uint32 LDW_SNARE_UPDATE_MS = 200;
constexpr uint32 LDW_SNARE_TIMEOUT_MS = 2000;
constexpr int32 LDW_SNARE_LEAD_MS = 1000;

using IcecrownHelpers::PlayerOf;

struct LdwSnareSpell
{
    uint8 cls;
    char const* name;
};

constexpr LdwSnareSpell LDW_SNARE_SPELLS[] = {{CLASS_HUNTER, "concussive shot"},
                                              {CLASS_WARLOCK, "curse of exhaustion"},
                                              {CLASS_SHAMAN, "frost shock"},
                                              {CLASS_PRIEST, "mind flay"},
                                              {CLASS_MAGE, "frostbolt"}};

bool ChasesKiter(Creature* add)
{
    return add && add->IsAlive() && add->GetEntry() == NPC_LDW_DEFORMED_FANATIC && HeldByTank(add);
}

bool Snared(Creature* add)
{
    for (AuraEffect const* slow : add->GetAuraEffectsByType(SPELL_AURA_MOD_DECREASE_SPEED))
    {
        int32 const left = slow->GetBase()->GetDuration();
        if (left < 0 || left > LDW_SNARE_LEAD_MS)
            return true;
    }

    return false;
}

char const* ReadySnare(Player* member, Creature* add, size_t* order = nullptr)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    for (size_t i = 0; i < std::size(LDW_SNARE_SPELLS); ++i)
    {
        LdwSnareSpell const& snare = LDW_SNARE_SPELLS[i];
        if (snare.cls != member->getClass())
            continue;

        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", snare.name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || add->IsImmunedToSpell(info))
            continue;

        float const range = member->GetSpellMaxRangeForTarget(add, info);
        if (member->IsWithinCombatRange(add, range) && member->IsWithinLOSInMap(add) &&
            memberAI->CanCastSpell(spellId, add))
        {
            if (order)
                *order = i;
            return snare.name;
        }
    }

    return nullptr;
}

bool SnareDutyOn(LdwState const& state, ObjectGuid add)
{
    return std::any_of(state.snareDuty.begin(), state.snareDuty.end(),
                       [add](auto const& duty) { return duty.second == add; });
}

bool SnareBusy(Player* member, LdwState const& state)
{
    ObjectGuid const guid = member->GetGUID();
    return state.snareDuty.count(guid) || state.kickDuty.count(guid) || state.ccDuty.count(guid) ||
           state.purgeDuty.count(guid) || state.mdDuty.count(guid) || state.mdSide.count(guid) ||
           state.salvationDuty.count(guid) || state.stunDuty.count(guid) || state.freeDuty.count(guid);
}

bool Deforming(Creature* add)
{
    return add->GetEntry() == NPC_LDW_CULT_FANATIC &&
           add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_DARK_TRANSFORMATION, add));
}

bool OnPlatform(float x, float y)
{
    return x <= LDW_PLATFORM_EDGE_X && y >= LDW_PLATFORM_SOUTH_Y && y <= LDW_PLATFORM_NORTH_Y;
}
}

bool LdwIsDeformed(Creature* add) { return add->GetEntry() == NPC_LDW_DEFORMED_FANATIC || Deforming(add); }

bool LdwDeformedOnNonTank(Creature* add)
{
    Unit* victim = add->GetVictim();
    return LdwIsDeformed(add) && victim && victim->IsPlayer() && !IsTankPlayer(victim->ToPlayer());
}

float LdwDeformedTrigger(Creature* add, Player* member)
{
    return add->GetMeleeRange(member) + (add->GetVictim() == member ? LDW_KITE_HOP : LDW_KITE_MARGIN);
}

Creature* LdwDeformedOn(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || IsDominated(bot))
        return nullptr;

    Creature* boss = LdwBoss(botAI);
    LdwState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state || (boss->GetVictim() == bot && !boss->HasAura(SPELL_LDW_MANA_BARRIER)))
        return nullptr;

    for (ObjectGuid const& guid : state->adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (add && add->IsAlive() && add->GetVictim() == bot && LdwIsDeformed(add))
            return add;
    }

    return nullptr;
}

bool LdwKitesDeformed(PlayerbotAI* botAI)
{
    bool const kiting = LdwDeformedOn(botAI) != nullptr;
    RaidObs::NoteDerived(botAI->GetBot(), "ldw.kite", kiting ? "1" : "0");
    return kiting;
}

bool LdwKiteDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsTankPlayer(bot))
        return false;

    Creature* add = LdwDeformedOn(botAI);
    RaidObs::NoteDerived(bot, "ldw.kite", add ? "1" : "0");
    return add && bot->GetExactDist2d(add) <= add->GetMeleeRange(bot) + LDW_KITE_MARGIN;
}

std::optional<uint32> LdwKiteLeadMs(PlayerbotAI* botAI)
{
    Creature* add = LdwDeformedOn(botAI);
    if (!add)
        return std::nullopt;

    Player* bot = botAI->GetBot();
    float const gap = std::max(0.0f, bot->GetExactDist2d(add) - add->GetMeleeRange(bot) - LDW_KITE_MARGIN);
    float const speed = add->GetSpeed(MOVE_RUN);
    return speed > 0.0f ? static_cast<uint32>(gap / speed * IN_MILLISECONDS) : 0;
}

Position FindLdwKiteSpot(PlayerbotAI* botAI)
{
    Creature* add = LdwDeformedOn(botAI);
    Creature* boss = LdwBoss(botAI);
    if (!add || !boss)
        return Position();

    Player* bot = botAI->GetBot();
    float const reach = add->GetMeleeRange(bot);
    std::vector<EncounterHelpers::HazardCircle> circles{{add->GetPosition(), reach + LDW_KITE_HOP}};
    std::vector<LdwHazard> const hazards = LdwHazardsFor(botAI);
    for (LdwHazard const& hazard : hazards)
        circles.push_back({hazard.pos, hazard.clear});

    Position const from = bot->GetPosition();
    EncounterHelpers::HazardCircle const contact{add->GetPosition(),
                                                 std::min(reach, std::max(0.0f, add->GetExactDist2d(from) - 0.5f))};
    auto accept = [&from, &contact](float x, float y)
    {
        Position const to(x, y, from.GetPositionZ());
        return to.GetExactDist2d(ICC_LDW_HOME) <= LDW_ROOM_RADIUS &&
               to.GetExactDist2d(LDW_ROOM_CENTER) <= LDW_KITE_OPEN && !OnPlatform(x, y) &&
               !EncounterHelpers::SegmentCrossesCircle(from, to, contact);
    };

    Position prefer = from;
    LdwTankJob const job = LdwJobOf(bot, boss, BotTanks(bot));
    if (job == LdwTankJob::Low || job == LdwTankJob::High)
        prefer = LDW_KITE_ANCHORS[job == LdwTankJob::High ? 1 : 0];
    else if (job == LdwTankJob::Spare)
        prefer = from.GetExactDist2d(LDW_KITE_ANCHORS[0]) <= from.GetExactDist2d(LDW_KITE_ANCHORS[1])
                     ? LDW_KITE_ANCHORS[0]
                     : LDW_KITE_ANCHORS[1];

    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, circles, LDW_KITE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f, &prefer, accept);
    if (!LdwIsEmpty(spot))
        return spot;

    return FindLdwChaserEscape(bot, add, reach, reach + LDW_KITE_HOP, hazards);
}

void LdwUpdateSnares(PlayerbotAI* botAI, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.snareUpdatedMs && getMSTimeDiff(state.snareUpdatedMs, now) < LDW_SNARE_UPDATE_MS)
        return;
    state.snareUpdatedMs = now;

    Player* bot = botAI->GetBot();
    std::vector<ObjectGuid> done;
    std::vector<ObjectGuid> timedOut;
    for (auto const& [holderGuid, addGuid] : state.snareDuty)
    {
        Player* holder = PlayerOf(bot, holderGuid);
        Creature* add = ObjectAccessor::GetCreature(*bot, addGuid);
        auto const since = state.snareSince.find(holderGuid);
        bool const stale = since == state.snareSince.end() || getMSTimeDiff(since->second, now) > LDW_SNARE_TIMEOUT_MS;
        if (!holder || !holder->IsAlive() || IsDominated(holder) || !ChasesKiter(add) || Snared(add) || stale ||
            LdwShadeLeadMs(holder, state).has_value())
            done.push_back(holderGuid);
        if (stale)
            timedOut.push_back(holderGuid);
    }

    for (ObjectGuid const& holder : done)
    {
        state.snareDuty.erase(holder);
        state.snareSince.erase(holder);
    }

    std::vector<Player*> const members = MembersOnMap(bot);
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!ChasesKiter(add) || Snared(add) || SnareDutyOn(state, guid))
            continue;

        Player* best = nullptr;
        std::tuple<size_t, float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || IsDominated(member) || !PlayerbotAI::IsRanged(member) ||
                PlayerbotAI::IsHeal(member) || IsTankPlayer(member) || SnareBusy(member, state) ||
                std::find(timedOut.begin(), timedOut.end(), member->GetGUID()) != timedOut.end() ||
                LdwShadeLeadMs(member, state).has_value() || LdwCappedOnAdd(member, add, false))
                continue;

            size_t order = 0;
            if (!ReadySnare(member, add, &order))
                continue;

            auto const key = std::make_tuple(order, member->GetExactDist2d(add), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
        {
            state.snareDuty[best->GetGUID()] = guid;
            state.snareSince[best->GetGUID()] = now;
        }
    }
}

Creature* LdwSnareDuty(PlayerbotAI* botAI, char const*& spell)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->snareDuty.find(bot->GetGUID());
    if (duty == state->snareDuty.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, duty->second);
    if (!ChasesKiter(add) || Snared(add))
        return nullptr;

    spell = ReadySnare(bot, add);
    return spell ? add : nullptr;
}
}
