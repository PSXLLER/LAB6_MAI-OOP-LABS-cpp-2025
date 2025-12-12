#pragma once
#include "battle_observer.h"
#include <fstream>
#include <string>

class FileObserver : public IBattleObserver 
{
public:
    explicit FileObserver(const std::string& file = "log.txt");

    void on_kill(const Npc& killer, const Npc& victim) override;
    void on_double_kill(const Npc& a, const Npc& b) override;

private:
    std::ofstream out_;
};
