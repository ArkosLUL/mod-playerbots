/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesNuclei.h"

#include <algorithm>
#include <cmath>
#include <string>

#include "Creature.h"
#include "DBCStores.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float NUCLEUS_HIT_RANGE = 30.0f;
constexpr float NUCLEUS_HIT_FROM = 28.0f;
constexpr float NUCLEUS_ROOM_MIN_X = 4585.0f;
constexpr float NUCLEUS_ROOM_MIN_Y = 2716.0f;
constexpr float NUCLEUS_ROOM_MAX_Y = 2822.0f;

struct NucleusHit
{
    char const* spell;
    bool bearOnly;
};

constexpr NucleusHit NUCLEUS_HITS[] = {
    {"faerie fire (feral)", true},
    {"avenger's shield", false},
    {"death coil", false},
    {"heroic throw", false},
    {"judgement of light", false},
    {"judgement of wisdom", false},
    {"judgement of justice", false},
    {"icy touch", false},
    {"exorcism", false},
};

bool GrabsBySpell(Player* bot)
{
    return IsTankPlayer(bot) || bot->getClass() == CLASS_DEATH_KNIGHT || bot->getClass() == CLASS_PALADIN;
}

bool InBearForm(Player* bot)
{
    return bot->GetShapeshiftForm() == FORM_BEAR || bot->GetShapeshiftForm() == FORM_DIREBEAR;
}

bool RunesReady(Player* bot, SpellInfo const* info)
{
    SpellRuneCostEntry const* cost =
        info->PowerType == POWER_RUNE ? sSpellRuneCostStore.LookupEntry(info->RuneCostID) : nullptr;
    if (!cost || cost->NoRuneCost())
        return true;

    int32 need[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        need[type] = static_cast<int32>(cost->RuneCost[type]);

    int32 death = 0;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        if (bot->GetRuneCooldown(i))
            continue;

        RuneType const rune = bot->GetCurrentRune(i);
        if (rune == RUNE_DEATH)
            ++death;
        else if (rune < RUNE_DEATH && need[rune] > 0)
            --need[rune];
    }

    for (int32 const left : need)
        death -= std::max(left, 0);

    return death >= 0;
}

char const* ReadyNucleusHit(PlayerbotAI* botAI, Unit* nucleus)
{
    Player* bot = botAI->GetBot();
    for (NucleusHit const& hit : NUCLEUS_HITS)
    {
        if (hit.bearOnly && !InBearForm(bot))
            continue;

        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", hit.spell)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !bot->HasSpell(spellId) || bot->GetSpellHistory()->HasCooldown(spellId) ||
            !IcecrownHelpers::CanPayFor(bot, info) || !RunesReady(bot, info) ||
            info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        bool const reaches = nucleus ? bot->GetExactDist(nucleus) <= bot->GetSpellMaxRangeForTarget(nucleus, info) &&
                                           botAI->CanCastSpell(spellId, nucleus)
                                     : info->GetMaxRange(false, bot) >= NUCLEUS_HIT_RANGE;
        if (reaches)
            return hit.spell;
    }

    return nullptr;
}

bool InNucleusRoom(Creature* nucleus)
{
    return nucleus->GetPositionX() > NUCLEUS_ROOM_MIN_X && nucleus->GetPositionY() > NUCLEUS_ROOM_MIN_Y &&
           nucleus->GetPositionY() < NUCLEUS_ROOM_MAX_Y;
}

Creature* NearestLooseNucleus(BpcState const& st, Player* bot)
{
    Creature* nearest = nullptr;
    for (Creature* nucleus : Resolve(bot, st.nuclei))
        if (nucleus->GetVictim() != bot && InNucleusRoom(nucleus) &&
            (!nearest || bot->GetExactDist2d(nucleus) < bot->GetExactDist2d(nearest)))
            nearest = nucleus;

    return nearest;
}

bool InGrabReach(Player* bot, Creature* nucleus)
{
    return bot->GetExactDist(nucleus) <= NUCLEUS_HIT_RANGE && bot->IsWithinLOSInMap(nucleus);
}
}

bool IsNucleusOwner(BpcState const& st, Player* bot) { return (OwnedBy(st, bot) & BPC_PRINCE_KELESETH) != 0; }

Creature* NucleusGrab(BpcState const& st, Player* bot)
{
    if (!IsNucleusOwner(st, bot) || GrabsBySpell(bot) ||
        bot->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE) >= BPC_NUCLEUS_STACKS)
        return nullptr;

    Creature* nucleus = NearestLooseNucleus(st, bot);
    return nucleus && InGrabReach(bot, nucleus) ? nucleus : nullptr;
}

Creature* NucleusToWalkTo(BpcState const& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsNucleusOwner(st, bot) || bot->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE) >= BPC_NUCLEUS_STACKS ||
        (GrabsBySpell(bot) && !ReadyNucleusHit(botAI, nullptr)))
        return nullptr;

    Creature* empowered = EmpoweredPrince(bot);
    if (empowered && empowered->GetEntry() == NPC_BPC_KELESETH)
        return nullptr;

    Creature* nucleus = NearestLooseNucleus(st, bot);
    if (!nucleus || bot->GetExactDist2d(nucleus) <= NUCLEUS_HIT_FROM ||
        (!GrabsBySpell(bot) && InGrabReach(bot, nucleus)))
        return nullptr;

    return nucleus;
}

Unit* GetBpcNucleusToHit(PlayerbotAI* botAI, char const*& spell)
{
    spell = nullptr;
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsNucleusOwner(*st, bot))
        return nullptr;

    uint32 const stacks = bot->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE);
    if (stacks >= BPC_NUCLEUS_STACKS)
    {
        NoteDerived(bot, "bpc.nucleus", "full");
        return nullptr;
    }

    Creature* nucleus = NearestLooseNucleus(*st, bot);
    if (!nucleus)
    {
        NoteDerived(bot, "bpc.nucleus", "none");
        return nullptr;
    }

    if (bot->GetExactDist(nucleus) > NUCLEUS_HIT_RANGE || !bot->IsWithinLOSInMap(nucleus) || !GrabsBySpell(bot))
        return nullptr;

    spell = ReadyNucleusHit(botAI, nucleus);
    if (!spell)
    {
        NoteDerived(bot, "bpc.nucleus", "cooldown");
        return nullptr;
    }

    if (RaidObs::Active())
        NoteDerived(bot, "bpc.nucleus", "cast " + std::to_string(stacks));

    return nucleus;
}

bool GetBpcNucleusWalk(PlayerbotAI* botAI, Position& spot)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* nucleus = st ? NucleusToWalkTo(*st, botAI) : nullptr;
    if (!nucleus)
        return false;

    float const step = bot->GetExactDist2d(nucleus) - NUCLEUS_HIT_FROM + 1.0f;
    float const angle = bot->GetAngle(nucleus);
    spot.Relocate(bot->GetPositionX() + step * std::cos(angle), bot->GetPositionY() + step * std::sin(angle),
                  bot->GetPositionZ());
    NoteDerived(bot, "bpc.nucleus", "walk");
    return true;
}

bool IsBpcStandIn(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && !IsTankPlayer(bot) && IsNucleusOwner(*st, bot);
}
}
