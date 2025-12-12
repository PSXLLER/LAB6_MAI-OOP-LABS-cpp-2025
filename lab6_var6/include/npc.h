#pragma once
#include <string>
#include <cmath>
#include "fight_result.h"

class Bear;
class Elf;
class Robber;

enum class NpcType { Bear = 0, Elf = 1, Robber = 2 };

class Npc 
{
public:
    Npc(std::string name, double x, double y)
        : name_(std::move(name)), x_(x), y_(y) {}

    virtual ~Npc() = default;

    virtual NpcType type() const = 0;
    virtual std::string type_name() const = 0;

    const std::string& name() const { return name_; }
    double x() const { return x_; }
    double y() const { return y_; }

    double distance_to(const Npc& other) const 
    {
        double dx = x_ - other.x_;
        double dy = y_ - other.y_;
        return std::sqrt(dx * dx + dy * dy);
    }

    
    virtual FightResult accept(const Npc& other) const = 0;
    virtual FightResult visit(const Bear&) const = 0;
    virtual FightResult visit(const Elf&) const = 0;
    virtual FightResult visit(const Robber&) const = 0;

protected:
    std::string name_;
    double x_, y_;
};
