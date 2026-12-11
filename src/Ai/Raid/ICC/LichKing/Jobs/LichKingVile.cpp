/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingVile.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "LichKingDefile.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "RaidTankDefensive.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float SOAK_OFFSET = 10.0f;
constexpr float SOAK_REACH = 8.0f;
constexpr float SOAK_LOW = 5.0f;
constexpr float TRAP_DROP = 2.0f;
constexpr uint32 VILE_WAVE_MIN_MS = 2000;
constexpr uint32 LATE_SPELL_VILE_SPIRITS = 70498;
constexpr uint32 LATE_SPELL_DIVINE_SHIELD = 642;
constexpr uint32 LATE_SPELL_FORBEARANCE = 25771;
constexpr uint32 LATE_SPELL_DISPERSION = 47585;
constexpr uint32 LATE_SPELL_CLOAK = 31224;
constexpr uint32 LATE_SPELL_ICE_BLOCK = 45438;
constexpr uint32 LATE_SPELL_HYPOTHERMIA = 41425;
constexpr float SACRIFICE_REACH = 12.0f;
constexpr float SACRIFICE_MIN_PCT = 50.0f;

Position SideSpot(uint8 side)
{
    return PointAt(Position(LK_CENTER.GetPositionX(), LK_CENTER.GetPositionY(), FloorZ()), SideDeg(side), SIDE_R);
}

uint32 ImmunityReady(Player* member)
{
    auto const ready = [member](uint32 spellId)
    { return member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId); };
    if (ready(LATE_SPELL_DIVINE_SHIELD) && !member->HasAura(LATE_SPELL_FORBEARANCE))
        return LATE_SPELL_DIVINE_SHIELD;

    if (ready(LATE_SPELL_DISPERSION))
        return LATE_SPELL_DISPERSION;

    if (ready(LATE_SPELL_CLOAK))
        return LATE_SPELL_CLOAK;

    if (ready(LATE_SPELL_ICE_BLOCK) && !member->HasAura(LATE_SPELL_HYPOTHERMIA))
        return LATE_SPELL_ICE_BLOCK;

    return 0;
}

bool Guarded(Player* bot)
{
    return bot->HasAura(LATE_SPELL_DIVINE_SHIELD) || bot->HasAura(LATE_SPELL_DISPERSION) ||
           bot->HasAura(LATE_SPELL_CLOAK) || bot->HasAura(LATE_SPELL_ICE_BLOCK) ||
           (IsLkTankPlayer(bot) && RunningTankDefensive(bot, false, 0) != nullptr);
}

uint32 GuardSpell(PlayerbotAI* botAI, Player* bot)
{
    if (uint32 const immunity = ImmunityReady(bot))
        return immunity;

    return IsLkTankPlayer(bot) ? NextTankDefensive(botAI, bot, nullptr, false) : 0;
}

bool FrostTrapReady(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->getClass() != CLASS_HUNTER)
        return false;

    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "frost trap")->Get();
    return spellId && !member->GetSpellHistory()->HasCooldown(spellId);
}

