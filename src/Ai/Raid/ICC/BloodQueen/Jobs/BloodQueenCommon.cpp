/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenCommon.h"

#include <vector>

#include "BloodQueen.h"
#include "BloodQueenState.h"
#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidResistAura.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float LIVE_RANGE = 70.0f;
constexpr float TREANT_HOLD_YD = 32.0f;

constexpr uint32 LUST_LATEST_MS = 280000;
constexpr uint32 VAMPIRE_PEAK_10 = 8;
constexpr uint32 VAMPIRE_PEAK_25 = 16;
}

bool Is25(Player* bot) { return IsRaid25Man(bot); }

bool IsMindControlled(Unit* member) { return member && member->HasAura(SPELL_BQL_UNCONTROLLABLE_FRENZY); }

Creature* QueenUnit(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(BQL_DATA_BLOOD_QUEEN)) : nullptr;
}

IccBqlPhase PhaseOf(Unit* boss)
{
    Creature* queen = boss ? boss->ToCreature() : nullptr;
    if (queen && queen->HasReactState(REACT_PASSIVE))
        return boss->IsLevitating() ? IccBqlPhase::Air : IccBqlPhase::Center;

    return IccBqlPhase::Ground;
}

bool IsFrenzied(Player* member)
{
    return member->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_FRENZIED_BLOODTHIRST, member));
}

bool IsBiteDue(Player* member) { return IsFrenzied(member) && !IsBiteHeld(member); }

bool IsVampire(Player* member)
{
    return member->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_ESSENCE, member)) ||
           member->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_ESSENCE_BITTEN, member)) ||
           IsFrenzied(member);
}

bool IsCarrier(Player* member)
{
    return member->HasAura(SPELL_BQL_SHADOWS_WARNING) || member->HasAura(SPELL_BQL_SHADOWS_TRAIL);
}

bool IsPactWalker(Player* member)
{
    return member->HasAura(SPELL_BQL_PACT) && !IsCarrier(member) && !IsFrenzied(member);
}

bool OnSideDuty(Player* bot) { return IsBiteDue(bot) || IsCarrier(bot) || IsPactWalker(bot); }

IccBqlPhase IccBqlPhaseOf(Player* bot, Unit* boss)
{
    IccBqlPhase const phase = PhaseOf(boss);
    if (RaidObs::Active())
    {
        static char const* const NAMES[] = {"ground", "center", "air"};
        RaidObs::NoteDerived(bot, "bql.phase", NAMES[static_cast<uint8>(phase)]);
    }

    return phase;
}

bool IsBqlLive(PlayerbotAI* botAI) { return GetBqlQueen(botAI) != nullptr; }

bool IsBqlQueenOffGround(PlayerbotAI* botAI)
{
    Creature* queen = GetBqlQueen(botAI);
    return queen && PhaseOf(queen) != IccBqlPhase::Ground;
}

bool IsBqlTreantHeld(PlayerbotAI* botAI)
{
    Creature* queen = GetBqlQueen(botAI);
    if (!queen)
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return queen->GetExactDist2d(ICC_BQL_ROOM_CENTER) > TREANT_HOLD_YD ||
           (target && target->GetExactDist2d(ICC_BQL_ROOM_CENTER) > TREANT_HOLD_YD);
}

Creature* GetBqlQueen(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID ||
        bot->GetExactDist2d(ICC_BQL_ROOM_CENTER) > LIVE_RANGE)
        return nullptr;

    Creature* queen = QueenUnit(bot);
    return queen && queen->IsAlive() && queen->IsInCombat() ? queen : nullptr;
}

RaidBurstWindow IccBloodQueenBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    BqlState const* st = LiveState(botAI);
    uint32 const peak = Is25(botAI->GetBot()) ? VAMPIRE_PEAK_25 : VAMPIRE_PEAK_10;
    window.allowLust = st && st->pullMs &&
                       ((st->vampires >= peak && !IsWhirlAhead(*st)) ||
                        getMSTimeDiff(st->pullMs, getMSTime()) >= LUST_LATEST_MS);
    return window;
}

bool IsBqlLustHeld(PlayerbotAI* botAI) { return IsBqlLive(botAI) && !IccBloodQueenBurstWindow(botAI).allowLust; }

std::vector<uint32> const& GetBqlOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_BQL_BLOOD_QUEEN};
    return bosses;
}

uint8 IccBloodQueenResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_SHADOW; }
}
