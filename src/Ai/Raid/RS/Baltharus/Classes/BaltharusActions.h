/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSACTIONS_H
#define PLAYERBOTS_RSBALTHARUSACTIONS_H

#include "AttackAction.h"
#include "BaltharusCommon.h"
#include "MovementActions.h"
#include "RSData.h"

class RsBaltharusBrandAction : public MoveAwayFromPlayerWithDebuffAction
{
public:
    static constexpr char const* Name = "rs baltharus brand";

    RsBaltharusBrandAction(PlayerbotAI* botAI)
        : MoveAwayFromPlayerWithDebuffAction(botAI, Name, SPELL_ENERVATING_BRAND,
                                             RsBaltharus::RS_BALTHARUS_BRAND_RANGE) {}
    bool Execute(Event event) override;
};

class RsBaltharusTankPositionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs baltharus tank position";

    RsBaltharusTankPositionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;

private:
    bool HoldAt(Position const& spot, Unit* faceAwayFrom);
};

class RsBaltharusAvoidFrontAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs baltharus avoid front";

    RsBaltharusAvoidFrontAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsBaltharusHealerPositionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs baltharus healer position";

    RsBaltharusHealerPositionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