ObjectGuid ElectSoaker(LateState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    bool bestHealer = false;
    for (Player* member : members)
    {
        if (!IsLkDutyBot(member) || !member->IsAlive() || !OnPlatform(member) || member->GetGUID() == st.holder ||
            !ImmunityReady(member))
            continue;

        bool const healer = IsLkHealer(member);
        if (!best || (healer != bestHealer ? !healer : member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestHealer = healer;
        }
    }

    return best ? best->GetGUID() : st.freeTank;
}

uint32 SacrificeReady(Player* member)
{
    PlayerbotAI* ai = member->getClass() == CLASS_PALADIN ? GET_PLAYERBOT_AI(member) : nullptr;
    uint32 const spellId = ai ? RaidCoverSpellId(ai, RaidCover::DivineSacrifice) : 0;
    return spellId && KnownReady(member, spellId) && member->GetHealthPct() >= SACRIFICE_MIN_PCT ? spellId : 0;
}

bool SpiritAtRaid(LateState const& st)
{
    return std::any_of(st.viles.begin(), st.viles.end(), [&](LateSpiritInfo const& vile)
                       { return vile.woken && vile.pos.GetExactDist2d(st.stackCentre) <= SACRIFICE_REACH; });
}

ObjectGuid ElectSacrificer(LateState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    bool bestGuardian = false;
    for (Player* member : members)
    {
        if (!IsLkDutyBot(member) || !member->IsAlive() || !OnPlatform(member) || member->GetGUID() == st.soaker ||
            UnableToAct(member) || !SacrificeReady(member))
            continue;

        bool const guardian = RaidHasDivineGuardian(member);
        if (!best || (guardian != bestGuardian ? guardian : member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestGuardian = guardian;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

ObjectGuid ElectTrapper(LateState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->IsAlive() && OnPlatform(member) && member->GetGUID() != st.soaker &&
            FrostTrapReady(member) && (!best || member->GetGUID() < best->GetGUID()))
            best = member;

    return best ? best->GetGUID() : ObjectGuid::Empty;
}
}

void UpdateVileWave(LateState& st, Player* bot, std::vector<Player*> const& members, IccLichKingPhaseId phase,
                    uint32 now)
{
    if (!st.wave)
        return;

    if (getMSTimeDiff(st.waveMs, now) > VILE_WAVE_MIN_MS && st.viles.empty())
    {
        st.wave = false;
        st.soaker.Clear();
        st.trapper.Clear();
        st.sacrificer.Clear();
        st.soakValid = false;
        return;
    }

    if (phase != IccLichKingPhaseId::Three || !st.stackValid)
    {
        st.soakValid = false;
        return;
    }

    Position const old = SideSpot(st.oldSide);
    float const dx = old.GetPositionX() - st.stackCentre.GetPositionX();
    float const dy = old.GetPositionY() - st.stackCentre.GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    st.soakValid = false;
    if (length > 0.1f)
    {
        st.soakSpot = Position(st.stackCentre.GetPositionX() + dx / length * SOAK_OFFSET,
                               st.stackCentre.GetPositionY() + dy / length * SOAK_OFFSET, FloorZ());
        st.trapSpot = Position((st.stackCentre.GetPositionX() + st.soakSpot.GetPositionX()) / 2.0f,
                               (st.stackCentre.GetPositionY() + st.soakSpot.GetPositionY()) / 2.0f, FloorZ());
        st.soakValid = PlatformAccepts(bot, st.soakSpot) && !PuddleFouls(st, st.soakSpot);
    }

    Player* soaker = PlayerOf(bot, st.soaker);
    if (!soaker || !OnPlatform(soaker))
        st.soaker = ElectSoaker(st, members);

    Player* trapper = PlayerOf(bot, st.trapper);
    if (!st.trapDropped && (!trapper || !OnPlatform(trapper) || !FrostTrapReady(trapper)))
        st.trapper = ElectTrapper(st, members);

    Player* sacrificer = PlayerOf(bot, st.sacrificer);
    if (!st.sacrificed && (!sacrificer || !SacrificeReady(sacrificer)) && SpiritAtRaid(st))
        st.sacrificer = ElectSacrificer(st, members);
}

uint32 GetLkVileSacrifice(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->sacrificed || st->sacrificer != bot->GetGUID() || UnableToAct(bot))
        return 0;

    return SacrificeReady(bot);
}

void DetectVileCast(LateState& st, Creature* boss, IccLichKingPhaseId phase, uint32 now)
{
    bool const casting = boss->FindCurrentSpellBySpellId(LATE_SPELL_VILE_SPIRITS) != nullptr;
    if (casting && !st.vileCasting && phase == IccLichKingPhaseId::Three && st.side.Get())
    {
        st.oldSide = st.side.Get();
        st.side = st.side.Get() == SIDE_EAST ? SIDE_WEST : SIDE_EAST;
        st.wave = true;
        st.waveMs = now;
        st.soaker.Clear();
        st.trapper.Clear();
        st.trapDropped = false;
        st.sacrificer.Clear();
        st.sacrificed = false;
        st.soakValid = false;
        st.platformDutiesRan = false;
    }

    st.vileCasting = casting;
}

bool VileWalk(LateState const& st, LateBot& bs, PlayerbotAI* botAI, LateWalkKind& kind, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!st.wave)
        return false;

    if (bot->GetGUID() == st.soaker)
    {
        LateSpiritInfo const* into = nullptr;
        float best = 0.0f;
        for (LateSpiritInfo const& vile : st.viles)
        {
            if (!vile.woken || vile.pos.GetPositionZ() - FloorZ() > SOAK_LOW)
                continue;

            float const distance = bot->GetExactDist2d(vile.pos);
            if (distance <= SOAK_REACH && (!into || distance < best))
            {
                into = &vile;
                best = distance;
            }
        }

        if (into && !Guarded(bot))
        {
            bs.guard = GuardSpell(botAI, bot);
            if (!bs.guard && !IsLkTankPlayer(bot))
                into = nullptr;
        }

        Position want;
        if (into)
            want = Position(into->pos.GetPositionX(), into->pos.GetPositionY(), FloorZ());
        else if (st.soakValid)
            want = st.soakSpot;
        else
            return false;

        Position step;
        if (!PlanStep(st, bot, want, step))
            return false;

        kind = LateWalkKind::Soak;
        spot = step;
        return true;
    }

    if (bot->GetGUID() != st.trapper || st.trapDropped ||
        std::none_of(st.viles.begin(), st.viles.end(), [](LateSpiritInfo const& vile) { return vile.woken; }))
        return false;

    if (bot->GetExactDist2d(st.trapSpot) <= TRAP_DROP)
        bs.trapDue = FrostTrapReady(bot);

    kind = LateWalkKind::Trap;
    spot = st.trapSpot;
    return true;
}

uint32 GetLkSoakGuard(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs ? bs->guard : 0;
}

bool IsLkTrapDue(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->trapDue && !st->trapDropped;
}
}
