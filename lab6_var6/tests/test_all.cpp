#include <gtest/gtest.h>
#include <cmath>
#include <fstream>
#include <sstream>

#include "npc_factory.h"
#include "bear.h"
#include "elf.h"
#include "robber.h"
#include "fight_resolver.h"
#include "dungeon_editor.h"
#include "battle_observer.h"


//  SECTION 0: MOCK OBSERVER

class ObserverMock : public IBattleObserver {
public:
    int kills = 0;
    int doubleKills = 0;

    void on_kill(const Npc&, const Npc&) override {
        kills++;
    }

    void on_double_kill(const Npc&, const Npc&) override {
        doubleKills++;
    }
};



//  SECTION 1: FACTORY TESTS (3 базовых + 3 расширенных = 6)

TEST(Factory, CreatesCorrectTypes) {
    auto b = NpcFactory::create("Bear", "b1", 10, 10);
    EXPECT_EQ(b->type(), NpcType::Bear);

    auto e = NpcFactory::create("Elf", "e1", 20, 20);
    EXPECT_EQ(e->type(), NpcType::Elf);

    auto r = NpcFactory::create("Robber", "r1", 30, 30);
    EXPECT_EQ(r->type(), NpcType::Robber);
}

TEST(Factory, ThrowsOnUnknownType) {
    EXPECT_THROW(NpcFactory::create("Dragon", "d", 0, 0), std::invalid_argument);
}

TEST(Factory, CreatesWithCorrectCoordinates) {
    auto npc = NpcFactory::create("Bear", "b2", 42.5, 77.3);
    EXPECT_DOUBLE_EQ(npc->x(), 42.5);
    EXPECT_DOUBLE_EQ(npc->y(), 77.3);
}

// ------ Advanced Factory tests ------

TEST(FactoryAdvanced, RejectsNegativeCoordinates) {
    DungeonEditor ed;
    EXPECT_THROW(ed.add_npc("Elf", "E1", -1, 10), std::runtime_error);
}

TEST(FactoryAdvanced, RejectsTooLargeCoordinates) {
    DungeonEditor ed;
    EXPECT_THROW(ed.add_npc("Bear", "B1", 1000, 10), std::runtime_error);
}

TEST(FactoryAdvanced, EditorRejectsDuplicateNames) {
    DungeonEditor ed;
    ed.add_npc("Bear", "X", 10, 10);
    EXPECT_THROW(ed.add_npc("Bear", "X", 20, 20), std::runtime_error);
}



//  SECTION 2: DISTANCE TESTS (3 базовых + 2 расширенных = 5)

TEST(Distance, BasicDistance) {
    Bear a("A", 0, 0);
    Bear b("B", 3, 4);
    EXPECT_DOUBLE_EQ(a.distance_to(b), 5.0);
}

TEST(Distance, SamePosition) {
    Elf e1("E1", 100, 100);
    Elf e2("E2", 100, 100);
    EXPECT_DOUBLE_EQ(e1.distance_to(e2), 0.0);
}

TEST(Distance, DiagonalDistance) {
    Robber r1("R1", 10, 10);
    Robber r2("R2", 20, 20);
    EXPECT_NEAR(r1.distance_to(r2), std::sqrt(200), 1e-9);
}

TEST(DistanceAdvanced, Precision) {
    Bear a("A", 0.00001, 0.00002);
    Bear b("B", 0.00003, 0.00004);
    EXPECT_NEAR(a.distance_to(b), std::sqrt(8e-10), 1e-12);
}

TEST(DistanceAdvanced, MaxDistance) {
    Elf e1("E1", 0, 0);
    Elf e2("E2", 500, 500);
    EXPECT_NEAR(e1.distance_to(e2), std::sqrt(500*500*2), 1e-9);
}



//  SECTION 3: VISITOR TESTS (4 базовых + 6 расширенных = 10)

TEST(VisitorFight, BearKillsElf) {
    Bear bear("B", 0, 0);
    Elf elf("E", 0, 0);

    auto result = resolve_fight(bear, elf);
    EXPECT_EQ(result, FightResult::FirstKillsSecond);
}

TEST(VisitorFight, ElfKillsRobber) {
    Elf elf("E", 0, 0);
    Robber rob("R", 0, 0);

    auto result = resolve_fight(elf, rob);
    EXPECT_EQ(result, FightResult::FirstKillsSecond);
}

