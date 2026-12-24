/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONPHASETHREEACTIONS_H
#define PLAYERBOTS_RSHALIONPHASETHREEACTIONS_H

#include "AttackAction.h"

class RsHalionEnterPortalAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion enter portal";

    RsHalionEnterPortalAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
