#include "AnubarakActions.h"

#include <vector>

#include "AnubarakDodge.h"
#include "AnubarakHealing.h"
#include "DruidActions.h"
#include "Player.h"
#include "Playerbots.h"

namespace ToCAnubarak
{
namespace
{
bool WalkInAndRes(RaidRows::RaidWalkAction& legs, Player* bot)
{
    Player* dead = GetAnubarakBattleResTarget(bot);
    if (!dead)
        return false;

    if (bot->GetExactDist(dead) > ANUBARAK_BATTLE_RES_REACH || !bot->IsWithinLOSInMap(dead))
        return !IsAnubarakDodgeHeld(bot) && legs.MoveTo(dead, ANUBARAK_BATTLE_RES_REACH - ANUBARAK_SPELL_REACH_MARGIN,
                                                        MovementPriority::MOVEMENT_COMBAT);

    return CastRebirthAction::CastOn(AiOf(bot), dead);
}

bool CastInnervate(Player* bot)
{
    Player* healer = GetAnubarakInnervateTarget(bot);
    return healer && AiOf(bot)->CastSpell("innervate", healer);
}

class AnubarakBattleResSideTankAction : public RaidRows::RaidWalkAction
{
public:
    AnubarakBattleResSideTankAction(PlayerbotAI* botAI, std::string const& name)
        : RaidWalkAction(botAI, name, &WalkInAndRes, false)
    {
    }
    std::vector<NextAction> getPrerequisites() override { return {NextAction("caster form")}; }
};

class AnubarakInnervateHealerAction : public RaidRows::RaidDoAction
{
public:
    AnubarakInnervateHealerAction(PlayerbotAI* botAI, std::string const& name)
        : RaidDoAction(botAI, name, &CastInnervate)
    {
    }
    bool isUseful() override { return GetAnubarakInnervateTarget(bot) != nullptr; }
    std::vector<NextAction> getPrerequisites() override
    {
        ShapeshiftForm const form = bot->GetShapeshiftForm();
        if (form == FORM_NONE || form == FORM_TREE || form == FORM_MOONKIN)
            return {};

        return {NextAction("caster form")};
    }
};
}

RaidRows::RowAction ResSideTank() { return RaidRows::MakeRow<AnubarakBattleResSideTankAction>(); }
RaidRows::RowAction InnervateHealer() { return RaidRows::MakeRow<AnubarakInnervateHealerAction>(); }
}
