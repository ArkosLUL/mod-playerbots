/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenTanks.h"

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SpellHistory.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccBloodQueen
{
namespace
{
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 OPENING_HOLD_MS = 5500;
constexpr float TRICKS_RANGE = 20.0f;
constexpr uint32 FIRST_VAMPIRE_PLAN_MS = 8000;
constexpr uint32 SPELL_MISDIRECTION = 34477;
constexpr uint32 SPELL_MISDIRECTION_PROC = 35079;

bool OpeningHold(BqlState const& st, Player* bot)
{
    if (!IsDutyBot(bot) || st.mirrorLinked || !st.pullMs || st.phase != IccBqlPhase::Ground ||
        getMSTimeDiff(st.pullMs, getMSTime()) >= OPENING_HOLD_MS)
        return false;

    TankRole const role = RoleOf(st, bot);
    return role != TankRole::Main && role != TankRole::Mirror;
}

int8 MirrorTier(Player* member)
{
    if (!IsDutyBot(member) || IsTankPlayer(member) || !IsRaidDpsBot(member) || IsMindControlled(member))
        return -1;

    if (PlayerbotAI::IsRanged(member))
        return 2;

    switch (member->getClass())
    {
        case CLASS_DEATH_KNIGHT:
        case CLASS_WARRIOR:
        case CLASS_PALADIN:
            return 0;
        default:
            return 1;
    }
}

Player* PickMirror(BqlState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    int8 bestTier = 0;
    for (Player* member : members)
    {
        int8 const tier = MirrorTier(member);
        if (tier < 0)
            continue;

        if (RoleOf(st, member) == TankRole::Mirror)
            return member;

        bool better = !best || tier < bestTier;
        if (!better && tier == bestTier)
            better = member->GetMaxHealth() != best->GetMaxHealth() ? member->GetMaxHealth() > best->GetMaxHealth()
                                                                   : member->GetGUID() < best->GetGUID();

        if (better)
        {
            best = member;
            bestTier = tier;
        }
    }

    return best;
}

bool FirstVampireHunterFits(Player* member)
{
    return member->getClass() == CLASS_HUNTER && IsDutyBot(member) && member->IsAlive() && !IsMindControlled(member) &&
           member->HasSpell(SPELL_MISDIRECTION);
}

uint32 MisdirectionLateMs(Player* hunter, uint32 sincePullMs)
{
    uint32 const left = hunter->GetSpellHistory()->GetRemainingCooldown(SPELL_MISDIRECTION);
    uint32 const untilPlan = sincePullMs < FIRST_VAMPIRE_PLAN_MS ? FIRST_VAMPIRE_PLAN_MS - sincePullMs : 0;
    return left > untilPlan ? left - untilPlan : 0;
}

Player* FirstVampireHunter(BqlState const& st, std::vector<Player*> const& members, uint32 now)
{
    uint32 const sincePull = getMSTimeDiff(st.pullMs, now);
    Player* pick = nullptr;
    uint32 pickLate = 0;
    for (Player* member : members)
    {
        if (!FirstVampireHunterFits(member))
            continue;

        if (member->GetGUID() == st.firstVampireHunter)
            return member;

        uint32 const late = MisdirectionLateMs(member, sincePull);
        if (!pick || late < pickLate || (late == pickLate && member->GetGUID() < pick->GetGUID()))
        {
            pick = member;
            pickLate = late;
        }
    }

    return pick;
}

bool FirstVampireFits(BqlState const& st, Player* member, Player* hunter, Unit* victim)
{
    return member != hunter && member != victim && member->IsAlive() && member->GetGUID() != st.mainTank &&
           !IsTankPlayer(member) && RoleOf(st, member) == TankRole::None && !PlayerbotAI::IsHeal(member) &&
           !IsVampire(member) && !IsMindControlled(member) && !IsCarrier(member);
}
}

Player* PlannedFirstVampire(BqlState const& st, Player* bot)
{
    Player* planned = st.firstVampire.empty() ? nullptr : ObjectAccessor::GetPlayer(*bot, *st.firstVampire.begin());
    return planned && planned->IsAlive() && IccSameInstance(bot, planned) ? planned : nullptr;
}

bool IsFirstVampireMisdirect(BqlState const& st, Player* bot)
{
    return !st.vampireSeen && st.firstVampireHunter == bot->GetGUID() &&
           (bot->HasAura(SPELL_MISDIRECTION) || bot->HasAura(SPELL_MISDIRECTION_PROC));
}

bool FirstVampireTransferDone(BqlState& st, Player* bot)
{
    if (st.vampireSeen || st.firstVampireHunter != bot->GetGUID())
        return false;

    if (bot->HasAura(SPELL_MISDIRECTION_PROC))
        st.firstVampireTransferBy = bot->GetGUID();

    return st.firstVampireTransferBy == bot->GetGUID() && !bot->HasAura(SPELL_MISDIRECTION) &&
           !bot->HasAura(SPELL_MISDIRECTION_PROC);
}

void PlanFirstVampire(BqlState& st, std::vector<Player*> const& members, Creature* queen, uint32 now)
{
    Player* hunter = st.vampireSeen ? nullptr : FirstVampireHunter(st, members, now);
    st.firstVampireHunter = hunter ? hunter->GetGUID() : ObjectGuid::Empty;

    Player* pick = nullptr;
    float pickThreat = 0.0f;
    if (!st.vampireSeen && getMSTimeDiff(st.pullMs, now) >= FIRST_VAMPIRE_PLAN_MS)
    {
        for (Player* member : members)
        {
            if (!FirstVampireFits(st, member, hunter, queen->GetVictim()))
                continue;

            if (st.firstVampire.count(member->GetGUID()))
            {
                pick = member;
                break;
            }

            float const threat = queen->GetThreatMgr().GetThreat(member);
            if (!pick || threat > pickThreat || (threat == pickThreat && member->GetGUID() < pick->GetGUID()))
            {
                pick = member;
                pickThreat = threat;
            }
        }
    }

    std::vector<ObjectGuid> dropped;
    for (ObjectGuid guid : st.firstVampire)
        if (!pick || guid != pick->GetGUID())
            dropped.push_back(guid);

    for (ObjectGuid guid : dropped)
        st.firstVampire.erase(guid);

    if (pick)
        st.firstVampire.insert(pick->GetGUID());
}

void AssignTanks(BqlState& st, Player* bot, std::vector<Player*> const& members)
{
    size_t const tankPlayers = std::count_if(members.begin(), members.end(), &IsTankPlayer);
    std::vector<std::pair<uint8, Player*>> ranked;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        uint8 rank = PlayerbotAI::IsMainTank(member) ? 0 : 10;
        for (uint8 index = 0; rank == 10 && index < 4; ++index)
            if (PlayerbotAI::IsAssistTankOfIndex(member, index, true))
                rank = index + 1;

        ranked.emplace_back(rank, member);
    }

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });

    Player* groupMain = GetGroupMainTank(bot);
    bool const humanMain = groupMain && groupMain->IsAlive() && !IsDutyBot(groupMain) &&
                           IccSameInstance(bot, groupMain) && IsTankPlayer(groupMain);

    std::unordered_map<ObjectGuid, TankRole> roles;
    for (size_t i = 0; i < ranked.size(); ++i)
    {
        size_t const place = humanMain ? i + 1 : i;
        roles[ranked[i].second->GetGUID()] = place == 0   ? TankRole::Main
                                             : place == 1 ? TankRole::Mirror
                                                          : TankRole::Spare;
    }

    st.mainTank = humanMain ? groupMain->GetGUID() : (ranked.empty() ? ObjectGuid::Empty : ranked[0].second->GetGUID());
    if (tankPlayers == 1 && st.mainTank)
        if (Player* mirror = PickMirror(st, members))
            roles[mirror->GetGUID()] = TankRole::Mirror;

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.tank)
        if (!roles.count(entry.first))
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.tank.erase(guid);

    for (auto const& [guid, role] : roles)
        st.tank[guid] = static_cast<uint8>(role);
}

