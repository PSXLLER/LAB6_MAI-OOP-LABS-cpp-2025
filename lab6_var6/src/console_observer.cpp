#include "console_observer.h"
#include <iostream>

void ConsoleObserver::on_kill(const Npc& killer, const Npc& victim) 
{
    std::cout << killer.type_name() << " " << killer.name() << " killed " << victim.type_name() << " " << victim.name() << "\n";
}

void ConsoleObserver::on_double_kill(const Npc& a, const Npc& b) 
{
    std::cout << a.type_name() << " " << a.name() << " and " << b.type_name() << " " << b.name() << " died together\n";
}
