#pragma once
#include "npc.h"

enum class FightResult 
{
    None,              
    FirstKillsSecond,  
    SecondKillsFirst,  
    BothDie            
};

FightResult resolve_fight(const Npc& a, const Npc& b);
