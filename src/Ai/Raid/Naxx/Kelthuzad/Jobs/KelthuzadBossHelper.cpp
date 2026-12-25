/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadBossHelper.h"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <utility>
#include <vector>

#include "CharmInfo.h"
#include "Group.h"
#include "KelthuzadSpellIds.h"
#include "NaxxSpellIds.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Spell.h"
#include "SpellInfo.h"

bool KelthuzadBossHelper::CanCycloneChained(Player* druid)
{
    return druid && druid->IsClass(CLASS_DRUID) && GET_PLAYERBOT_AI(druid) &&
           druid->HasSpell(NaxxSpellIds::Cyclone);
}

bool KelthuzadBossHelper::IsGuardian(Unit* unit) const
{
    if (!unit)
        return false;
    if (Creature* c = unit->ToCreature())
        if (c->GetEntry() == NPC_GUARDIAN_OF_ICECROWN)
            return true;
    return botAI->EqualLowercaseName(unit->GetName(), "guardian of icecrown");
}

bool KelthuzadBossHelper::IsShadowFissure(Unit* unit) const
{
    if (!unit)
        return false;
    if (Creature* c = unit->ToCreature())
        if (c->GetEntry() == NPC_SHADOW_FISSURE)
            return true;
    return botAI->EqualLowercaseName(unit->GetName(), "shadow fissure");
}

bool KelthuzadBossHelper::IsAddActive(Unit* unit) const
{
    return unit && (unit->IsInCombat() || unit->GetVictim() || unit->isMoving());
}

bool KelthuzadBossHelper::UpdateBossAI()
{
    _unit = ObjectAccessor::GetUnit(*bot, _unitGuid);
    if (!bot->IsInCombat())
    {
        Reset();
    }
    if (_unitGuid && (!_unit || !_unit->IsAlive()))
    {
        Reset();
    }
    if (!_unit)
    {
        _unit = AI_VALUE2(Unit*, "find target", "kel'thuzad");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
    }
    return _unit != nullptr;
}

bool KelthuzadBossHelper::IsBossCastingAny(std::initializer_list<uint32> spellIds) const
{
    if (!_unit)
    {
        return false;
    }

    if (Spell* spell = _unit->GetCurrentSpell(CURRENT_GENERIC_SPELL))
    {
        return NaxxSpellIds::MatchesAnySpellId(spell->GetSpellInfo(), spellIds);
    }
    return false;
}

uint32 KelthuzadBossHelper::GetRangedCount() const
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return 0;
    }

    uint32 count = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member)
        {
            continue;
        }

        if (PlayerbotAI::IsRanged(member))
        {
            ++count;
        }
    }
    return count;
}

uint32 KelthuzadBossHelper::GetMeleeDpsIndex(Player* player) const
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return 0;
    }

    uint32 index = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member)
        {
            continue;
        }

        if (PlayerbotAI::IsRanged(member) || PlayerbotAI::IsTank(member))
        {
            continue;
        }

        if (member == player)
        {
            return index;
        }
        ++index;
    }
    return 0;
}

uint32 KelthuzadBossHelper::GetMeleeDpsCount() const
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return 0;
    }

    uint32 count = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member)
        {
            continue;
        }

        if (!PlayerbotAI::IsRanged(member) && !PlayerbotAI::IsTank(member))
        {
            ++count;
        }
    }
    return count;
}

void KelthuzadBossHelper::ClampToRoom(float& x, float& y, float minRadius, float maxRadius) const
{
    float dx = x - center.first;
    float dy = y - center.second;
    float r2 = dx * dx + dy * dy;
    if (r2 < 0.0001f)
    {
        x = center.first + minRadius;
        y = center.second;
        return;
    }

    float r = std::sqrt(r2);
    float clamped = std::clamp(r, minRadius, maxRadius);
    x = center.first + dx / r * clamped;
    y = center.second + dy / r * clamped;
}

