/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDVEZAXBURST_H
#define PLAYERBOTS_ULDVEZAXBURST_H

#include <string>
#include <unordered_map>

#include "Define.h"
#include "Multiplier.h"
#include "RaidCombatHelpers.h"

namespace UldVezax
{
enum class VezaxBurstCall : uint8
{
    None,
    Use,
    Hold,
    Wait,
    Animus
};

class VezaxBurstForAnimusMultiplier : public Multiplier
{
public:
    VezaxBurstForAnimusMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "vezax burst for the animus multiplier") {}
    float GetValue(Action* action) override;

private:
    void NoteCall(std::string const& name, VezaxBurstCall call, uint32 cooldownMs, uint32 pullMs);

    RaidActionCache<std::string> _burstNames;
    std::unordered_map<std::string, VezaxBurstCall> _noted;
    uint32 _notedPull = 0;
};
}

#endif
