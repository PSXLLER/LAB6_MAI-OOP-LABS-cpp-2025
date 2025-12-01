#include "fight_resolver.h"

FightResult resolve_fight(const Npc& a, const Npc& b) 
{
    int res = a.accept(b);
    return static_cast<FightResult>(res);
}
