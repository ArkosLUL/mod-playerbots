/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenCommon.h"
#include "BloodQueenState.h"
#include "ICCData.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Unit.h"

using namespace IccBloodQueen;

namespace
{
class IccBqlDamageScript : public UnitScript
{
public:
    IccBqlDamageScript() : UnitScript("IccBqlDamageScript", true, {UNITHOOK_ON_DAMAGE}) {}

    void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
    {
        if (!attacker || !victim || !damage || !victim->IsCreature() || victim->GetEntry() != NPC_BQL_BLOOD_QUEEN ||
            victim->GetMapId() != ICC_MAP_ID || !victim->GetInstanceId())
            return;

        if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
            AddBqlDamage(victim->GetInstanceId(), player->GetGUID(), damage);
    }
};
}

void AddSC_IccBloodQueenBotScripts() { new IccBqlDamageScript(); }
