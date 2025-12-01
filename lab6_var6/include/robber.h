#pragma once
#include "npc.h"

class Robber : public Npc 
{
public:
    using Npc::Npc;

    NpcType type() const override { return NpcType::Robber; }
    std::string type_name() const override { return "Robber"; }

    int accept(const Npc& other) const override { return other.visit(*this); }

    int visit(const Bear&) const override { return 0; }
    int visit(const Elf&) const override { return 1; } 
    int visit(const Robber&) const override { return 3; } 
};