void UpdateMirrorLink(BqlState& st, std::vector<Player*> const& members)
{
    if (st.mirrorLinked)
        return;

    for (Player* member : members)
        if (member->GetGUID() != st.mainTank && (RoleOf(st, member) == TankRole::Mirror || IsTankPlayer(member)) &&
            member->HasAura(SPELL_BQL_BLOOD_MIRROR_LINK))
            st.mirrorLinked = true;
}

void NoteOpeningHold(BqlState const& st, Player* bot)
{
    if (IsDutyBot(bot))
        NoteDerived(bot, "bql.hold", OpeningHold(st, bot) ? "1" : "0");
}

bool IsBqlOpeningHold(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && OpeningHold(*st, botAI->GetBot());
}

bool IsBqlMainTankBubbleHeld(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    if (!st || RoleOf(*st, botAI->GetBot()) != TankRole::Main)
        return false;

    IccBqlPhase const phase = PhaseOf(queen);
    return phase == IccBqlPhase::Ground || (phase == IccBqlPhase::Air && st->whirlSeen);
}

bool IsBqlRedirecter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return (bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_ROGUE) && IsDutyBot(bot) && IsBqlLive(botAI);
}

bool IsBqlPlannedFirstVampire(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && !st->vampireSeen && st->firstVampire.count(botAI->GetBot()->GetGUID());
}

