/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperInterrupts.h"

#include <algorithm>
#include <vector>

#include "DeathwhisperCommon.h"
#include "DeathwhisperState.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr float LDW_MELEE_INTERRUPT_RANGE = 5.0f;
constexpr uint32 LDW_KICK_UPDATE_MS = 100;

using IcecrownHelpers::PlayerOf;

bool CastingFrostbolt(Unit* boss)
{
    return boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LDW_FROSTBOLT, boss)) != nullptr;
}

bool PhysicalKickOnly(Unit* target) { return target->HasAura(SPELL_LDW_SHROUD_OF_THE_OCCULT); }

bool CastingKickableBolt(Creature* add)
{
    if (!add || !add->IsAlive())
        return false;

    uint32 spell = 0;
    if (add->GetEntry() == NPC_LDW_CULT_ADHERENT || add->GetEntry() == NPC_LDW_REANIMATED_ADHERENT)
        spell = SPELL_LDW_DEATHCHILL_BOLT;
    else if (add->GetEntry() == NPC_LDW_EMPOWERED_ADHERENT)
        spell = SPELL_LDW_DEATHCHILL_BLAST;
    else
        return false;

    return add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(spell, add)) != nullptr;
}

bool KickHeldFor(LdwState const& state, ObjectGuid add)
{
    return std::any_of(state.kickDuty.begin(), state.kickDuty.end(),
                       [add](auto const& duty) { return duty.second == add; });
}
}

char const* LdwReadyInterrupt(Player* bot, Unit* target)
{
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    if (!botAI || bot->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    static char const* const interrupts[] = {"kick",        "pummel",       "shield bash",
                                             "mind freeze", "counterspell", "wind shear"};

    bool const physicalOnly = PhysicalKickOnly(target);
    for (char const* interrupt : interrupts)
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", interrupt)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(bot, info) || info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK ||
            (physicalOnly && !(info->SchoolMask & SPELL_SCHOOL_MASK_NORMAL)))
            continue;

        float const range = bot->GetSpellMaxRangeForTarget(target, info);
        bool const inReach =
            range <= LDW_MELEE_INTERRUPT_RANGE ? bot->IsWithinMeleeRange(target) : bot->IsWithinCombatRange(target, range);
        if (inReach && botAI->CanCastSpell(spellId, target))
            return interrupt;
    }

    return nullptr;
}

bool LdwIsFrostboltInterrupter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss)
        return false;

    bool interrupter = IsDutyBot(bot) && CastingFrostbolt(boss) && LdwReadyInterrupt(bot, boss);
    if (interrupter)
    {
        for (Player* member : MembersOnMap(bot))
        {
            if (member->GetGUID() < bot->GetGUID() && IsDutyBot(member) && LdwReadyInterrupt(member, boss))
            {
                interrupter = false;
                break;
            }
        }
    }

    RaidObs::NoteDerived(bot, "ldw.interrupter", interrupter ? "1" : "0");
    return interrupter;
}

void LdwUpdateBoltKicks(PlayerbotAI* botAI, Creature* boss, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.kickUpdatedMs && getMSTimeDiff(state.kickUpdatedMs, now) < LDW_KICK_UPDATE_MS)
        return;
    state.kickUpdatedMs = now;

    Player* bot = botAI->GetBot();
    std::vector<ObjectGuid> done;
    for (auto const& [kicker, addGuid] : state.kickDuty)
    {
        Player* holder = PlayerOf(bot, kicker);
        Creature* add = ObjectAccessor::GetCreature(*bot, addGuid);
        if (!holder || !holder->IsAlive() || IsDominated(holder) || !CastingKickableBolt(add) ||
            !LdwReadyInterrupt(holder, add))
            done.push_back(kicker);
    }

    for (ObjectGuid const& kicker : done)
        state.kickDuty.erase(kicker);

    std::vector<Creature*> casting;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (CastingKickableBolt(add) && !KickHeldFor(state, guid))
            casting.push_back(add);
    }

    if (casting.empty())
        return;

    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    std::vector<Player*> free;
    for (Player* member : MembersOnMap(bot))
        if (IsDutyBot(member) && member->IsAlive() && !IsDominated(member) && !state.kickDuty.count(member->GetGUID()) &&
            !state.ccDuty.count(member->GetGUID()) && (barrier || !LdwReadyInterrupt(member, boss)))
            free.push_back(member);

    std::sort(free.begin(), free.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
    std::sort(casting.begin(), casting.end(), [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });

    for (Creature* add : casting)
    {
        auto const pick = std::find_if(free.begin(), free.end(),
                                       [add](Player* member) { return LdwReadyInterrupt(member, add) != nullptr; });
        if (pick == free.end())
            continue;

        state.kickDuty[(*pick)->GetGUID()] = add->GetGUID();
        free.erase(pick);
    }
}

Creature* LdwBoltKickDuty(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LdwState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->kickDuty.find(bot->GetGUID());
    if (duty == state->kickDuty.end())
        return nullptr;

    Creature* add = ObjectAccessor::GetCreature(*bot, duty->second);
    return CastingKickableBolt(add) && LdwReadyInterrupt(bot, add) ? add : nullptr;
}
}
