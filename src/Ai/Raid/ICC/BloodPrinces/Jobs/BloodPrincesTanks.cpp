/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesTanks.h"

#include <algorithm>
#include <limits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "RaidRedirectThreat.h"
#include "SpellHistory.h"
#include "ThreatManager.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccBloodPrinces
{
namespace
{
constexpr float LEAD_FLOOR = 1.5f;
constexpr float LEAD_KEEP = 2.0f;
constexpr float LEAD_EMPOWERED = 1.1f;
constexpr float TAUNT_WAIT = 5.0f;
constexpr uint32 MISDIRECT_CAST_MS = 8000;
constexpr uint32 MISDIRECT_END_MS = 15000;

bool TauntDiminished(Creature* prince) { return prince->GetDiminishing(DIMINISHING_TAUNT) >= DIMINISHING_LEVEL_3; }

bool OnlyOwnPrincesOn(uint8 owned, Unit* member)
{
    for (Unit* attacker : member->getAttackers())
        if (!(owned & PrinceBit(attacker)))
            return false;

    return true;
}

float ThreatLead(Creature* prince, Player* bot)
{
    ThreatManager& threat = prince->GetThreatMgr();
    float rival = 0.0f;
    for (ThreatReference const* ref : threat.GetUnsortedThreatList())
        if (ref->GetVictim() && ref->GetVictim() != bot && ref->IsAvailable())
            rival = std::max(rival, ref->GetThreat());

    return rival > 0.0f ? threat.GetThreat(bot) / rival : std::numeric_limits<float>::max();
}

int8 StandInTier(Player* member)
{
    if (!IsDutyBot(member) || IsTankPlayer(member) || !IsRaidDpsBot(member))
        return -1;

    switch (member->getClass())
    {
        case CLASS_DEATH_KNIGHT:
            return 0;
        case CLASS_PALADIN:
            return 1;
        case CLASS_WARLOCK:
            return 2;
        default:
            return PlayerbotAI::IsRanged(member) ? 3 : -1;
    }
}

Player* PickStandIn(BpcState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    int8 bestTier = 0;
    for (Player* member : members)
    {
        int8 const tier = StandInTier(member);
        if (tier < 0)
            continue;

        if (OwnedBy(st, member) == BPC_PRINCE_KELESETH)
            return member;

        if (!best || tier < bestTier || (tier == bestTier && member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestTier = tier;
        }
    }

    return best;
}

bool MisdirectRunning(Player* hunter)
{
    return hunter->HasAura(SPELL_BPC_MISDIRECTION) || hunter->HasAura(SPELL_MISDIRECTION_PROC);
}

bool CanMisdirect(BpcState const& st, Player* member)
{
    return IsDutyBot(member) && member->getClass() == CLASS_HUNTER && !OwnedBy(st, member) &&
           member->HasSpell(SPELL_BPC_MISDIRECTION) && !member->GetSpellHistory()->HasCooldown(SPELL_BPC_MISDIRECTION);
}
}

Player* OwnerOf(BpcState const& st, Player* bot, uint8 bit)
{
    for (auto const& [guid, mask] : st.tank)
        if (mask & bit)
            if (Player* owner = ObjectAccessor::FindPlayer(guid))
                if (owner->IsAlive() && IccSameInstance(bot, owner))
                    return owner;

    return nullptr;
}

bool SplitsPrincePair(Player* bot) { return IcecrownHelpers::IsHeroic(bot) && bot->GetMap()->Is25ManRaid(); }

bool LeadsOwnPrinces(Player* bot, uint8 owned)
{
    Creature* empowered = EmpoweredPrince(bot);
    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM, BPC_PRINCE_KELESETH})
        if (owned & bit)
            if (Creature* prince = LivePrince(bot, bit))
                if (ThreatLead(prince, bot) < (prince == empowered ? LEAD_EMPOWERED : LEAD_FLOOR))
                    return false;

    return true;
}

