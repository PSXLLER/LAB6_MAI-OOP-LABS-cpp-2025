#include "file_observer.h"
#include <stdexcept>

FileObserver::FileObserver(const std::string& file)
    : out_(file, std::ios::app)
{
    if (!out_)
        throw std::runtime_error("Cannot open log file");
}

void FileObserver::on_kill(const Npc& killer, const Npc& victim) 
{
    out_ << killer.type_name() << " " << killer.name() << " killed " << victim.type_name() << " " << victim.name() << "\n";
}

void FileObserver::on_double_kill(const Npc& a, const Npc& b) 
{
    out_ << a.type_name() << " " << a.name() << " and " << b.type_name() << " " << b.name() << " died together\n";
}
