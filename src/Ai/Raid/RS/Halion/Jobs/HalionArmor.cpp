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
constexpr int32 EXPOSE_REFRESH_MS = 5000;
constexpr int32 EXPOSE_SAVE_MS = 11000;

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

Creature* DragonToExpose(PlayerbotAI* botAI, int32 fromMs)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || bot->getClass() != CLASS_ROGUE || !IsDutyBot(bot) || state->stage == HalionStage::Physical)
        return nullptr;

    HalionMine const* mine = MineOf(bot);
    Creature* dragon = DragonUnit(*state, bot);
    if (!dragon || !mine || mine->hold != HalionHold::None || bot->GetVictim() != dragon || !FallsToThisRogue(bot))
        return nullptr;

    Aura const* exposed = botAI->GetAura("expose armor", dragon);
    bool const lasts = exposed && exposed->GetDuration() > fromMs;
    return lasts || botAI->HasAura("sunder armor", dragon) || botAI->HasAura("acid spit", dragon) ? nullptr : dragon;
}
}

Creature* GetHalionExposeTarget(PlayerbotAI* botAI)
{
    Creature* dragon = DragonToExpose(botAI, EXPOSE_REFRESH_MS);
    return dragon && botAI->GetBot()->GetComboPoints(dragon) >= EXPOSE_LEAST_POINTS ? dragon : nullptr;
}

bool SavesPointsForExpose(PlayerbotAI* botAI) { return DragonToExpose(botAI, EXPOSE_SAVE_MS) != nullptr; }

bool SavesPointsOverSliceAndDice(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_ROGUE && botAI->HasAura("slice and dice", bot) && SavesPointsForExpose(botAI);
}
}
