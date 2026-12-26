#ifndef PLAYERBOTS_RAID_TOCMULTIPLIERS_SHARED_H
#define PLAYERBOTS_RAID_TOCMULTIPLIERS_SHARED_H

#include "Multiplier.h"
#include "RaidBurstWindow.h"
#include "RaidCombatHelpers.h"

class Player;

template <class Fact>
class ToCFactVeto : public Multiplier
{
public:
    using Read = Fact (*)(Action*);
    using Vetoes = bool (*)(Player*, Action*, Fact);

    ToCFactVeto(PlayerbotAI* botAI, char const* name, Read read, Vetoes vetoes)
        : Multiplier(botAI, name), _read(read), _vetoes(vetoes) {}
    float GetValue(Action* action) override
    {
        return action && _vetoes(bot, action, _facts.Get(action, [&] { return _read(action); })) ? 0.0f : 1.0f;
    }

private:
    Read _read;
    Vetoes _vetoes;
    RaidActionCache<Fact> _facts;
};

RaidBurstWindow ToCLiveBurstWindow(PlayerbotAI* botAI);

#endif
