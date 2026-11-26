/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaGauntletBlades.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "SindragosaGauntletState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr float BLADE_RADIUS = 12.0f;
constexpr float BLADE_TRIGGER = BLADE_RADIUS + 0.5f;
constexpr float BLADE_CLEAR = 14.5f;
static_assert(BLADE_CLEAR >= BLADE_RADIUS + 2.0f, "a dodge must clear the whirl with room to park");
constexpr float BLADE_SWEEP = 25.0f;
constexpr float FREE_RANGE = 30.0f;

bool NearBlade(GauntletState const& st, Position const& pos, float reach)
{
    return std::any_of(st.blades.begin(), st.blades.end(),
                       [&](Position const& blade) { return blade.GetExactDist2d(pos) < reach; });
}

char const* FreeSpell(Player* member, Unit* rooted, bool nova)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI)
        return nullptr;

    if (member->getClass() == CLASS_PALADIN && memberAI->CanCastSpell("hand of freedom", rooted))
        return "hand of freedom";

    if (nova && member->getClass() == CLASS_PRIEST && memberAI->CanCastSpell("dispel magic", rooted))
        return "dispel magic";

    return nullptr;
}
}

bool IsSgGauntletInBlade(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    bool const inside = NearBlade(*st, bot->GetPosition(), BLADE_TRIGGER);
    if (!inside)
        NoteDerived(bot, "sg.gauntlet.dodge", "none");

    return inside;
}

bool FindSgGauntletDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    GauntletState const* st = LiveGauntlet(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    std::vector<HazardCircle> hazards;
    for (Position const& blade : st->blades)
        hazards.emplace_back(blade, BLADE_CLEAR);

    bool melee = false;
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Position const found = StepClearOf(bot, target, hazards, BLADE_SWEEP, melee);
    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "sg.gauntlet.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "sg.gauntlet.dodge", melee ? "melee" : "clear");
    spot = found;
    return true;
}

bool IsSgGauntletBladeReachHeld(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
    if (!st || st->blades.empty())
        return false;

    Player* bot = botAI->GetBot();
    if (PlayerbotAI::IsRanged(bot) && !IsTankPlayer(bot))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return target && NearBlade(*st, target->GetPosition(), BLADE_CLEAR);
}

Unit* GetSgGauntletFreeTarget(PlayerbotAI* botAI, std::string& spell)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || (bot->getClass() != CLASS_PALADIN && bot->getClass() != CLASS_PRIEST))
        return nullptr;

    if (!st->blades.empty())
    {
        std::vector<Player*> const members = MembersOnMap(bot);
        for (Player* rooted : members)
        {
            bool const nova = rooted->HasAura(SPELL_SG_GAUNTLET_FROST_NOVA);
            if ((!nova && !rooted->HasAura(SPELL_SG_GAUNTLET_WEB)) || rooted->HasAura(SPELL_SG_HAND_OF_FREEDOM) ||
                !NearBlade(*st, rooted->GetPosition(), BLADE_TRIGGER))
                continue;

            Player* elected = nullptr;
            char const* electedSpell = nullptr;
            float electedDistance = 0.0f;
            for (Player* member : members)
            {
                float const distance = member->GetExactDist(rooted);
                if (!IsDutyBot(member) || distance > FREE_RANGE || (elected && distance >= electedDistance))
                    continue;

                char const* name = FreeSpell(member, rooted, nova);
                if (!name || !member->IsWithinLOSInMap(rooted))
                    continue;

                elected = member;
                electedSpell = name;
                electedDistance = distance;
            }

            if (elected == bot)
            {
                NoteDerived(bot, "sg.gauntlet.free", electedSpell);
                spell = electedSpell;
                return rooted;
            }
        }
    }

    NoteDerived(bot, "sg.gauntlet.free", "none");
    return nullptr;
}
}