bool KelthuzadBossHelper::IsWithinRoom(WorldObject const* obj, float maxRadius) const
{
    return obj && obj->GetDistance2d(center.first, center.second) <= maxRadius;
}

bool KelthuzadBossHelper::RecallControlledPetsToBot(float leashRadius, float followDist)
{
    bool recalled = false;

    auto RecallUnit = [&](Unit* u)
    {
        if (!u)
            return;

        Creature* creature = u->ToCreature();
        if (!creature)
            return;

        if (creature->IsTotem())
            return;

        if (creature->GetDistance2d(center.first, center.second) <= leashRadius)
            return;

        creature->AttackStop();

        if (CharmInfo* charm = creature->GetCharmInfo())
        {
            charm->SetIsCommandAttack(false);
            charm->SetIsAtStay(false);
            charm->SetIsFollowing(true);
            charm->SetIsCommandFollow(true);
            charm->SetIsReturning(false);
        }

        creature->GetMotionMaster()->MoveFollow(bot, followDist, M_PI);
        recalled = true;
    };

    RecallUnit(bot->GetPet());

    for (Unit::ControlSet::const_iterator itr = bot->m_Controlled.begin(); itr != bot->m_Controlled.end(); ++itr)
    {
        RecallUnit(*itr);
    }

    return recalled;
}

std::pair<float, float> KelthuzadBossHelper::GetAssistTankHoldPosition() const
{
    float x = assist_tank_pos.first;
    float y = assist_tank_pos.second;
    ClampToRoom(x, y, ROOM_MIN_RADIUS, TANK_HOLD_MAX_RADIUS);
    return {x, y};
}

std::pair<float, float> KelthuzadBossHelper::GetMainTankHoldPosition() const
{
    float x = tank_pos.first;
    float y = tank_pos.second;
    ClampToRoom(x, y, ROOM_MIN_RADIUS, TANK_HOLD_MAX_RADIUS);
    return {x, y};
}

void KelthuzadBossHelper::ComputeRangedSpreadPosition(uint32 index, uint32 total, float& outX, float& outY) const
{
    if (total == 0)
    {
        outX = center.first;
        outY = center.second;
        return;
    }

    float tankAngle = std::atan2(tank_pos.second - center.second, tank_pos.first - center.first);
    uint32 nOuter = std::min<uint32>(total, 12);

    float angle;
    float radius;
    if (index < nOuter)
    {
        angle = tankAngle + float(M_PI) / 12.0f + 2.0f * float(M_PI) * float(index) / float(nOuter);
        radius = ROOM_MAX_RADIUS;
    }
    else
    {
        // +-90/+-150 first (far from MT); +-30 are last-resort slots ~8.6y from the MT.
        static constexpr float innerOffsetsDeg[6] = {90.0f, -90.0f, 150.0f, -150.0f, 30.0f, -30.0f};
        angle = tankAngle + innerOffsetsDeg[(index - nOuter) % 6] * float(M_PI) / 180.0f;
        radius = 14.0f;
    }

    outX = center.first + std::cos(angle) * radius;
    outY = center.second + std::sin(angle) * radius;
    ClampToRoom(outX, outY);
}

bool KelthuzadBossHelper::ComputeMeleeSpreadPosition(uint32 index, uint32 total, float& outX, float& outY)
{
    Unit* boss = GetBoss();
    if (!boss || total == 0)
    {
        return false;
    }

    Player* mainTank = nullptr;
    if (Group* group = bot->GetGroup())
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && member->IsAlive() && PlayerbotAI::IsMainTank(member))
            {
                mainTank = member;
                break;
            }
        }
    }

    float refAngle = mainTank ? boss->GetAngle(mainTank) : boss->GetAngle(tank_pos.first, tank_pos.second);

    float maxR = std::max(5.0f, bot->GetMeleeRange(boss) - 0.5f);
    float r = std::clamp(boss->GetCombatReach() + 1.0f, 5.0f, maxR);

    float phi = std::max(100.0f * float(M_PI) / 180.0f, 2.0f * std::asin(std::min(1.0f, 5.5f / r)));
    float arcWidth = 2.0f * float(M_PI) - 2.0f * phi;

    float angle;
    if (total == 1 || arcWidth <= 0.0f)
    {
        angle = refAngle + float(M_PI);
    }
    else
    {
        angle = refAngle + phi + arcWidth * float(index % total) / float(total - 1);
    }

    outX = boss->GetPositionX() + std::cos(angle) * r;
    outY = boss->GetPositionY() + std::sin(angle) * r;
    ClampToRoom(outX, outY);
    return true;
}

