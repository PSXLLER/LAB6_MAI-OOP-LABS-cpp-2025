#pragma once
#include "battle_observer.h"
#include <fstream>

class FileObserver : public IBattleObserver 
{
public:
    explicit FileObserver(const std::string& filename = "log.txt")
        : out_(filename, std::ios::app)
    {
        if (!out_.good())
            throw std::runtime_error("Cannot open log file");
    }

    void on_kill(const Npc& killer, const Npc& victim) override 
    {
        out_ << killer.type_name() << " " << killer.name() << " убил " << victim.type_name() << " " << victim.name() << "\n";
    }

    void on_double_kill(const Npc& a, const Npc& b) override 
    {
        out_ << a.type_name() << " " << a.name() << " и " << b.type_name() << " " << b.name() << " погибли вместе" << "\n";
    }

private:
    std::ofstream out_;
};
