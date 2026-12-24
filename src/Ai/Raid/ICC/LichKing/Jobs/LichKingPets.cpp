/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingPets.h"

#include <algorithm>
#include <string>

#include "CharmInfo.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "LichKingRedirects.h"
#include "LichKingState.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float PET_STORM = 46.0f;
constexpr float PET_CAP = 0.9f;
constexpr float PET_RELEASE = 0.8f;
constexpr int PET_WAY_SAMPLES = 8;

Creature* Commanded(Unit* controlled)
{
    Creature* minion = controlled ? controlled->ToCreature() : nullptr;
    return minion && minion->IsAlive() && minion->GetCharmInfo() ? minion : nullptr;
}

bool WayClear(Position const& from, Position const& to)
{
    if (to.GetExactDist2d(LK_CENTER) < PET_STORM)
        return false;

    if (from.GetExactDist2d(LK_CENTER) < PET_STORM)
        return true;

    for (int i = 1; i < PET_WAY_SAMPLES; ++i)
    {
        float const part = static_cast<float>(i) / PET_WAY_SAMPLES;
        float const x = from.GetPositionX() + (to.GetPositionX() - from.GetPositionX()) * part;
        float const y = from.GetPositionY() + (to.GetPositionY() - from.GetPositionY()) * part;
        if (LK_CENTER.GetExactDist2d(x, y) < PET_STORM)
            return false;
    }

    return true;
}

bool ShamblingUnheld(LkState const& st, ObjectGuid const& guid)
{
    return std::none_of(st.adds.begin(), st.adds.end(),
                        [&](AddInfo const& add) { return add.guid == guid && KillableShambling(add); });
}

bool MayAttack(LkState const& st, Player* bot, Creature* minion, Unit* unit)
{
    LkBotState const* bs = BotOf(st, bot);
    Creature* foe = unit ? unit->ToCreature() : nullptr;
    if (!foe || !foe->IsAlive() || (bs && bs->brakedAdds.count(foe->GetGUID())) ||
        OpenRedirectOn(st, bot) == foe->GetGUID() || !bot->IsValidAttackTarget(foe))
        return false;

    switch (foe->GetEntry())
    {
        case NPC_LK_SHAMBLING_HORROR:
            if (ShamblingUnheld(st, foe->GetGUID()))
                return false;
            break;
        case NPC_LK_RAGING_SPIRIT:
        case NPC_LK_DRUDGE_GHOUL:
            break;
        default:
            return false;
    }

    Unit* victim = foe->GetVictim();
    if (!victim || !IsLkTankPlayer(victim->ToPlayer()))
        return false;

    float const top = foe->GetThreatMgr().GetThreat(victim);
    float const own = foe->GetThreatMgr().GetThreat(minion);
    float const share = minion->GetVictim() == foe ? PET_CAP : PET_RELEASE;
    return (own <= 0.0f || own < share * top) && WayClear(minion->GetPosition(), foe->GetPosition());
}

Unit* TargetFor(PlayerbotAI* botAI, LkState const& st, Creature* minion)
{
    Player* bot = botAI->GetBot();
    Unit* pick = GetLkTarget(botAI);
    if (MayAttack(st, bot, minion, pick))
        return pick;

    if (MayAttack(st, bot, minion, minion->GetVictim()))
        return minion->GetVictim();

    Unit* best = nullptr;
    float bestDistance = 0.0f;
    auto const consider = [&](ObjectGuid const& guid, Position const& pos)
    {
        float const distance = minion->GetExactDist2d(pos);
        Unit* unit = !best || distance < bestDistance ? FoeOf(bot, guid) : nullptr;
        if (!unit || !MayAttack(st, bot, minion, unit))
            return;

        best = unit;
        bestDistance = distance;
    };

    for (SpiritInfo const& spirit : st.spirits)
        if (spirit.inCombat && spirit.settled)
            consider(spirit.guid, spirit.pos);

    for (bool const shambling : {true, false})
    {
        if (best)
            return best;

        for (AddInfo const& add : st.adds)
            if (add.inCombat && add.held && (add.entry == NPC_LK_SHAMBLING_HORROR) == shambling)
                consider(add.guid, add.pos);
    }

    return best;
}

LkState const* WinterStateOf(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && IsWinter(st->phase) ? st : nullptr;
}
}

bool IsLkPetHeld(PlayerbotAI* botAI) { return WinterStateOf(botAI) != nullptr; }

bool IsLkPetAstray(PlayerbotAI* botAI)
{
    LkState const* st = WinterStateOf(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    bool astray = false;
    for (Unit* controlled : bot->m_Controlled)
    {
        Creature* minion = Commanded(controlled);
        if (!minion)
            continue;

        Unit* target = TargetFor(botAI, *st, minion);
        astray = astray || minion->GetVictim() != target;
        if (RaidObs::Active() && minion->IsPet())
            NoteDerived(bot, "lk.pet", target ? Tag("sent", target) : std::string("home"));
    }

    return astray;
}

void OrderLkPets(PlayerbotAI* botAI)
{
    LkState const* st = WinterStateOf(botAI);
    if (!st)
        return;

    Player* bot = botAI->GetBot();
    bool recall = false;
    for (Unit* controlled : bot->m_Controlled)
    {
        Creature* minion = Commanded(controlled);
        if (!minion)
            continue;

        if (Unit* target = TargetFor(botAI, *st, minion))
            CommandPetAttack(minion, target);
        else
            recall = recall || minion->GetVictim();
    }

    if (recall)
        CallBackPets(bot);
}

bool IsLkImageHeld(PlayerbotAI* botAI) { return IsLkPetHeld(botAI); }

bool IsLkSummonHeld(PlayerbotAI* botAI)
{
    LkState const* st = WinterStateOf(botAI);
    if (!st)
        return false;

    Unit* pick = GetLkTarget(botAI);
    if (pick && pick->GetEntry() != NPC_THE_LICH_KING && pick->GetEntry() != NPC_LK_ICE_SPHERE)
        return false;

    Player* bot = botAI->GetBot();
    auto const reachable = [bot](Position const& pos) { return WayClear(bot->GetPosition(), pos); };
    return std::none_of(st->spirits.begin(), st->spirits.end(), [&](SpiritInfo const& spirit)
                        { return spirit.inCombat && spirit.settled && reachable(spirit.pos); }) &&
           std::none_of(st->adds.begin(), st->adds.end(),
                        [&](AddInfo const& add) { return add.inCombat && add.held && reachable(add.pos); });
}
}
