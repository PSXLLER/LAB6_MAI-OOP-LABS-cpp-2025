#include "dungeon_editor.h"
#include "console_observer.h"
#include <memory>
#include <iostream>

int main() 
{
    DungeonEditor editor;

    editor.add_observer(std::make_shared<ConsoleObserver>());

    editor.add_npc("Bear",   "Misha",   10, 10);
    editor.add_npc("Elf",    "Legolas", 12, 10);
    editor.add_npc("Robber", "Sneaky",  11, 10);

    std::cout << "=== Battle (console output) ===\n";
    editor.battle(5.0);

    return 0;
}
