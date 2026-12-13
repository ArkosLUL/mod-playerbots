/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenTargets.h"

#include <unordered_set>

#include "BloodQueenMindControl.h"
#include "BloodQueenState.h"
#include "BloodQueenTanks.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;
constexpr float FIRST_VAMPIRE_CAP = 0.85f;
constexpr float FIRST_VAMPIRE_RELEASE = 0.8f;

struct TargetMemo
{
    uint32 ms = 0;
    bool set = false;
    uint32 instance = 0;
    ObjectGuid bot;
    Unit* pick = nullptr;
};

bool IsSkullUnit(Unit* unit) { return unit && (unit->GetEntry() == NPC_BQL_BLOOD_QUEEN || IsMindControlled(unit)); }

Unit* ResolveTarget(PlayerbotAI* botAI, BqlState const& st, Creature* queen)
{
    Player* bot = botAI->GetBot();
    if (!IsTankPlayer(bot) && !IsRaidDpsBot(bot))
        return nullptr;

    if (IsBiteDue(bot))
    {
        NoteDerived(bot, "bql.target", "bite");
        return nullptr;
    }

    bool const braked = st.brake.count(bot->GetGUID()) != 0;
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsSkullUnit))
        if (!braked || skull != queen)
        {
            NoteDerived(bot, "bql.target", "skull");
            return skull;
        }

    if (Player* vampire = KillTarget(st, bot))
    {
        NoteDerived(bot, "bql.target", "kill");
        return vampire;
    }

    if (braked)
    {
        NoteDerived(bot, "bql.target", "brake");
        return nullptr;
    }

    NoteDerived(bot, "bql.target", "boss");
    return queen;
}

bool PastShare(Creature* queen, Unit* lead, Player* bot, bool held, float cap, float release)
{
    float const top = queen->GetThreatMgr().GetThreat(lead);
    float const own = queen->GetThreatMgr().GetThreat(bot);
    return top > 0.0f && own > 0.0f && own >= (held ? release : cap) * top;
}

void Latch(std::unordered_set<ObjectGuid>& held, ObjectGuid guid, bool on)
{
    if (on)
        held.insert(guid);
    else
        held.erase(guid);
}
}

void UpdateBrake(BqlState& st, Player* bot, Creature* queen)
{
    ObjectGuid const guid = bot->GetGUID();
    bool holderHold = false;
    bool vampireHold = false;
    Unit* holder = queen->GetVictim();
    if (!holder)
        holder = MainTank(st, bot);

    if (IsDutyBot(bot) && !PlayerbotAI::IsHeal(bot) && RoleOf(st, bot) != TankRole::Main && holder &&
        holder != bot && !IsVampire(bot))
    {
        if ((IsTankPlayer(bot) || RoleOf(st, bot) == TankRole::Mirror) && !st.vampireSeen)
            holderHold = true;
        else
        {
            bool const held = st.holderBrake.count(guid);
            holderHold = PastShare(queen, holder, bot, held, BRAKE_CAP, BRAKE_RELEASE);
            bool const transferred = FirstVampireTransferDone(st, bot);
            Player* planned = st.vampireSeen ? nullptr : PlannedFirstVampire(st, bot);
            if (planned && planned != bot && transferred)
                vampireHold = true;
            else if (planned && planned != bot && IsFirstVampireMisdirect(st, bot))
                holderHold = holderHold || PastShare(queen, holder, planned, held, BRAKE_CAP, BRAKE_RELEASE);
            else
                vampireHold = planned && planned != bot &&
                              PastShare(queen, planned, bot, st.vampireBrake.count(guid), FIRST_VAMPIRE_CAP,
                                        FIRST_VAMPIRE_RELEASE);
        }
    }

    Latch(st.holderBrake, guid, holderHold);
    Latch(st.vampireBrake, guid, vampireHold);
    if (holderHold || vampireHold)
        st.brake.insert(guid);
    else
        st.brake.erase(guid);
}

Unit* GetBqlTarget(PlayerbotAI* botAI)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    if (!st)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (!memo.set || memo.ms != now || memo.instance != bot->GetInstanceId() || memo.bot != bot->GetGUID())
    {
        memo.set = true;
        memo.ms = now;
        memo.instance = bot->GetInstanceId();
        memo.bot = bot->GetGUID();
        memo.pick = ResolveTarget(botAI, *st, queen);
    }

    return memo.pick;
}

bool IsBqlBraked(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && st->brake.count(botAI->GetBot()->GetGUID());
}
}
