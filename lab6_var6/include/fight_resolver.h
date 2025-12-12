#pragma once
#include "fight_result.h"
#include "npc.h"

class Npc;

inline FightResult resolve_fight(const Npc& a, const Npc& b);

inline FightResult resolve_fight(const Npc& a, const Npc& b) {
    return a.accept(b);
}
