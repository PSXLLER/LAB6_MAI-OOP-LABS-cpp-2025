#pragma once
#include <vector>
#include <memory>
#include <unordered_set>
#include <string>

#include "npc_factory.h"
#include "battle_observer.h"

class DungeonEditor 
{
public:
    void add_observer(std::shared_ptr<IBattleObserver> obs);
    void add_npc(const std::string& type, const std::string& name, double x, double y);

    void print() const;

    void save_to_file(const std::string& file) const;
    void load_from_file(const std::string& file);

    void battle(double distance);

private:
    std::vector<std::shared_ptr<Npc>> npcs_;
    std::unordered_set<std::string> names_;
    std::vector<std::shared_ptr<IBattleObserver>> observers_;
};
