#include <gtest/gtest.h>
#include <memory>
#include "NPC.h"
#include "Visitor.h"
#include "Factory.h"
#include "Observer.h"

// Вспомогательный класс для теста Наблюдателя
class TestLogger : public Observer {
public:
    std::string last_msg;
    void update(const std::string& message) override {
        last_msg = message;
    }
};

// --- ТЕСТ ФАБРИКИ ---
TEST(FactoryTest, CreateCorrectTypes) {
    auto k = Factory::create("Knight", "K1", 10, 10);
    auto d = Factory::create("Druid", "D1", 20, 20);
    auto e = Factory::create("Elf", "E1", 30, 30);

    ASSERT_NE(k, nullptr);
    ASSERT_NE(d, nullptr);
    ASSERT_NE(e, nullptr);

    EXPECT_EQ(k->type, KNIGHT);
    EXPECT_EQ(d->type, DRUID);
    EXPECT_EQ(e->type, ELF);
}

// --- ТЕСТЫ ДВИЖЕНИЯ ---
TEST(NPCTest, MovementBoundaries) {
    auto k = Factory::create("Knight", "K1", 0, 0);
    
    // Проверка выхода за границы (карта 100x100)
    k->move(-50, -50, 100, 100);
    EXPECT_GE(k->coords.x, 0);
    EXPECT_GE(k->coords.y, 0);

    k->move(200, 200, 100, 100);
    EXPECT_LE(k->coords.x, 100);
    EXPECT_LE(k->coords.y, 100);
}

TEST(NPCTest, DeadNpcNoMove) {
    auto k = Factory::create("Knight", "K1", 50, 50);
    k->kill(); 
    k->move(10, 10, 100, 100);
    EXPECT_EQ(k->coords.x, 50);
    EXPECT_EQ(k->coords.y, 50);
}

// --- ТЕСТЫ БОЯ (Вариант 11) ---

TEST(BattleLogic, KnightKillsElf) {
    auto knight = Factory::create("Knight", "Knight", 10, 10);
    auto elf = Factory::create("Elf", "Elf", 11, 11);
    auto visitor = std::make_shared<BattleVisitor>();

    // Цикл нужен, так как есть кубики (шанс убийства)
    int attempts = 0;
    while(elf->isAlive() && attempts < 1000) {
        knight->accept(visitor, elf);
        attempts++;
    }
    EXPECT_FALSE(elf->isAlive());
}

TEST(BattleLogic, KnightDoesNotKillDruid) {
    auto knight = Factory::create("Knight", "Knight", 10, 10);
    auto druid = Factory::create("Druid", "Druid", 11, 11);
    auto visitor = std::make_shared<BattleVisitor>();

    // По правилам 11 варианта Рыцарь НЕ убивает Друида
    druid->accept(visitor, knight);
    EXPECT_TRUE(druid->isAlive());
}

TEST(BattleLogic, DruidKillsDruid) {
    auto d1 = Factory::create("Druid", "D1", 10, 10);
    auto d2 = Factory::create("Druid", "D2", 11, 11);
    auto visitor = std::make_shared<BattleVisitor>();

    int attempts = 0;
    while(d2->isAlive() && attempts < 1000) {
        d1->accept(visitor, d2);
        attempts++;
    }
    EXPECT_FALSE(d2->isAlive());
}

TEST(BattleLogic, ElfKillsKnightAndDruid) {
    auto elf = Factory::create("Elf", "Elf", 10, 10);
    auto knight = Factory::create("Knight", "K", 11, 11);
    auto druid = Factory::create("Druid", "D", 12, 12);
    auto visitor = std::make_shared<BattleVisitor>();

    // Эльф убивает обоих
    int attempts = 0;
    while((knight->isAlive() || druid->isAlive()) && attempts < 1000) {
        elf->accept(visitor, knight);
        elf->accept(visitor, druid);
        attempts++;
    }
    EXPECT_FALSE(knight->isAlive());
    EXPECT_FALSE(druid->isAlive());
}

// --- ТЕСТ НАБЛЮДАТЕЛЯ ---
TEST(ObserverTest, NotificationWorks) {
    auto knight = Factory::create("Knight", "Killer", 10, 10);
    auto elf = Factory::create("Elf", "Victim", 11, 11);
    auto visitor = std::make_shared<BattleVisitor>();
    
    auto logger = std::make_shared<TestLogger>();
    knight->attach(logger.get());

    while(elf->isAlive()) {
        knight->accept(visitor, elf);
    }

    EXPECT_FALSE(logger->last_msg.empty());
    // Проверяем, что в логе есть имена
    EXPECT_TRUE(logger->last_msg.find("Killer") != std::string::npos);
    EXPECT_TRUE(logger->last_msg.find("Victim") != std::string::npos);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}