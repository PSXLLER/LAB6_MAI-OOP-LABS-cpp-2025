#pragma once
#include "npc.h"

class Elf : public Npc 
{
public:
    using Npc::Npc;

    NpcType type() const override { return NpcType::Elf; }
    std::string type_name() const override { return "Elf"; }

    FightResult accept(const Npc& other) const override 
    {
        return other.visit(*this);
    }

    FightResult visit(const Bear&) const override { return FightResult::FirstKillsSecond; }
    FightResult visit(const Elf&)  const override { return FightResult::None; }
    FightResult visit(const Robber&) const override { return FightResult::SecondKillsFirst; }
};
