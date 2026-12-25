/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronArmy.h"

#include <algorithm>
#include <tuple>

#include "DBCStores.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "YoggSaronBeacon.h"
#include "YoggSaronCommon.h"
#include "YoggSaronPhase3.h"
#include "YoggSaronState.h"

namespace UldYoggSaron
{
namespace
{
constexpr char const* ARMY = "army of the dead";
constexpr char const* RUNE_WEAPON = "empower rune weapon";
constexpr uint32 SPELL_EMPOWER_RUNE_WEAPON = 47568;

bool Channelling(Player* knight)
{
    Spell const* channel = knight->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    return channel && channel->GetSpellInfo()->Id == SPELL_ARMY_OF_THE_DEAD;
}

bool Ready(Player* knight, uint32 spellId)
{
    return knight->HasSpell(spellId) && !knight->GetSpellHistory()->HasCooldown(spellId);
}

SpellRuneCostEntry const* RuneCostOf(uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    SpellRuneCostEntry const* cost =
        info && info->PowerType == POWER_RUNE ? sSpellRuneCostStore.LookupEntry(info->RuneCostID) : nullptr;
    return cost && !cost->NoRuneCost() ? cost : nullptr;
}

bool RunesUp(Player* knight)
{
    SpellRuneCostEntry const* cost = RuneCostOf(SPELL_ARMY_OF_THE_DEAD);
    if (!cost)
        return true;

    int32 need[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        need[type] = static_cast<int32>(cost->RuneCost[type]);

    int32 spare = 0;
    for (uint8 index = 0; index < MAX_RUNES; ++index)
    {
        if (knight->GetRuneCooldown(index))
            continue;

        RuneType const rune = knight->GetCurrentRune(index);
        if (rune == RUNE_DEATH)
            ++spare;
        else if (rune < RUNE_DEATH && need[rune] > 0)
            --need[rune];
    }

    for (int32 const left : need)
        spare -= std::max(left, 0);

    return spare >= 0;
}

bool CanRaise(Player* member)
{
    return IsYoggSaronBot(member) && member->getClass() == CLASS_DEATH_KNIGHT && !PlayerbotAI::IsTank(member) &&
           Ready(member, SPELL_ARMY_OF_THE_DEAD) && !YoggSaronHelpless(member) && !YoggSaronBeaconBusy(member);
}

void NoteElected(YoggSaronEncounterState const& state, std::vector<Player*> const& members, Player* pick)
{
    if (!RaidObs::Active())
        return;

    for (Player* member : members)
        if (member == pick)
            RaidObs::NoteDerived(member, "yogg.armyturn", "elected");
        else if (member->GetGUID() == state.army.knight)
            RaidObs::NoteDerived(member, "yogg.armyturn", "off");
}
}

void YoggSaronElectArmy(YoggSaronEncounterState& state, std::vector<Player*> const& members,
                        YoggSaronArmyTurn::Moment moment)
{
    for (Player* member : members)
    {
        if (member->getClass() != CLASS_DEATH_KNIGHT)
            continue;

        moment.channelling = moment.channelling || Channelling(member);
        moment.ghouls += static_cast<unsigned>(
            std::count_if(member->m_Controlled.begin(), member->m_Controlled.end(), [](Unit* minion)
                          { return minion->IsAlive() && minion->GetEntry() == NPC_ARMY_OF_THE_DEAD_GHOUL; }));
    }

    uint32 const now = getMSTime();
    if (YoggSaronArmyTurn::Due(moment))
        state.army.dueMs = now;
    else if (YoggSaronArmyTurn::ArmyUp(moment))
        state.army.dueMs = 0;

    auto const rank = [&state](Player* member)
    {
        return std::make_tuple(!RunesUp(member) && !Ready(member, SPELL_EMPOWER_RUNE_WEAPON),
                               state.army.knight != member->GetGUID(), member->GetGUID());
    };

    Player* pick = nullptr;
    if (YoggSaronArmyTurn::Open(moment) && state.army.dueMs &&
        getMSTimeDiff(state.army.dueMs, now) < YoggSaronArmyTurn::WANTED_MS)
        for (Player* member : members)
            if (CanRaise(member) && (!pick || rank(member) < rank(pick)))
                pick = member;

    NoteElected(state, members, pick);
    state.army.knight = pick ? pick->GetGUID() : ObjectGuid::Empty;
}

bool YoggSaronArmyElected(Player* bot)
{
    YoggSaronEncounterState const* state = bot->getClass() == CLASS_DEATH_KNIGHT ? YoggSaronStateOf(bot) : nullptr;
    return state && state->army.knight == bot->GetGUID();
}

bool YoggSaronArmyAhead(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_DEATH_KNIGHT && Ready(bot, SPELL_ARMY_OF_THE_DEAD) && YoggSaronInPhase3(botAI);
}

char const* YoggSaronArmySpell(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!YoggSaronArmyElected(bot) || bot->isMoving() || YoggSaronTurnedFromGaze(botAI))
        return nullptr;

    char const* spell = RunesUp(bot) ? ARMY : RUNE_WEAPON;
    return botAI->CanCastSpell(spell, bot) ? spell : nullptr;
}

bool YoggSaronSpendsRunes(uint32 spellId) { return RuneCostOf(spellId) != nullptr; }

bool YoggSaronArmyHolds(Unit* guardian)
{
    Unit* victim = guardian->GetVictim();
    return victim && victim->IsAlive() && victim->GetEntry() == NPC_ARMY_OF_THE_DEAD_GHOUL;
}
}