void AssignTanks(BpcState& st, std::vector<Player*> const& members, bool split)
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

    std::unordered_map<ObjectGuid, uint8> masks;
    if (ranked.size() >= 3)
    {
        masks[ranked[0].second->GetGUID()] = BPC_PRINCE_VALANAR;
        masks[ranked[1].second->GetGUID()] = BPC_PRINCE_KELESETH;
        masks[ranked[2].second->GetGUID()] = BPC_PRINCE_TALDARAM;
    }
    else if (!ranked.empty())
    {
        uint8 const pair = BPC_PRINCE_VALANAR | BPC_PRINCE_TALDARAM;
        if (split && tankPlayers >= 2)
        {
            masks[ranked[0].second->GetGUID()] = BPC_PRINCE_VALANAR;
            if (ranked.size() == 2)
                masks[ranked[1].second->GetGUID()] = BPC_PRINCE_TALDARAM;

            if (tankPlayers < 3)
                if (Player* standIn = PickStandIn(st, members))
                    masks[standIn->GetGUID()] = BPC_PRINCE_KELESETH;
        }
        else if (ranked.size() == 2)
        {
            bool const dkMain = ranked[0].second->getClass() == CLASS_DEATH_KNIGHT &&
                                ranked[1].second->getClass() != CLASS_DEATH_KNIGHT;
            masks[ranked[dkMain ? 0 : 1].second->GetGUID()] = BPC_PRINCE_KELESETH;
            masks[ranked[dkMain ? 1 : 0].second->GetGUID()] = pair;
        }
        else
        {
            masks[ranked[0].second->GetGUID()] = pair;
            if (tankPlayers < 2)
                if (Player* standIn = PickStandIn(st, members))
                    masks[standIn->GetGUID()] = BPC_PRINCE_KELESETH;
        }
    }

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.tank)
        if (!masks.count(entry.first))
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.tank.erase(guid);

    for (auto const& [guid, mask] : masks)
        st.tank[guid] = mask;
}

Creature* OwnedPick(PlayerbotAI* botAI, uint8 owned, char const*& why)
{
    why = "owned";
    Player* bot = botAI->GetBot();
    std::vector<Creature*> mine;
    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM, BPC_PRINCE_KELESETH})
        if (owned & bit)
            if (Creature* prince = LivePrince(bot, bit))
                mine.push_back(prince);

    if (mine.empty())
        return nullptr;

    for (Creature* prince : mine)
        if (prince->GetVictim() != bot)
        {
            why = "recover";
            return prince;
        }

    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Creature* empowered = EmpoweredPrince(bot);
    if (mine.size() > 1)
    {
        Creature* thinnest = nullptr;
        float thinnestLead = 0.0f;
        for (Creature* prince : mine)
        {
            if (prince == empowered)
                continue;

            float const lead = ThreatLead(prince, bot);
            if (!thinnest || lead < thinnestLead)
            {
                thinnest = prince;
                thinnestLead = lead;
            }
        }

        if (thinnest && (thinnestLead < LEAD_FLOOR || (thinnest == current && thinnestLead < LEAD_KEEP)))
        {
            why = "lead";
            return thinnest;
        }
    }

    if (std::find(mine.begin(), mine.end(), empowered) != mine.end())
        return empowered;

    for (Creature* prince : mine)
        if (prince == current)
            return prince;

    return mine.front();
}

Unit* GetBpcPrinceToTaunt(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    uint8 const owned = st ? OwnedBy(*st, bot) : 0;
    if (!owned || !ClassTauntReady(botAI) ||
        (bot->getClass() == CLASS_WARRIOR && bot->GetShapeshiftForm() != FORM_DEFENSIVESTANCE))
        return nullptr;

    uint32 const tauntId = IcecrownHelpers::TauntSpellId(bot);
    Creature* empowered = EmpoweredPrince(bot);
    bool waiting = false;
    for (bool idle : {true, false})
    {
        if (!idle && waiting)
            return nullptr;

        for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM, BPC_PRINCE_KELESETH})
        {
            Creature* prince = (owned & bit) ? LivePrince(bot, bit) : nullptr;
            if (!prince || (prince != empowered) != idle || !prince->GetVictim() || prince->GetVictim() == bot ||
                TauntDiminished(prince))
                continue;

            if (EncounterHelpers::IsInSpellReach(bot, prince, tauntId) && bot->IsWithinLOSInMap(prince))
                return prince;

            waiting = waiting || (idle && empowered && empowered->GetVictim() == prince->GetVictim() &&
                                  !prince->movespline->Finalized() &&
                                  bot->GetExactDist(prince) <= TAUNT_RANGE + TAUNT_WAIT);
        }
    }

    return nullptr;
}

