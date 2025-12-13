#include "dungeon_editor.h"
#include "console_observer.h"
#include "file_observer.h"

#include <iostream>
#include <memory>

void print_menu() 
{
    std::cout <<
        "\n====== Dungeon Editor ======\n"
        "1. Add NPC manually\n"
        "2. Load NPCs from file\n"
        "3. Save NPCs to file\n"
        "4. Print NPCs to terminal\n"
        "5. Start battle\n"
        "6. Enable file logging\n"
        "0. Exit\n"
        "Choose action: ";
}

int main() 
{
    DungeonEditor editor;

    editor.add_observer(std::make_shared<ConsoleObserver>());

    bool running = true;

    while (running) 
    {
        print_menu();

        int cmd;
        std::cin >> cmd;

        try {
            switch (cmd) {

            case 1: {
                std::string type, name;
                double x, y;

                std::cout << "Enter: <type> <name> <x> <y>\n";
                std::cout << "Types: Bear | Elf | Robber\n> ";
                std::cin >> type >> name >> x >> y;

                editor.add_npc(type, name, x, y);
                std::cout << "NPC added.\n";
                break;
            }

            case 2: {
                std::string file;
                std::cout << "Enter filename: ";
                std::cin >> file;

                editor.load_from_file(file);
                std::cout << "NPCs loaded from file.\n";
                break;
            }

            case 3: {
                std::string file;
                std::cout << "Enter filename: ";
                std::cin >> file;

                editor.save_to_file(file);
                std::cout << "NPCs saved to file.\n";
                break;
            }

            case 4:
                editor.print();
                break;

            case 5: {
                double distance;
                std::cout << "Enter battle distance: ";
                std::cin >> distance;

                editor.battle(distance);
                std::cout << "Battle finished.\n";
                break;
            }

            case 6: {
                std::string file;
                std::cout << "Enter log filename: ";
                std::cin >> file;

                editor.add_observer(
                    std::make_shared<FileObserver>(file)
                );

                std::cout << "File logging enabled.\n";
                break;
            }

            case 0:
                running = false;
                break;

            default:
                std::cout << "Unknown command.\n";
            }
        }
        catch (const std::exception& e) 
        {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