bool KelthuzadBossHelper::ComputeEscapeFromPoint(float hx, float hy, float safeDist, float& outX, float& outY)
{
    float dirX = bot->GetPositionX() - hx;
    float dirY = bot->GetPositionY() - hy;
    float len = std::sqrt(dirX * dirX + dirY * dirY);
    if (len < 0.001f)
    {
        dirX = bot->GetPositionX() - center.first;
        dirY = bot->GetPositionY() - center.second;
        len = std::sqrt(dirX * dirX + dirY * dirY);
    }
    if (len < 0.001f)
    {
        dirX = 1.0f;
        dirY = 0.0f;
        len = 1.0f;
    }

    float dx = hx + dirX / len * (safeDist + 1.0f);
    float dy = hy + dirY / len * (safeDist + 1.0f);
    ClampToRoom(dx, dy);
    if (std::sqrt((dx - hx) * (dx - hx) + (dy - hy) * (dy - hy)) >= safeDist)
    {
        outX = dx;
        outY = dy;
        return true;
    }

    float botDx = bot->GetPositionX() - center.first;
    float botDy = bot->GetPositionY() - center.second;
    float r = std::clamp(std::sqrt(botDx * botDx + botDy * botDy), ROOM_MIN_RADIUS, ROOM_MAX_RADIUS);
    float theta = std::atan2(botDy, botDx);
    float hazardTheta = std::atan2(hy - center.second, hx - center.first);
    float diff = theta - hazardTheta;
    while (diff > float(M_PI))
    {
        diff -= 2.0f * float(M_PI);
    }
    while (diff < -float(M_PI))
    {
        diff += 2.0f * float(M_PI);
    }
    float awaySign = diff >= 0.0f ? 1.0f : -1.0f;

    for (uint32 k = 1; k <= 8; ++k)
    {
        for (float sign : {awaySign, -awaySign})
        {
            float candTheta = theta + sign * float(k) * float(M_PI) / 12.0f;
            float cx = center.first + std::cos(candTheta) * r;
            float cy = center.second + std::sin(candTheta) * r;
            if (std::sqrt((cx - hx) * (cx - hx) + (cy - hy) * (cy - hy)) >= safeDist)
            {
                outX = cx;
                outY = cy;
                return true;
            }
        }
    }
    return false;
}

Player* KelthuzadBossHelper::GetPlayerWithAura(uint32 spellId)
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return nullptr;
    }
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive())
        {
            continue;
        }
        if (member->HasAura(spellId))
        {
            return member;
        }
    }
    return nullptr;
}

bool KelthuzadBossHelper::HasDetonateMana(Player* player)
{
    if (!player)
    {
        return false;
    }
    return player->HasAura(NaxxSpellIds::DetonateMana);
}

bool KelthuzadBossHelper::HasChains(Player* player)
{
    if (!player)
    {
        return false;
    }
    return player->HasAura(NaxxSpellIds::ChainsOfKelthuzad);
}

std::vector<Unit*> KelthuzadBossHelper::GetGuardians() const
{
    std::vector<Unit*> guardians;
    GuidVector targets = context->GetValue<GuidVector>("possible targets")->Get();
    for (ObjectGuid const& guid : targets)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
        {
            continue;
        }

        if (!IsGuardian(unit))
        {
            continue;
        }

        if (unit->GetDistance2d(center.first, center.second) > (ROOM_MAX_RADIUS + 4.0f))
        {
            continue;
        }

        guardians.push_back(unit);
    }

    return guardians;
}

