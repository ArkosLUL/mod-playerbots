/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaCommon.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "BurstCooldowns.h"
#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "Sindragosa.h"
#include "SindragosaTargets.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidResistAura.h"
#include "SpellMgr.h"

namespace IccSindragosa
{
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

float BearingDeg(Position const& from, Position const& to)
{
    return std::atan2(to.GetPositionY() - from.GetPositionY(), to.GetPositionX() - from.GetPositionX()) * 180.0f /
           static_cast<float>(M_PI);
}

Position HideFrom(Position const& her, Position const& tomb, TombHide const& hide)
{
    Position spot = PolarSpot(her, {BearingDeg(her, tomb) + hide.turn, her.GetExactDist2d(tomb) + hide.behind});
    spot.m_positionZ = tomb.GetPositionZ();
    return spot;
}

float TowardTail(float deg) { return std::remainder(TAIL_SMASH.deg - deg, 360.0f) >= 0.0f ? 1.0f : -1.0f; }

Position TailSmashPoint(Unit const* boss)
{
    float const back = boss->GetOrientation() + static_cast<float>(M_PI);
    return Position(boss->GetPositionX() + TAIL_SMASH.r * std::cos(back),
                    boss->GetPositionY() + TAIL_SMASH.r * std::sin(back), boss->GetPositionZ());
}

bool SegmentClear(std::vector<Position> const& hazards, Position const& from, Position const& to, float keep)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const length2 = dx * dx + dy * dy;
    for (Position const& hazard : hazards)
    {
        float const hx = hazard.GetPositionX() - from.GetPositionX();
        float const hy = hazard.GetPositionY() - from.GetPositionY();
        float const along = length2 > 0.0f ? std::clamp((hx * dx + hy * dy) / length2, 0.0f, 1.0f) : 0.0f;
        float const closest = std::hypot(hx - along * dx, hy - along * dy);
        if (closest < std::min(keep, std::hypot(hx, hy) - 0.1f))
            return false;
    }

    return true;
}

bool FloorSpotFrom(Player* bot, Position const& from, Position const& wanted, float levelSlack, Position& out)
{
    float const x = wanted.GetPositionX();
    float const y = wanted.GetPositionY();
    float const level = bot->GetMapWaterOrGroundLevel(x, y, from.GetPositionZ());
    Position spot(x, y, level > INVALID_HEIGHT ? level : from.GetPositionZ());

    PathGenerator path(bot);
    path.SetUseRaycast(true);
    if (path.CalculatePath(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(), spot.GetPositionX(),
                           spot.GetPositionY(), spot.GetPositionZ(), false) &&
        !path.GetPath().empty() &&
        !(path.GetPathType() & ~(PATHFIND_NORMAL | PATHFIND_SHORTCUT | PATHFIND_INCOMPLETE | PATHFIND_FARFROMPOLY_END)))
    {
        G3D::Vector3 const& end = path.GetPath().back();
        float const ground = bot->GetMapWaterOrGroundLevel(end.x, end.y, end.z);
        spot = Position(end.x, end.y, ground > INVALID_HEIGHT ? ground : end.z);
    }

    if (spot.GetExactDist2d(wanted) > FLOOR_TOLERANCE ||
        std::fabs(spot.GetPositionZ() - from.GetPositionZ()) > levelSlack)
        return false;

    out = spot;
    return true;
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

Spell* ColdCast(Unit* boss)
{
    return boss->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_BLISTERING_COLD, boss));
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
    bool const last = boss && PhaseOf(boss) == IccSindragosaPhaseId::Last;
    window.allowLust = last;
    if (!IsRaidDpsBot(botAI->GetBot()))
        return window;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    window.allowAll = target && target->GetEntry() == NPC_SG_ICE_TOMB ? IsSgBurstTomb(botAI, target) : last;
    return window;
}

std::vector<uint32> const& GetSgOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_SG_SINDRAGOSA};
    return bosses;
}

uint8 IccSindragosaResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_FROST; }

bool IccSindragosaFrostWantsMastery(PlayerbotAI* /*botAI*/) { return true; }
}

void AddSC_IccSindragosaBotScripts() { AllowPersonalBurstOnAdds({IccSindragosa::NPC_SG_ICE_TOMB}); }
