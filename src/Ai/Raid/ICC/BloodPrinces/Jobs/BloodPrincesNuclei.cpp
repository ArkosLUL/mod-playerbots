/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesNuclei.h"

#include <cmath>
#include <string>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"

using namespace EncounterHelpers;

namespace IccBloodPrinces
{
namespace
{
constexpr float NUCLEUS_TAUNT_FROM = 28.0f;

bool GrabsByTaunt(Player* bot)
{
    return IsTankPlayer(bot) || bot->getClass() == CLASS_DEATH_KNIGHT || bot->getClass() == CLASS_PALADIN;
}

bool IsNucleusOwner(BpcState const& st, Player* bot) { return (OwnedBy(st, bot) & BPC_PRINCE_KELESETH) != 0; }

Creature* NearestLooseNucleus(BpcState const& st, Player* bot)
{
    Creature* nearest = nullptr;
    for (Creature* nucleus : Resolve(bot, st.nuclei))
        if (nucleus->GetVictim() != bot &&
            nucleus->GetExactDist2d(ICC_BPC_ROOM_CENTER) <= BPC_ROOM_RADIUS + 10.0f &&
            (!nearest || bot->GetExactDist2d(nucleus) < bot->GetExactDist2d(nearest)))
            nearest = nucleus;

    return nearest;
}
}

Creature* NucleusGrab(BpcState const& st, Player* bot)
{
    if (!IsNucleusOwner(st, bot) || GrabsByTaunt(bot) ||
        bot->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE) >= BPC_NUCLEUS_STACKS)
        return nullptr;

    Creature* nucleus = NearestLooseNucleus(st, bot);
    return nucleus && bot->GetExactDist(nucleus) <= TAUNT_RANGE && bot->IsWithinLOSInMap(nucleus) ? nucleus : nullptr;
}

Creature* NucleusToWalkTo(BpcState const& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsNucleusOwner(st, bot) || bot->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE) >= BPC_NUCLEUS_STACKS ||
        (GrabsByTaunt(bot) && !ClassTauntReady(botAI)))
        return nullptr;

    Creature* empowered = EmpoweredPrince(bot);
    if (empowered && empowered->GetEntry() == NPC_BPC_KELESETH)
        return nullptr;

    Creature* nucleus = NearestLooseNucleus(st, bot);
    return nucleus && bot->GetExactDist2d(nucleus) > NUCLEUS_TAUNT_FROM ? nucleus : nullptr;
}

Unit* GetBpcNucleusToTaunt(PlayerbotAI* botAI)
{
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

    if (bot->GetExactDist(nucleus) > TAUNT_RANGE || !bot->IsWithinLOSInMap(nucleus) || !GrabsByTaunt(bot))
        return nullptr;

    if (!ClassTauntReady(botAI))
    {
        NoteDerived(bot, "bpc.nucleus", "cooldown");
        return nullptr;
    }

    if (RaidObs::Active())
        NoteDerived(bot, "bpc.nucleus", "taunt " + std::to_string(stacks));

    return nucleus;
}

bool GetBpcNucleusWalk(PlayerbotAI* botAI, Position& spot)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* nucleus = st ? NucleusToWalkTo(*st, botAI) : nullptr;
    if (!nucleus)
        return false;

    float const step = bot->GetExactDist2d(nucleus) - NUCLEUS_TAUNT_FROM + 1.0f;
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
