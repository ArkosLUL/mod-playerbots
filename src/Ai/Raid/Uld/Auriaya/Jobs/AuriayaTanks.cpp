/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AuriayaTanks.h"

#include "AiObjectContext.h"
#include "DBCStores.h"
#include "EncounterHelpers.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "SharedDefines.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

#include <algorithm>
#include <vector>

using namespace EncounterHelpers;

namespace UldAuriaya
{
namespace
{
struct TankBrace
{
    uint32 spellId;
    char const* name;
};

constexpr TankBrace STRONGEST_FIRST[] = {
    {871, "shield wall"},
    {12975, "last stand"},
    {498, "divine protection"},
    {61336, "survival instincts"},
    {22812, "barkskin"},
    {48792, "icebound fortitude"},
    {55233, "vampiric blood"},
};

bool RunesReady(Player* bot, SpellInfo const* info)
{
    SpellRuneCostEntry const* cost = sSpellRuneCostStore.LookupEntry(info->RuneCostID);
    if (!cost)
        return true;

    int32 ready[NUM_RUNE_TYPES] = {};
    for (uint8 i = 0; i < MAX_RUNES; ++i)
        if (!bot->GetRuneCooldown(i))
            ++ready[bot->GetCurrentRune(i)];

    int32 death = ready[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        death -= std::max(0, static_cast<int32>(cost->RuneCost[type]) - ready[type]);

    return death >= 0;
}

bool CanPayBrace(Player* bot, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info)
        return false;

    if (info->PowerType >= MAX_POWERS)
        return true;

    if (info->PowerType == POWER_RUNE)
        return RunesReady(bot, info);

    return info->CalcPowerCost(bot, info->GetSchoolMask()) <=
           static_cast<int32>(bot->GetPower(Powers(info->PowerType)));
}

bool IsInBearForm(Player* bot)
{
    ShapeshiftForm const form = bot->GetShapeshiftForm();
    return form == FORM_BEAR || form == FORM_DIREBEAR;
}
}

Unit* GetAuriayaLooseSentry(PlayerbotAI* botAI, Player* tank)
{
    enum LooseRank
    {
        ON_NON_TANK,
        OUT_OF_COMBAT,
        ON_OTHER_TANK,
        NOT_LOOSE
    };
    static char const* const rankNames[] = {"dps", "free", "tank", "none"};

    Unit* pick = nullptr;
    LooseRank pickRank = NOT_LOOSE;
    float pickDistance = 0.0f;
    for (Unit* sentry : CollectPossibleTargetsByEntry(botAI->GetBot(), NPC_AURIAYA_SANCTUM_SENTRY))
    {
        Unit* victim = sentry->GetVictim();
        if (victim == tank)
            continue;

        LooseRank rank = ON_NON_TANK;
        if (!victim || !sentry->IsInCombat())
            rank = OUT_OF_COMBAT;
        else if (Player* player = victim->ToPlayer(); player && PlayerbotAI::IsTank(player))
            rank = ON_OTHER_TANK;

        float const distance = tank->GetExactDist2d(sentry);
        if (rank < pickRank || (rank == pickRank && distance < pickDistance))
        {
            pick = sentry;
            pickRank = rank;
            pickDistance = distance;
        }
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(botAI->GetBot(), "auriaya.sentry", rankNames[pickRank]);

    return pick;
}

bool InAuriayaSentryTauntReach(Player* tank, Unit* sentry)
{
    return tank->GetExactDist2d(sentry) <= ULDUAR_AURIAYA_SENTRY_TAUNT_REACH && tank->IsWithinLOSInMap(sentry);
}

bool GetAuriayaSentryTauntSpot(Player* tank, Unit* sentry, Position& out)
{
    G3D::Vector3 const at(sentry->GetPositionX(), sentry->GetPositionY(), sentry->GetPositionZ());
    PathGenerator path(tank);
    path.CalculatePath(at.x, at.y, at.z, false);

    // a point below the floor gives a player a straight line that also counts as a normal path
    if (!(path.GetPathType() & PATHFIND_NORMAL) || (path.GetPathType() & PATHFIND_NOT_USING_PATH) ||
        path.GetPath().size() < 2)
        return false;

    if (tank->GetExactDist2d(sentry) > ULDUAR_AURIAYA_SENTRY_TAUNT_REACH)
        path.ShortenPathUntilDist(at, ULDUAR_AURIAYA_SENTRY_TAUNT_WALK);

    G3D::Vector3 const& end = path.GetPath().back();
    if (end.z < ULDUAR_AURIAYA_AXIS_Z_PATHING_ISSUE_DETECT)
        return false;

    out.Relocate(end.x, end.y, end.z);
    return true;
}

Unit* GetAuriayaOffTankSentry(Player* bot)
{
    Player* offTank = GetGroupAssistTank(bot, 0);
    if (!offTank || !offTank->IsInMap(bot))
        return nullptr;

    Unit* victim = offTank->GetVictim();
    if (victim && victim->IsAlive() && victim->GetEntry() == NPC_AURIAYA_SANCTUM_SENTRY)
        return victim;

    return GET_PLAYERBOT_AI(offTank) ? GetAuriayaOffTankHoldSentry(offTank) : nullptr;
}

Unit* GetAuriayaOffTankHoldSentry(Player* tank)
{
    Unit* pick = nullptr;
    bool pickOnTank = false;
    float pickDistance = 0.0f;
    for (Unit* sentry : CollectPossibleTargetsByEntry(tank, NPC_AURIAYA_SANCTUM_SENTRY))
    {
        Unit* victim = sentry->GetVictim();
        if (!victim || !sentry->IsInCombat())
            continue;

        bool const onTank = victim == tank;
        float const distance = tank->GetExactDist2d(sentry);
        if (!pick || (onTank && !pickOnTank) || (onTank == pickOnTank && distance < pickDistance))
        {
            pick = sentry;
            pickOnTank = onTank;
            pickDistance = distance;
        }
    }

    return pick;
}

bool AuriayaOffTankHoldsSentries(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return IsAuriayaEngaged(botAI) && PlayerbotAI::IsAssistTankOfIndex(bot, 0, true) &&
           !CollectPossibleTargetsByEntry(bot, NPC_AURIAYA_SANCTUM_SENTRY).empty();
}

bool AuriayaMainTankAlone(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return PlayerbotAI::IsMainTank(bot) && IsAuriayaEngaged(botAI) && !GetGroupAssistTank(bot, 0);
}

Unit* GetAuriayaMainTankSentry(Player* tank)
{
    std::vector<Unit*> const sentries = CollectPossibleTargetsByEntry(tank, NPC_AURIAYA_SANCTUM_SENTRY);
    auto const held = std::count_if(sentries.begin(), sentries.end(),
                                    [tank](Unit* sentry) { return sentry->GetVictim() == tank; });

    Unit* pick = nullptr;
    float pickDistance = ULDUAR_AURIAYA_MAINTANK_TAUNT_REACH;
    if (held < ULDUAR_AURIAYA_MAINTANK_MAX_SENTRIES)
    {
        for (Unit* sentry : sentries)
        {
            Unit* victim = sentry->GetVictim();
            if (!victim || victim == tank || !sentry->IsInCombat())
                continue;

            if (Player* player = victim->ToPlayer(); player && PlayerbotAI::IsTank(player))
                continue;

            float const distance = tank->GetExactDist2d(sentry);
            if (distance <= pickDistance && tank->IsWithinLOSInMap(sentry))
            {
                pick = sentry;
                pickDistance = distance;
            }
        }
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(tank, "auriaya.sentry",
                             pick ? "dps" : held >= ULDUAR_AURIAYA_MAINTANK_MAX_SENTRIES ? "full" : "none");

    return pick;
}

bool IsAuriayaSentryTauntDue(PlayerbotAI* botAI, Player* bot)
{
    if (!PlayerbotAI::IsTank(bot))
        return false;

    if (!IsAuriayaEngaged(botAI))
        return false;

    if (!PlayerbotAI::IsAssistTankOfIndex(bot, 0, true))
        return false;

    Unit* sentry = GetAuriayaLooseSentry(botAI, bot);
    if (!sentry)
        return false;

    return !InAuriayaSentryTauntReach(bot, sentry) || EncounterHelpers::ClassTauntReady(botAI);
}

bool IsAuriayaOffTankTargetDue(PlayerbotAI* botAI, Player* bot)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    if (!AuriayaOffTankHoldsSentries(botAI))
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (target && target->IsAlive() && target->GetEntry() == NPC_AURIAYA_SANCTUM_SENTRY)
        return false;

    return GetAuriayaOffTankHoldSentry(bot) != nullptr;
}

bool IsAuriayaMainTankSentryDue(PlayerbotAI* botAI, Player* bot)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    if (!AuriayaMainTankAlone(botAI))
        return false;

    if (AI_VALUE(Unit*, "current target") != GetAuriaya(botAI))
        return true;

    return EncounterHelpers::ClassTauntReady(botAI) && GetAuriayaMainTankSentry(bot);
}

bool IsAuriayaBearFormDue(Player* bot)
{
    return bot->getClass() == CLASS_DRUID && PlayerbotAI::IsTank(bot) && !IsInBearForm(bot);
}

bool IsAuriayaPrePullBearFormDue(Player* bot)
{
    return IsAuriayaBearFormDue(bot) && !bot->IsInCombat() && !bot->IsMounted() && bot->IsStandState() &&
           bot->GetPowerPct(POWER_MANA) >= sPlayerbotAIConfig.HighMana &&
           bot->GetExactDist(ULDUAR_AURIAYA_MAINTANK_SPOTS[0]) <= ULDUAR_AURIAYA_FORM_UP_RADIUS;
}

bool AuriayaTankInBearForm(PlayerbotAI* botAI) { return IsInBearForm(botAI->GetBot()); }

bool AuriayaTankOutOfForm(PlayerbotAI* botAI) { return IsAuriayaBearFormDue(botAI->GetBot()); }

uint32 PickAuriayaOffTankBrace(PlayerbotAI* botAI, Player* bot)
{
    TankBrace const* pick = nullptr;
    for (TankBrace const& brace : STRONGEST_FIRST)
    {
        if (!botAI->CanCastSpell(brace.spellId, bot) || !CanPayBrace(bot, brace.spellId))
            continue;

        pick = &brace;
        break;
    }

    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "auriaya.brace", pick ? pick->name : "none");

    return pick ? pick->spellId : 0;
}

bool IsAuriayaOffTankBraceDue(PlayerbotAI* botAI, Player* bot)
{
    if (!PlayerbotAI::IsAssistTankOfIndex(bot, 0, true) || !IsAuriayaEngaged(botAI) ||
        RunningTankDefensive(bot, true, ULDUAR_AURIAYA_BRACE_LEAD_MS))
        return false;

    bool coming = false;
    for (Unit* sentry : CollectPossibleTargetsByEntry(bot, NPC_AURIAYA_SANCTUM_SENTRY))
    {
        float const distance = bot->GetExactDist2d(sentry);
        if (sentry->GetVictim() == bot && distance <= ULDUAR_AURIAYA_SENTRY_CONTACT)
            return false;

        coming = coming || distance <= ULDUAR_AURIAYA_BRACE_RANGE;
    }

    return coming && PickAuriayaOffTankBrace(botAI, bot);
}
}
