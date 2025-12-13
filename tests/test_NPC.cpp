#include <gtest/gtest.h>
#include "../include/NPC.h"
#include "../include/ORK.h"
#include "../include/DRUID.h"
#include "../include/SLAVER.h"

TEST(NPCTest, ORKCreation) {
    ORK orc("Grom", 10, 20);
    EXPECT_EQ(orc.getName(), "Grom");
    EXPECT_EQ(orc.getX(), 10);
    EXPECT_EQ(orc.getY(), 20);
    EXPECT_EQ(orc.getType(), "ORK");
    EXPECT_EQ(orc.getWalkRange(), 20);
    EXPECT_EQ(orc.getKillRange(), 10);
    EXPECT_TRUE(orc.getIsAlive());
}

TEST(NPCTest, MoveWithinBounds) {
    ORK orc("Test", 50, 50);
    // Двигаем много раз — координаты не должны выйти за [0,100]
    for (int i = 0; i < 100; ++i) {
        orc.moveRandomly();
        EXPECT_GE(orc.getX(), 0);
        EXPECT_LE(orc.getX(), 100);
        EXPECT_GE(orc.getY(), 0);
        EXPECT_LE(orc.getY(), 100);
    }
}