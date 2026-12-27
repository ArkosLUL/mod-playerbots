/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionArmor.h"
#include "Creature.h"
#include "HalionCommon.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include <algorithm>
#include <vector>

namespace RsHalion
{
namespace
{
constexpr uint8 EXPOSE_LEAST_POINTS = 4;
constexpr int32 EXPOSE_REFRESH_MS = 3000;

bool SuppliesArmorDebuff(Player* member)
{
    if (member->getClass() == CLASS_WARRIOR)
        return true;

    Pet* pet = member->getClass() == CLASS_HUNTER ? member->GetPet() : nullptr;
    CreatureTemplate const* kind = pet && pet->IsAlive() ? pet->GetCreatureTemplate() : nullptr;
    return kind && kind->family == CREATURE_FAMILY_WORM;
}

bool FallsToThisRogue(Player* bot)
{
    std::vector<Player*> const mates = LivingIn(MembersOf(bot), RealmOf(bot));
    return std::none_of(mates.begin(), mates.end(),
                        [bot](Player* mate)
                        {
                            bool const first = mate->getClass() == CLASS_ROGUE && IsDutyBot(mate) &&
                                               mate->GetGUID() < bot->GetGUID();
                            return first || SuppliesArmorDebuff(mate);
                        });
}
}

Creature* GetHalionExposeTarget(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || bot->getClass() != CLASS_ROGUE || !IsDutyBot(bot) || state->stage == HalionStage::Physical)
        return nullptr;

    HalionMine const* mine = MineOf(bot);
    Creature* dragon = DragonUnit(*state, bot);
    if (!dragon || !mine || mine->hold != HalionHold::None || bot->GetVictim() != dragon ||
        bot->GetComboPoints(dragon) < EXPOSE_LEAST_POINTS || !FallsToThisRogue(bot))
        return nullptr;

    Aura const* exposed = botAI->GetAura("expose armor", dragon);
    bool const lasts = exposed && exposed->GetDuration() > EXPOSE_REFRESH_MS;
    return lasts || botAI->HasAura("sunder armor", dragon) || botAI->HasAura("acid spit", dragon) ? nullptr : dragon;
}
}
