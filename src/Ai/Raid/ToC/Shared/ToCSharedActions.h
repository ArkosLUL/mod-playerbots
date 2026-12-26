#ifndef PLAYERBOTS_RAID_TOCACTIONS_SHARED_H
#define PLAYERBOTS_RAID_TOCACTIONS_SHARED_H

#include "Action.h"
#include "AttackAction.h"

inline constexpr float TOC_DRAG_STEP = 5.0f;
inline constexpr float TOC_DRAG_DONE = 12.0f;

class ToCMainTankHoldAction : public AttackAction
{
public:
    ToCMainTankHoldAction(PlayerbotAI* botAI, std::string const name) : AttackAction(botAI, name) {}

protected:
    bool DragBossToAnchor(Unit* boss, Position const& anchor);
};

class ToCTankAction : public ToCMainTankHoldAction
{
public:
    using Hold = bool (*)(ToCTankAction&, Player*);

    ToCTankAction(PlayerbotAI* botAI, std::string const& name, Hold hold)
        : ToCMainTankHoldAction(botAI, name), _hold(hold) {}
    bool Execute(Event /*event*/) override { return _hold(*this, bot); }

    using AttackAction::Attack;
    using ToCMainTankHoldAction::DragBossToAnchor;
    using ToCMainTankHoldAction::MoveTo;

private:
    Hold _hold;
};

#endif
