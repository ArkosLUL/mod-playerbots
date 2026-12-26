#ifndef PLAYERBOTS_TOCANUBARAKTRIGGERS_H
#define PLAYERBOTS_TOCANUBARAKTRIGGERS_H

#include "AnubarakHealing.h"
#include "RaidRows.h"

class AnubarakHealingStreamDueTrigger : public RaidRows::RaidRowTrigger
{
public:
    static constexpr char const* Name = "anubarak healing stream due";

    AnubarakHealingStreamDueTrigger(PlayerbotAI* botAI)
        : RaidRowTrigger(botAI, Name, &ToCAnubarak::AnubarakHealingStreamDue) {}
};

class AnubarakDivinePleaTrigger : public RaidRows::RaidRowTrigger
{
public:
    static constexpr char const* Name = "anubarak divine plea";

    AnubarakDivinePleaTrigger(PlayerbotAI* botAI) : RaidRowTrigger(botAI, Name, &ToCAnubarak::AnubarakDivinePleaDue) {}
};

class AnubarakShadowfiendDueTrigger : public RaidRows::RaidRowTrigger
{
public:
    static constexpr char const* Name = "anubarak shadowfiend due";

    AnubarakShadowfiendDueTrigger(PlayerbotAI* botAI)
        : RaidRowTrigger(botAI, Name, &ToCAnubarak::AnubarakShadowfiendDue) {}
};

class AnubarakManaTideDueTrigger : public RaidRows::RaidRowTrigger
{
public:
    static constexpr char const* Name = "anubarak mana tide due";

    AnubarakManaTideDueTrigger(PlayerbotAI* botAI) : RaidRowTrigger(botAI, Name, &ToCAnubarak::AnubarakManaTideDue) {}
};

#endif
