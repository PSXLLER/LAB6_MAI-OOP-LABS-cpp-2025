#include "dungeon_editor.h"
#include "file_observer.h"
#include <memory>
#include <iostream>

int main() 
{
    DungeonEditor editor;
    editor.add_observer(std::make_shared<FileObserver>("../logs/log.txt"));

    editor.add_npc("Bear", "Misha", 10, 10);
    editor.add_npc("Elf",  "Legolas", 11, 10);

    std::cout << "Log written to log.txt\n";

    editor.battle(5.0);

    return 0;
}
