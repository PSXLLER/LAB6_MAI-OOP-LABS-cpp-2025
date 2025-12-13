#pragma once
#include "npc.h"

class IBattleObserver 
{
public:
    virtual ~IBattleObserver() = default;
    virtual void on_kill(const Npc& killer, const Npc& victim) = 0;
    virtual void on_double_kill(const Npc& a, const Npc& b) = 0;
};
