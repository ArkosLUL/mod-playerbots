/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaCommon.h"

#include <string>
#include <vector>

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCHelpers_Shared.h"
#include "ICCSindragosa.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidResistAura.h"
#include "SpellMgr.h"

namespace IccSindragosa
{
bool IsTankPlayer(Player* player)
{
    return player && (PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true));
}

bool IsDutyBot(Player* player) { return player && GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool IsHealer(Player* player) { return player && PlayerbotAI::IsHeal(player) && !IsTankPlayer(player); }

bool IsHeroic(Player* bot)
{
    Difficulty const difficulty = GetRaidMapDifficulty(bot);
    return difficulty == RAID_DIFFICULTY_10MAN_HEROIC || difficulty == RAID_DIFFICULTY_25MAN_HEROIC;
}

void NoteDerived(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

void NoteDerived(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

std::string Tag(char const* rule, Unit const* unit)
{
    return unit ? std::string(rule) + " " + std::to_string(unit->GetGUID().GetCounter()) : std::string(rule);
}

std::string Tag(char const* rule, ObjectGuid const& guid)
{
    return std::string(rule) + " " + std::to_string(guid.GetCounter());
}

Position PolarSpot(Position const& anchor, Polar const& polar)
{
    float const angle = polar.deg * static_cast<float>(M_PI) / 180.0f;
    return Position(anchor.GetPositionX() + polar.r * std::cos(angle),
                    anchor.GetPositionY() + polar.r * std::sin(angle), anchor.GetPositionZ());
}

Creature* BossUnit(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(SG_DATA_SINDRAGOSA)) : nullptr;
}

IccSindragosaPhaseId PhaseOf(Unit const* boss)
{
    Creature const* const creature = boss ? boss->ToCreature() : nullptr;
    if (!creature || !boss->IsInCombat())
        return IccSindragosaPhaseId::Ground;

    if (creature->GetReactState() == REACT_PASSIVE)
        return IccSindragosaPhaseId::Air;

    return boss->HealthAbovePct(35) ? IccSindragosaPhaseId::Ground : IccSindragosaPhaseId::Last;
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

bool IsTombed(Player* member) { return member->HasAura(SPELL_SG_ICE_TOMB); }
bool IsBeaconed(Player* member) { return member->HasAura(SPELL_SG_FROST_BEACON); }

bool CarriesUnchained(Player* member)
{
    return member->HasAura(SPELL_SG_UNCHAINED_MAGIC) || member->HasAura(SPELL_SG_INSTABILITY);
}

uint32 BuffetStacks(Player* member, Unit* boss)
{
    return member->GetAuraCount(sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_MYSTIC_BUFFET, boss));
}

bool CastingBreath(Unit* boss)
{
    return boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_FROST_BREATH, boss)) ||
           boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_FROST_BREATH_LAST, boss));
}

Player* PlayerOf(Player* bot, ObjectGuid const& guid)
{
    Player* player = guid ? ObjectAccessor::GetPlayer(*bot, guid) : nullptr;
    return player && player->IsAlive() && IccSameInstance(bot, player) ? player : nullptr;
}

IccSindragosaPhaseId IccSindragosaPhase(Player* bot, Unit const* boss)
{
    IccSindragosaPhaseId const phase = PhaseOf(boss);
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "sg.phase",
                             phase == IccSindragosaPhaseId::Air    ? "air"
                             : phase == IccSindragosaPhaseId::Last ? "last"
                                                                   : "ground");

    return phase;
}

Creature* GetSgBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || bot->GetExactDist2d(ICC_SG_LAND) > GATE_RANGE)
        return nullptr;

    Creature* boss = BossUnit(bot);
    return boss && boss->IsAlive() ? boss : nullptr;
}

bool IsSgLive(PlayerbotAI* botAI)
{
    Creature* boss = GetSgBoss(botAI);
    return boss && boss->IsInCombat();
}

bool IsSgPresent(PlayerbotAI* botAI)
{
    Creature* boss = GetSgBoss(botAI);
    return boss && (boss->IsInCombat() || boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE));
}

RaidBurstWindow IccSindragosaBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* boss = GetSgBoss(botAI);
    window.allowLust = boss && PhaseOf(boss) == IccSindragosaPhaseId::Last;
    return window;
}

std::vector<uint32> const& GetSgOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_SG_SINDRAGOSA};
    return bosses;
}

uint8 IccSindragosaResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_FROST; }
}
