#pragma once
#include "npc.h"

class Robber : public Npc 
{
public:
    using Npc::Npc;

    NpcType type() const override { return NpcType::Robber; }
    std::string type_name() const override { return "Robber"; }

    FightResult accept(const Npc& other) const override 
    {
        return other.visit(*this);
    }

    FightResult visit(const Bear&) const override { return FightResult::None; }
    FightResult visit(const Elf&)  const override { return FightResult::FirstKillsSecond; }
    FightResult visit(const Robber&) const override { return FightResult::BothDie; }
};
