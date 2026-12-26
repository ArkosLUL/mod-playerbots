#include "ToCSharedHelpers.h"

#include <algorithm>

#include "CellImpl.h"
#include "Playerbots.h"
#include "Creature.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "Player.h"
#include "RaidDefensive.h"
#include "RaidFight.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Unit.h"

namespace TrialOfTheCrusaderHelpers
{
namespace
{
class CreaturesOfEntrySetInRange
{
public:
    CreaturesOfEntrySetInRange(WorldObject const* object, ToCEntrySet const& entries, float maxRange)
        : _object(object), _entries(entries), _range(maxRange)
    {
    }

    bool operator()(Unit* unit) const
    {
        return _entries.Contains(unit->GetEntry()) && _object->IsWithinDist(unit, _range, false);
    }

private:
    WorldObject const* _object;
    ToCEntrySet const& _entries;
    float _range;
};
}

ToCEntrySet::ToCEntrySet(std::vector<uint32> const& entries)
{
    if (entries.empty())
        return;

    auto const [low, high] = std::minmax_element(entries.begin(), entries.end());
    _base = *low;
    _bits.assign(static_cast<size_t>(*high - *low) + 1, false);
    for (uint32 entry : entries)
        _bits[entry - _base] = true;
}

void GetCreatureListWithEntriesInGrid(WorldObject const* origin, std::vector<Creature*>& creatures,
                                      ToCEntrySet const& entries, float radius)
{
    CreaturesOfEntrySetInRange check(origin, entries, radius);
    Acore::CreatureListSearcher<CreaturesOfEntrySetInRange> searcher(origin, creatures, check);
    Cell::VisitObjects(origin, searcher, radius);
}

bool IsToCTank(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

std::vector<Player*> ToCFighters(Player* bot)
{
    return bot->GetGroup() || !bot->IsAlive() ? RaidRows::LivingRaiders(bot) : std::vector<Player*>{bot};
}

Aura* ToCAura(Unit const* unit, uint32 spellId)
{
    return unit ? unit->GetAura(sSpellMgr->GetSpellIdForDifficulty(spellId, unit)) : nullptr;
}

bool ToCCanPayFor(Player* bot, SpellInfo const* info)
{
    return info->PowerType >= static_cast<uint32>(MAX_POWERS) ||
           static_cast<int32>(bot->GetPower(Powers(info->PowerType))) >=
               info->CalcPowerCost(bot, info->GetSchoolMask());
}

bool PressToCDefensive(Player* bot, RaidPersonalPick const& pick)
{
    if (!pick)
        return false;

    bot->InterruptNonMeleeSpells(false);
    PlayerbotAI* botAI = GET_PLAYERBOT_AI(bot);
    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

ObjectGuid ToCGroupGuid(Player* bot)
{
    Group* group = bot ? bot->GetGroup() : nullptr;
    return group ? group->GetGUID() : ObjectGuid::Empty;
}

uint32 ToCInstanceId(Player* bot)
{
    return bot ? bot->GetInstanceId() : 0;
}

}
