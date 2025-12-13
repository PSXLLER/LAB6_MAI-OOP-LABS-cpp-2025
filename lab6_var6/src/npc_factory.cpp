#include "npc_factory.h"
#include "bear.h"
#include "elf.h"
#include "robber.h"
#include <stdexcept>

std::shared_ptr<Npc> NpcFactory::create(const std::string& type, const std::string& name, double x, double y)
{
    if (type == "Bear")   return std::make_shared<Bear>(name, x, y);
    if (type == "Elf")    return std::make_shared<Elf>(name, x, y);
    if (type == "Robber") return std::make_shared<Robber>(name, x, y);

    throw std::invalid_argument("Unknown NPC type");
}