Player* GetBpcDefenseTarget(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    uint8 const owned = st ? OwnedBy(*st, bot) : 0;
    if (!owned || bot->getClass() != CLASS_PALADIN || ClassTauntReady(botAI))
        return nullptr;

    if (!bot->HasSpell(SPELL_BPC_RIGHTEOUS_DEFENSE) || bot->GetSpellHistory()->HasCooldown(SPELL_BPC_RIGHTEOUS_DEFENSE))
        return nullptr;

    Creature* empowered = EmpoweredPrince(bot);
    for (bool idle : {true, false})
        for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM, BPC_PRINCE_KELESETH})
        {
            Creature* prince = (owned & bit) ? LivePrince(bot, bit) : nullptr;
            Player* member = prince && (prince != empowered) == idle && prince->GetVictim()
                                 ? prince->GetVictim()->ToPlayer()
                                 : nullptr;
            if (!member || member == bot || !member->IsAlive() || TauntDiminished(prince) ||
                !OnlyOwnPrincesOn(owned, member) ||
                !EncounterHelpers::IsInSpellReach(bot, member, SPELL_BPC_RIGHTEOUS_DEFENSE) ||
                !bot->IsWithinLOSInMap(member))
                continue;

            return member;
        }

    return nullptr;
}

bool IsBpcFrostHolder(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    BpcState const* st = bot->getClass() == CLASS_DEATH_KNIGHT ? StandState(botAI) : nullptr;
    return st && IsDutyBot(bot) && !IsTankPlayer(bot) && (OwnedBy(*st, bot) & BPC_PRINCE_KELESETH);
}

bool IsBpcFrostPresenceDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DEATH_KNIGHT)
        return false;

    bool const holder = IsBpcFrostHolder(botAI);
    bool const worn = bot->HasAura(SPELL_BPC_FROST_PRESENCE);
    NoteDerived(bot, "bpc.presence", !holder ? "none" : worn ? "frost" : "due");
    return holder && !worn && botAI->CanCastSpell("frost presence", bot);
}

void AssignMisdirect(BpcState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    bool const early = getMSTimeDiff(st.pullMs, now) < MISDIRECT_CAST_MS;
    Player* holder = OwnerOf(st, bot, BPC_PRINCE_KELESETH);
    if (holder && IsTankPlayer(holder))
        holder = nullptr;

    if (st.misdirect.begin() != st.misdirect.end())
    {
        auto const [guid, target] = *st.misdirect.begin();
        Player* hunter = ObjectAccessor::FindPlayer(guid);
        bool const running = hunter && hunter->IsAlive() && MisdirectRunning(hunter);
        st.misdirected = st.misdirected || running;
        if (running || (early && !st.misdirected && hunter && hunter->IsAlive() && holder &&
                        holder->GetGUID() == target))
            return;

        st.misdirect.erase(guid);
    }

    Creature* keleseth = early && !st.misdirected && holder ? LivePrince(bot, BPC_PRINCE_KELESETH) : nullptr;
    if (!keleseth)
        return;

    Player* nearest = nullptr;
    for (Player* member : members)
        if (member->IsAlive() && CanMisdirect(st, member) &&
            (!nearest || member->GetExactDist2d(keleseth) < nearest->GetExactDist2d(keleseth)))
            nearest = member;

    if (nearest)
        st.misdirect[nearest->GetGUID()] = holder->GetGUID();
}

void EndMisdirect(BpcState const& st, Player* bot, uint32 now)
{
    auto const deal = st.misdirect.find(bot->GetGUID());
    if (deal == st.misdirect.end() || !bot->HasAura(SPELL_BPC_MISDIRECTION))
        return;

    Player* holder = OwnerOf(st, bot, BPC_PRINCE_KELESETH);
    if (getMSTimeDiff(st.pullMs, now) >= MISDIRECT_END_MS || !holder || holder->GetGUID() != deal->second)
        bot->RemoveAurasDueToSpell(SPELL_BPC_MISDIRECTION);
}

Creature* MisdirectPick(BpcState const& st, Player* bot)
{
    return st.misdirect.count(bot->GetGUID()) && MisdirectRunning(bot) ? LivePrince(bot, BPC_PRINCE_KELESETH) : nullptr;
}

Player* GetBpcMisdirectTarget(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return nullptr;

    auto const deal = st->misdirect.find(bot->GetGUID());
    Creature* keleseth =
        deal != st->misdirect.end() && !MisdirectRunning(bot) ? LivePrince(bot, BPC_PRINCE_KELESETH) : nullptr;
    if (!keleseth || bot->GetExactDist2d(keleseth) > RangedReach(bot, true) || !bot->IsWithinLOSInMap(keleseth))
        return nullptr;

    Player* holder = ObjectAccessor::FindPlayer(deal->second);
    return holder && botAI->CanCastSpell("misdirection", holder) ? holder : nullptr;
}

bool IsBpcMisdirector(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    return st && st->misdirect.count(botAI->GetBot()->GetGUID());
}
}
