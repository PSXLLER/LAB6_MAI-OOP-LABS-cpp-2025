#include "dungeon_editor.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

void DungeonEditor::add_observer(std::shared_ptr<IBattleObserver> obs) 
{
    observers_.push_back(obs);
}

void DungeonEditor::add_npc(const std::string& type, const std::string& name, double x, double y)
{
    if (x < 0 || x > 500 || y < 0 || y > 500)
        throw std::runtime_error("Invalid coordinates");

    if (names_.count(name))
        throw std::runtime_error("Duplicate name");

    auto npc = NpcFactory::create(type, name, x, y);
    npcs_.push_back(npc);
    names_.insert(name);
}

void DungeonEditor::print() const 
{
    for (auto& n : npcs_) 
    {
        std::cout << n->type_name() << " " << n->name() << " (" << n->x() << ", " << n->y() << ")\n";
    }
}

void DungeonEditor::save_to_file(const std::string& file) const 
{
    std::ofstream out(file);
    if (!out)
        throw std::runtime_error("Cannot open file");

    out << npcs_.size() << "\n";
    for (auto& n : npcs_) 
    {
        out << static_cast<int>(n->type()) << " " << n->name() << " " << n->x() << " " << n->y() << "\n";
    }
}

void DungeonEditor::load_from_file(const std::string& file) 
{
    std::ifstream in(file);
    if (!in)
        throw std::runtime_error("Cannot open file");

    size_t count;
    if (!(in >> count))
        throw std::runtime_error("Corrupted file");

    npcs_.clear();
    names_.clear();

    for (size_t i = 0; i < count; ++i) 
    {
        int t;
        std::string name;
        double x, y;

        if (!(in >> t >> name >> x >> y))
            throw std::runtime_error("Corrupted entry");

        std::string type;
        if (t == 0) type = "Bear";
        else if (t == 1) type = "Elf";
        else if (t == 2) type = "Robber";
        else throw std::invalid_argument("Unknown NPC type");

        add_npc(type, name, x, y);
    }
}

void DungeonEditor::battle(double distance) 
{
    std::vector<bool> alive(npcs_.size(), true);

    for (size_t i = 0; i < npcs_.size(); ++i) 
    {
        if (!alive[i]) continue;

        for (size_t j = i + 1; j < npcs_.size(); ++j) 
        {
            if (!alive[j]) continue;

            if (npcs_[i]->distance_to(*npcs_[j]) > distance)
                continue;

            FightResult r = npcs_[i]->accept(*npcs_[j]);

            if (r == FightResult::FirstKillsSecond) 
            {
                alive[j] = false;
                for (auto& o : observers_)
                    o->on_kill(*npcs_[i], *npcs_[j]);
            }
            else if (r == FightResult::SecondKillsFirst) 
            {
                alive[i] = false;
                for (auto& o : observers_)
                    o->on_kill(*npcs_[j], *npcs_[i]);
                break;
            }
            else if (r == FightResult::BothDie) 
            {
                alive[i] = alive[j] = false;
                for (auto& o : observers_)
                    o->on_double_kill(*npcs_[i], *npcs_[j]);
                break;
            }
        }
    }

    std::vector<std::shared_ptr<Npc>> survivors;
    std::unordered_set<std::string> new_names;

    for (size_t i = 0; i < npcs_.size(); ++i) 
    {
        if (alive[i]) 
        {
            survivors.push_back(npcs_[i]);
            new_names.insert(npcs_[i]->name());
        }
    }

    npcs_.swap(survivors);
    names_.swap(new_names);
}
