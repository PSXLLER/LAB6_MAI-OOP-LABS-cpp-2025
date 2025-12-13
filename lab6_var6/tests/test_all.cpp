#include <gtest/gtest.h>
#include <fstream>
#include <cmath>
#include <memory>
#include <string>
#include "npc_factory.h"
#include "bear.h"
#include "elf.h"
#include "robber.h"
#include "fight_resolver.h"
#include "dungeon_editor.h"
#include "battle_observer.h"

class TestObserver : public IBattleObserver 
{
public:
    int kills = 0;
    int double_kills = 0;

    void on_kill(const Npc&, const Npc&) override 
    {
        kills++;
    }

    void on_double_kill(const Npc&, const Npc&) override 
    {
        double_kills++;
    }
};

TEST(Factory, CreatesBear) 
{
    auto npc = NpcFactory::create("Bear", "B", 1, 2);
    EXPECT_EQ(npc->type(), NpcType::Bear);
}

TEST(Factory, CreatesElf) 
{
    auto npc = NpcFactory::create("Elf", "E", 3, 4);
    EXPECT_EQ(npc->type(), NpcType::Elf);
}

TEST(Factory, CreatesRobber) 
{
    auto npc = NpcFactory::create("Robber", "R", 5, 6);
    EXPECT_EQ(npc->type(), NpcType::Robber);
}

TEST(Factory, UnknownTypeThrows) 
{
    EXPECT_THROW(NpcFactory::create("Dragon", "D", 0, 0), std::invalid_argument);
}

TEST(Distance, Euclidean) 
{
    Bear a("A", 0, 0);
    Bear b("B", 3, 4);
    EXPECT_DOUBLE_EQ(a.distance_to(b), 5.0);
}

TEST(Distance, ZeroDistance) 
{
    Elf a("A", 1, 1);
    Elf b("B", 1, 1);
    EXPECT_DOUBLE_EQ(a.distance_to(b), 0.0);
}

TEST(Visitor, BearKillsElf) 
{
    Bear b("B",0,0);
    Elf e("E",0,0);
    EXPECT_EQ(resolve_fight(b,e), FightResult::FirstKillsSecond);
}

TEST(Visitor, ElfKilledByBear) 
{
    Bear b("B",0,0);
    Elf e("E",0,0);
    EXPECT_EQ(resolve_fight(e,b), FightResult::SecondKillsFirst);
}

TEST(Visitor, ElfKillsRobber) 
{
    Elf e("E",0,0);
    Robber r("R",0,0);
    EXPECT_EQ(resolve_fight(e,r), FightResult::FirstKillsSecond);
}

TEST(Visitor, RobberKilledByElf) 
{
    Elf e("E",0,0);
    Robber r("R",0,0);
    EXPECT_EQ(resolve_fight(r,e), FightResult::SecondKillsFirst);
}

TEST(Visitor, RobberVsRobberDoubleKill) 
{
    Robber r1("R1",0,0);
    Robber r2("R2",0,0);
    EXPECT_EQ(resolve_fight(r1,r2), FightResult::BothDie);
}

TEST(Visitor, BearVsRobberNoFight) 
{
    Bear b("B",0,0);
    Robber r("R",0,0);
    EXPECT_EQ(resolve_fight(b,r), FightResult::None);
}

TEST(Editor, AddNpcWorks) 
{
    DungeonEditor ed;
    ed.add_npc("Bear","B",10,10);
    ed.add_npc("Elf","E",20,20);
    SUCCEED();
}

TEST(Editor, RejectsDuplicateNames) 
{
    DungeonEditor ed;
    ed.add_npc("Bear","B",0,0);
    EXPECT_THROW(
        ed.add_npc("Elf","B",1,1),
        std::runtime_error
    );
}

TEST(Editor, RejectsInvalidCoordinates) 
{
    DungeonEditor ed;
    EXPECT_THROW(
        ed.add_npc("Bear","B",-1,0),
        std::runtime_error
    );
}

TEST(Battle, KillNotified) 
{
    DungeonEditor ed;
    auto obs = std::make_shared<TestObserver>();
    ed.add_observer(obs);

    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",1,1);

    ed.battle(5);

    EXPECT_EQ(obs->kills, 1);
    EXPECT_EQ(obs->double_kills, 0);
}

TEST(Battle, DoubleKillNotified) 
{
    DungeonEditor ed;
    auto obs = std::make_shared<TestObserver>();
    ed.add_observer(obs);

    ed.add_npc("Robber","R1",0,0);
    ed.add_npc("Robber","R2",1,1);

    ed.battle(5);

    EXPECT_EQ(obs->kills, 0);
    EXPECT_EQ(obs->double_kills, 1);
}

TEST(Battle, DeadNpcRemoved) 
{
    DungeonEditor ed;

    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",1,1);

    ed.battle(5);

    ed.save_to_file("state.txt");

    std::ifstream f("state.txt");
    std::string line;
    std::getline(f, line);
    EXPECT_EQ(line, "1"); 
}

TEST(IO, SaveAndLoadConsistency) 
{
    DungeonEditor ed;

    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",1,1);

    ed.save_to_file("io1.txt");

    DungeonEditor ed2;
    ed2.load_from_file("io1.txt");
    ed2.save_to_file("io2.txt");

    std::ifstream f1("io1.txt");
    std::ifstream f2("io2.txt");

    std::string s1((std::istreambuf_iterator<char>(f1)), {});
    std::string s2((std::istreambuf_iterator<char>(f2)), {});

    EXPECT_EQ(s1, s2);
}

TEST(IO, LoadCorruptedFileThrows) 
{
    std::ofstream f("bad.txt");
    f << "Bear Misha 0 0\n";
    f.close();

    DungeonEditor ed;
    EXPECT_THROW(
        ed.load_from_file("bad.txt"),
        std::runtime_error
    );
}

TEST(KeyboardInput, ManualAddAndBattle) 
{
    DungeonEditor ed;

    ed.add_npc("Elf","E",0,0);
    ed.add_npc("Robber","R",1,1);

    ed.battle(5);

    ed.save_to_file("after.txt");

    std::ifstream f("after.txt");
    std::string first;
    std::getline(f, first);

    EXPECT_EQ(first, "1");
}