bool KelthuzadBossHelper::AllGuardiansOnAssistTank(Player* assistTank) const
{
    if (!assistTank)
    {
        return true;
    }

    std::vector<Unit*> guardians = GetGuardians();
    if (guardians.empty())
    {
        return true;
    }

    for (Unit* g : guardians)
    {
        if (!g)
        {
            continue;
        }

        if (g->GetVictim() != assistTank)
        {
            return false;
        }
    }
    return true;
}

Unit* KelthuzadBossHelper::GetGuardianToPickup(Player* assistTank) const
{
    if (!assistTank)
    {
        return nullptr;
    }

    std::vector<Unit*> guardians = GetGuardians();
    if (guardians.empty())
    {
        return nullptr;
    }

    Unit* best = nullptr;
    float bestDist = std::numeric_limits<float>::max();
    for (Unit* g : guardians)
    {
        if (!g)
        {
            continue;
        }

        if (g->GetVictim() == assistTank)
        {
            continue;
        }

        float d = assistTank->GetDistance2d(g);
        if (!best || d < bestDist)
        {
            best = g;
            bestDist = d;
        }
    }
    if (!best)
    {
        for (Unit* g : guardians)
        {
            float d = assistTank->GetDistance2d(g);
            if (!best || d < bestDist)
            {
                best = g;
                bestDist = d;
            }
        }
    }

    return best;
}

Unit* KelthuzadBossHelper::GetGuardian()
{
    GuidVector targets = context->GetValue<GuidVector>("possible targets")->Get();
    for (auto i = targets.begin(); i != targets.end(); ++i)
    {
        Unit* unit = botAI->GetUnit(*i);
        if (!unit)
        {
            continue;
        }
        if (IsGuardian(unit))
        {
            return unit;
        }
    }
    return nullptr;
}

Unit* KelthuzadBossHelper::GetGuardianForAssistTank(Player* assistTank)
{
    if (!assistTank)
    {
        return nullptr;
    }

    GuidVector targets = context->GetValue<GuidVector>("possible targets")->Get();
    Unit* best = nullptr;
    float bestScore = std::numeric_limits<float>::max();

    for (ObjectGuid const& guid : targets)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
        {
            continue;
        }

        if (!IsGuardian(unit))
        {
            continue;
        }
        if (unit->GetDistance2d(center.first, center.second) > (ROOM_MAX_RADIUS + 4.0f))
        {
            continue;
        }

        Player* victimPlayer = unit->GetVictim() ? unit->GetVictim()->ToPlayer() : nullptr;
        bool victimIsAssistTank = victimPlayer && PlayerbotAI::IsAssistTank(victimPlayer);

        float score = unit->GetDistance2d(assistTank);
        if (victimIsAssistTank)
        {
            score += 1000.0f;
        }

        if (!best || score < bestScore)
        {
            best = unit;
            bestScore = score;
        }
    }

    return best;
}

Unit* KelthuzadBossHelper::GetNearestShadowFissure()
{
    Unit* nearest = nullptr;
    float bestDist = std::numeric_limits<float>::max();
    GuidVector units = *context->GetValue<GuidVector>("nearest triggers");
    for (ObjectGuid const& guid : units)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!IsShadowFissure(unit))
        {
            continue;
        }

        float dist = bot->GetDistance2d(unit);
        if (!nearest || dist < bestDist)
        {
            nearest = unit;
            bestDist = dist;
        }
    }
    return nearest;
}

bool KelthuzadBossHelper::IsNearShadowFissure(float x, float y, float radius)
{
    GuidVector units = *context->GetValue<GuidVector>("nearest triggers");
    for (ObjectGuid const& guid : units)
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!IsShadowFissure(unit))
        {
            continue;
        }

        if (unit->GetDistance2d(x, y) < radius)
        {
            return true;
        }
    }
    return false;
}
