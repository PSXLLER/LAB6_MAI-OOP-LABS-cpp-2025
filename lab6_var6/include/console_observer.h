#pragma once
#include "battle_observer.h"
#include <iostream>

class ConsoleObserver : public IBattleObserver 
{
public:
    void on_kill(const Npc& killer, const Npc& victim) override 
    {
        std::cout << killer.type_name() << " " << killer.name() << " убил " << victim.type_name() << " " << victim.name() << std::endl;
    }

    void on_double_kill(const Npc& a, const Npc& b) override 
    {
        std::cout << a.type_name() << " " << a.name() << " и " << b.type_name() << " " << b.name() << " погибли вместе" << std::endl;
    }
};
