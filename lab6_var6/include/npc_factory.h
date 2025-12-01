#pragma once
#include <memory>
#include "bear.h"
#include "elf.h"
#include "robber.h"

class NpcFactory 
{
public:
    static std::shared_ptr<Npc> create(const std::string& type, const std::string& name, double x, double y);
};
