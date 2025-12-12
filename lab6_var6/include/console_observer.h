#pragma once
#include "battle_observer.h"

class ConsoleObserver : public IBattleObserver 
{
public:
    void on_kill(const Npc& killer, const Npc& victim) override;
    void on_double_kill(const Npc& a, const Npc& b) override;
};
