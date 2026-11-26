/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaCommon.h"

#include "AiObjectContext.h"
#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccSvalna
{
namespace
{
constexpr float LIVE_RANGE = 100.0f;
constexpr float MELEE_INTERRUPT_RANGE = 5.0f;

constexpr char const* KICKS[] = {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"};
constexpr char const* SILENCES[] = {"silencing shot", "silence", "strangulate"};
constexpr char const* STUNS[] = {"hammer of justice", "concussion blow", "bash"};

InstanceScript* IccInstance(Player* bot)
{
    return bot && bot->IsInWorld() && bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
}

bool CanPayFor(Player* bot, SpellInfo const* info)
{
    if (info->PowerType >= static_cast<uint32>(MAX_POWERS))
        return true;

    return static_cast<int32>(bot->GetPower(Powers(info->PowerType))) >=
           info->CalcPowerCost(bot, info->GetSchoolMask());
}
}

bool IsTankPlayer(Player* player)
{
    return player && (PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true));
}

bool IsDutyBot(Player* player) { return player && GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

void NoteDerived(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

Creature* SlotCreature(Player* bot, uint32 data)
{
    InstanceScript* instance = IccInstance(bot);
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(data)) : nullptr;
}

bool Casting(Unit* caster, uint32 spellId)
{
    if (!caster)
        return false;

    for (CurrentSpellTypes slot : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
        if (Spell* spell = caster->GetCurrentSpell(slot))
            if (spell->GetSpellInfo() && spell->GetSpellInfo()->Id == spellId)
                return true;

    return false;
}

bool IsRaisedCaptain(Unit* unit)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_SS_ARNATH_UNDEAD:
        case NPC_SS_BRANDON_UNDEAD:
        case NPC_SS_GRONDEL_UNDEAD:
        case NPC_SS_RUPERT_UNDEAD:
            return true;
        default:
            return false;
    }
}

bool IsFighting(Unit* unit) { return unit && unit->IsAlive() && unit->IsInCombat(); }

Creature* FightingCaptain(Player* bot, uint8 slot)
{
    Creature* captain = SlotCreature(bot, SS_DATA_CAPTAIN_ARNATH_GUID + slot);
    return IsRaisedCaptain(captain) && IsFighting(captain) ? captain : nullptr;
}

bool AnyCaptainFighting(Player* bot)
{
    for (uint8 slot = 0; slot < SS_CAPTAINS; ++slot)
        if (FightingCaptain(bot, slot))
            return true;

    return false;
}

bool CaptainHits(Player* bot, Player* member)
{
    for (uint8 slot = 0; slot < SS_CAPTAINS; ++slot)
        if (Creature* captain = FightingCaptain(bot, slot))
            if (captain->GetVictim() == member)
                return true;

    return false;
}

std::vector<Player*> MembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        members.push_back(bot);
        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && IccSameInstance(bot, member))
            members.push_back(member);
    }

    return members;
}

char const* ReadyKick(Player* member, Unit* caster, Stop stop)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING) || member->GetExactDist(caster) > SCAN_RANGE)
        return nullptr;

    auto const ready = [&](char const* name)
    {
        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
            return false;

        float const range = member->GetSpellMaxRangeForTarget(caster, info);
        bool const inReach = range <= MELEE_INTERRUPT_RANGE ? member->IsWithinMeleeRange(caster)
                                                            : member->IsWithinCombatRange(caster, range);
        return inReach && memberAI->CanCastSpell(spellId, caster) && member->IsWithinLOSInMap(caster);
    };

    if (stop == Stop::Stun)
    {
        for (char const* stun : STUNS)
            if (ready(stun))
                return stun;

        return nullptr;
    }

    for (char const* kick : KICKS)
        if (ready(kick))
            return kick;

    for (char const* silence : SILENCES)
        if (ready(silence))
            return silence;

    return nullptr;
}

void AssignKicks(std::unordered_map<ObjectGuid, ObjectGuid>& kicks,
                 std::vector<std::pair<Creature*, Stop>> const& casters, std::vector<Player*> const& members)
{
    kicks.clear();
    for (auto const& [caster, stop] : casters)
    {
        Player* best = nullptr;
        std::tuple<float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || kicks.count(member->GetGUID()) || member->HasAura(SPELL_SS_IMPALING_SPEAR) ||
                member->IsCharmed() || !ReadyKick(member, caster, stop))
                continue;

            auto const key = std::make_tuple(member->GetExactDist(caster), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            kicks[best->GetGUID()] = caster->GetGUID();
    }
}

Creature* KickFor(std::unordered_map<ObjectGuid, ObjectGuid> const& kicks, Player* bot)
{
    auto const itr = kicks.find(bot->GetGUID());
    Creature* caster = itr != kicks.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    return caster && caster->IsAlive() && caster->IsNonMeleeSpellCast(false) ? caster : nullptr;
}

bool Shielded(Unit* svalna) { return svalna && svalna->HasAura(SPELL_AETHER_SHIELD); }

Creature* GetSsSvalna(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    Creature* svalna = SlotCreature(bot, SS_DATA_SVALNA_GUID);
    return svalna && svalna->IsAlive() && bot->GetExactDist2d(svalna) <= LIVE_RANGE ? svalna : nullptr;
}

bool IsSsLive(PlayerbotAI* botAI)
{
    Creature* svalna = GetSsSvalna(botAI);
    if (!svalna)
        return false;

    return svalna->IsInCombat() || AnyCaptainFighting(botAI->GetBot());
}

bool IsSsShielded(PlayerbotAI* botAI, Unit* svalna)
{
    bool const shielded = Shielded(svalna);
    NoteDerived(botAI->GetBot(), "ss.shield", shielded ? "up" : "down");
    return shielded;
}
}