bool IsBqlFirstBiteAhead(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && !st->vampireSeen;
}

bool IsBqlFirstVampireHunter(PlayerbotAI* botAI)
{
    BqlState const* st = IsBqlRedirecter(botAI) ? LiveState(botAI) : nullptr;
    return st && !st->vampireSeen && st->firstVampireHunter == botAI->GetBot()->GetGUID();
}

Player* GetBqlRedirectTank(PlayerbotAI* botAI)
{
    BqlState const* st = IsBqlRedirecter(botAI) ? LiveState(botAI) : nullptr;
    Player* bot = botAI->GetBot();
    if (st && !st->vampireSeen && st->firstVampireHunter == bot->GetGUID())
        return PlannedFirstVampire(*st, bot);

    Player* tank = st ? MainTank(*st, bot) : nullptr;
    if (!tank || tank == bot || (bot->getClass() == CLASS_ROGUE && !bot->IsWithinDistInMap(tank, TRICKS_RANGE)))
        return nullptr;

    return tank;
}

bool IsBqlRedirectDue(PlayerbotAI* botAI)
{
    Player* tank = GetBqlRedirectTank(botAI);
    char const* spell = botAI->GetBot()->getClass() == CLASS_ROGUE ? "tricks of the trade" : "misdirection";
    return tank && botAI->CanCastSpell(spell, tank);
}

char const* GetBqlTankStance(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot) || RoleOf(*st, bot) == TankRole::None || OnSideDuty(bot) ||
        IsMindControlled(bot))
        return nullptr;

    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (bot->getClass() == CLASS_WARRIOR)
        return form != FORM_DEFENSIVESTANCE && botAI->CanCastSpell("defensive stance", bot) ? "defensive stance"
                                                                                             : nullptr;

    if (bot->getClass() != CLASS_DRUID || form == FORM_BEAR || form == FORM_DIREBEAR)
        return nullptr;

    for (char const* spell : {"dire bear form", "bear form"})
        if (botAI->CanCastSpell(spell, bot))
            return spell;

    return nullptr;
}

Unit* GetBqlTauntTarget(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || RoleOf(*st, bot) != TankRole::Main || PhaseOf(queen) != IccBqlPhase::Ground)
        return nullptr;

    Unit* victim = queen->GetVictim();
    if (!victim || victim == bot || !ClassTauntReady(botAI))
        return nullptr;

    if (queen->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_3)
        return nullptr;

    return bot->GetExactDist(queen) <= TAUNT_RANGE && bot->IsWithinLOSInMap(queen) ? queen : nullptr;
}
}