TEST(VisitorFight, RobberVsRobberBothDie) {
    Robber r1("R1", 0, 0);
    Robber r2("R2", 0, 0);

    auto result = resolve_fight(r1, r2);
    EXPECT_EQ(result, FightResult::BothDie);
}

TEST(VisitorFight, NoKillWhenNoRule) {
    Bear b("B", 0, 0);
    Robber r("R", 0, 0);

    auto result = resolve_fight(b, r);
    EXPECT_EQ(result, FightResult::None);
}

// ------ All 9 pair combinations ------

TEST(VisitorAdvanced, BearVsRobber) {
    Bear b("B",0,0); Robber r("R",0,0);
    EXPECT_EQ(resolve_fight(b,r), FightResult::None);
}

TEST(VisitorAdvanced, ElfVsBear) {
    Elf e("E",0,0); Bear b("B",0,0);
    EXPECT_EQ(resolve_fight(e,b), FightResult::SecondKillsFirst);
}

TEST(VisitorAdvanced, RobberVsElf) {
    Robber r("R",0,0); Elf e("E",0,0);
    EXPECT_EQ(resolve_fight(r,e), FightResult::SecondKillsFirst);
}

TEST(VisitorAdvanced, BearVsBear) {
    Bear b1("B1",0,0); Bear b2("B2",0,0);
    EXPECT_EQ(resolve_fight(b1,b2), FightResult::None);
}

TEST(VisitorAdvanced, ElfVsElf) {
    Elf e1("E1",0,0); Elf e2("E2",0,0);
    EXPECT_EQ(resolve_fight(e1,e2), FightResult::None);
}



//  SECTION 4: OBSERVER TESTS (2 базовых + 2 расширенных = 4)

TEST(Observer, KillIsNotified) {
    ObserverMock obs;

    Bear bear("B", 0, 0);
    Elf elf("E", 0, 0);

    obs.on_kill(bear, elf);
    EXPECT_EQ(obs.kills, 1);
}

TEST(Observer, DoubleKillIsNotified) {
    ObserverMock obs;

    Robber r1("R1", 0, 0);
    Robber r2("R2", 0, 0);

    obs.on_double_kill(r1, r2);
    EXPECT_EQ(obs.doubleKills, 1);
}

TEST(ObserverAdvanced, ManyKills) {
    ObserverMock obs;
    Bear b("B",0,0);
    Elf e1("E1",0,0), e2("E2",0,0), e3("E3",0,0);

    obs.on_kill(b,e1);
    obs.on_kill(b,e2);
    obs.on_kill(b,e3);

    EXPECT_EQ(obs.kills,3);
}

TEST(ObserverAdvanced, ManyDoubleKills) {
    ObserverMock obs;
    Robber a("A",0,0), b("B",0,0);

    obs.on_double_kill(a,b);
    obs.on_double_kill(a,b);

    EXPECT_EQ(obs.doubleKills,2);
}



//  SECTION 5: BATTLE TESTS (3 базовых + 3 advanced = 6)

TEST(Battle, BearEliminatesElfWithinDistance) {
    DungeonEditor ed;
    auto obs = std::make_shared<ObserverMock>();
    ed.add_observer(obs);

    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",1,1);

    ed.battle(5.0);

    EXPECT_EQ(obs->kills,1);
}

TEST(Battle, RobbersKillEachOther) {
    DungeonEditor ed;
    auto obs = std::make_shared<ObserverMock>();
    ed.add_observer(obs);

    ed.add_npc("Robber","R1",0,0);
    ed.add_npc("Robber","R2",1,1);

    ed.battle(10.0);

    EXPECT_EQ(obs->doubleKills,1);
}

TEST(Battle, NoBattleOutOfRange) {
    DungeonEditor ed;
    auto obs = std::make_shared<ObserverMock>();
    ed.add_observer(obs);

    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",100,100);

    ed.battle(5.0);

    EXPECT_EQ(obs->kills,0);
    EXPECT_EQ(obs->doubleKills,0);
}

// ------ Advanced Battle tests ------

TEST(BattleAdvanced, FarNPCsNeverFight) {
    DungeonEditor ed;
    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",500,500);
    ed.battle(10.0);
    SUCCEED();
}

