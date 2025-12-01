#include "dungeon_editor.h"
#include <fstream>
#include <stdexcept>

void DungeonEditor::add_observer(std::shared_ptr<IBattleObserver> obs) 
{
    observers_.push_back(obs);
}

void DungeonEditor::add_npc(const std::string& type, const std::string& name, double x, double y)
{
    if (names_.count(name))
        throw std::runtime_error("Duplicate name");

    if (x < 0 || x > 500 || y < 0 || y > 500)
        throw std::runtime_error("Invalid coordinates");

    auto npc = NpcFactory::create(type, name, x, y);

    npcs_.push_back(npc);
    names_.insert(name);
}

void DungeonEditor::save_to_file(const std::string& f) const 
{
    std::ofstream out(f);
    if (!out.good())
        throw std::runtime_error("Cannot open file for writing");

    out << npcs_.size() << "\n";

    for (auto& n : npcs_) 
    {
        out << (int)n->type() << " " << n->name() << " " << n->x() << " " << n->y() << "\n";
    }
}

void DungeonEditor::load_from_file(const std::string& f) 
{
    std::ifstream in(f);
    if (!in.good())
        throw std::runtime_error("Cannot open file");

    size_t count = 0;
    if (!(in >> count))
        throw std::runtime_error("File is empty or corrupted");

    std::vector<std::shared_ptr<Npc>> tmp;
    std::unordered_set<std::string> tmpnames;

    for (size_t i = 0; i < count; i++) 
    {
        int t;
        std::string name;
        double x, y;

        if (!(in >> t >> name >> x >> y))
            throw std::runtime_error("Corrupted file entry");

        std::string type;
        switch (t) 
        {
            case 0: type = "Bear"; break;
            case 1: type = "Elf"; break;
            case 2: type = "Robber"; break;
            default:
                throw std::invalid_argument("Unknown NPC type in file");
        }

        if (tmpnames.count(name))
            throw std::runtime_error("Duplicate name in file");

        auto npc = NpcFactory::create(type, name, x, y);
        tmp.push_back(npc);
        tmpnames.insert(name);
    }

    npcs_.swap(tmp);
    names_.swap(tmpnames);
}

void DungeonEditor::battle(double dist) 
{
    std::vector<bool> alive(npcs_.size(), true);

    for (size_t i = 0; i < npcs_.size(); i++) 
    {
        for (size_t j = i + 1; j < npcs_.size(); j++) 
        {
            if (!alive[i] || !alive[j]) continue;

            if (npcs_[i]->distance_to(*npcs_[j]) > dist)
                continue;

            FightResult r = resolve_fight(*npcs_[i], *npcs_[j]);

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
            }
            else if (r == FightResult::BothDie) 
            {
                alive[i] = alive[j] = false;
                for (auto& o : observers_)
                    o->on_double_kill(*npcs_[i], *npcs_[j]);
            }
        }
    }

    std::vector<std::shared_ptr<Npc>> survivors;
    std::unordered_set<std::string> survived_names;

    for (size_t i = 0; i < npcs_.size(); i++) 
    {
        if (alive[i]) 
        {
            survivors.push_back(npcs_[i]);
            survived_names.insert(npcs_[i]->name());
        }
    }

    npcs_.swap(survivors);
    names_.swap(survived_names);
}
