#pragma once
#include <memory>
#include <string>
#include "npc.h"

class NpcFactory 
{
public:
    static std::shared_ptr<Npc> create(const std::string& type, const std::string& name, double x, double y);
};