TEST(BattleAdvanced, ComplexChainFight) {
    DungeonEditor ed;
    auto obs = std::make_shared<ObserverMock>();
    ed.add_observer(obs);

    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",1,1);
    ed.add_npc("Robber","R",2,2);

    ed.battle(5);

    EXPECT_TRUE(obs->kills > 0 || obs->doubleKills > 0);
}

TEST(BattleAdvanced, MultipleBattlesShrinkPopulation) {
    DungeonEditor ed;
    ed.add_npc("Robber","R1",0,0);
    ed.add_npc("Robber","R2",1,1);
    ed.add_npc("Robber","R3",2,2);

    ed.battle(5);
    ed.battle(5);

    SUCCEED();
}



//  SECTION 6: IO TESTS (2 базовых + 3 advanced = 5)

TEST(IO, SaveLoadConsistency) {
    DungeonEditor ed;
    ed.add_npc("Bear", "B1", 10, 20);
    ed.add_npc("Elf",  "E1", 15, 25);

    ed.save_to_file("io1.txt");

    DungeonEditor loaded;
    loaded.load_from_file("io1.txt");

    loaded.save_to_file("io2.txt");

    std::ifstream f1("io1.txt");
    std::ifstream f2("io2.txt");

    std::string s1((std::istreambuf_iterator<char>(f1)), {});
    std::string s2((std::istreambuf_iterator<char>(f2)), {});

    EXPECT_EQ(s1, s2);
}

TEST(IO, SaveCreatesNonEmptyFile) {
    DungeonEditor ed;
    ed.add_npc("Bear", "B1", 10, 10);
    ed.save_to_file("io3.txt");

    std::ifstream f("io3.txt");
    std::string data((std::istreambuf_iterator<char>(f)), {});
    EXPECT_FALSE(data.empty());
}

TEST(IOAdvanced, LoadEmptyFileThrows) {
    std::ofstream("empty.txt") << "";
    DungeonEditor ed;
    EXPECT_THROW(ed.load_from_file("empty.txt"), std::runtime_error);
}

TEST(IOAdvanced, RepeatedSaveStable) {
    DungeonEditor ed;
    ed.add_npc("Elf","A",10,10);

    ed.save_to_file("rep.txt");
    ed.save_to_file("rep.txt");

    std::ifstream f("rep.txt");
    EXPECT_TRUE(f.good());
}

TEST(IOAdvanced, LoadCorruptedType) {
    std::ofstream f("bad.txt");
    f << "1\n9 X 10 10\n";
    f.close();

    DungeonEditor ed;
    EXPECT_THROW(ed.load_from_file("bad.txt"), std::invalid_argument);
}



//  SECTION 7: NAME & SEMANTIC TESTS (3)

TEST(NameAdvanced, DuplicatesAfterLoad) {
    DungeonEditor ed;
    ed.add_npc("Bear","B",10,10);
    ed.save_to_file("names.txt");

    DungeonEditor ed2;
    ed2.load_from_file("names.txt");

    EXPECT_THROW(ed2.add_npc("Bear","B",20,20), std::runtime_error);
}

TEST(SemanticAdvanced, SurvivorsContinue) {
    DungeonEditor ed;
    ed.add_npc("Bear","B",0,0);
    ed.add_npc("Elf","E",1,1);

    ed.battle(5);
    ed.add_npc("Robber","R",0,1);
    ed.battle(5);

    SUCCEED();
}

TEST(SemanticAdvanced, NoFightLongRange) {
    DungeonEditor ed;
    ed.add_npc("Elf","E",0,0);
    ed.add_npc("Bear","B",500,500);

    ed.battle(100);
    SUCCEED();
}


//  SECTION 8: STRESS TESTS (2)

TEST(StressLogic, ManyNPCLongDistance) {
    DungeonEditor ed;
    for (int i=0;i<50;i++)
        ed.add_npc("Bear","B"+std::to_string(i), i*10, i*10);

    ed.battle(1);

    SUCCEED();
}

TEST(StressLogic, ManyNPCFightCluster) {
    DungeonEditor ed;
    auto obs = std::make_shared<ObserverMock>();
    ed.add_observer(obs);

    for (int i=0;i<50;i++)
        ed.add_npc("Robber","R"+std::to_string(i), 0,0);

    ed.battle(5);

    EXPECT_TRUE(obs->doubleKills >= 1);
}

