#include <gtest/gtest.h>
#include "../include/NPCContaner.h"
#include "../include/ORK.h"

TEST(NPCContanerTest, AddAndGet) {
    NPCContaner container;
    ORK* orc = new ORK("Thrall", 0, 0);
    container.add(orc);

    auto all = container.getAll();
    EXPECT_EQ(all.size(), 1);
    EXPECT_EQ(all[0]->getName(), "Thrall");

    auto alive = container.getAliveNPCs();
    EXPECT_EQ(alive.size(), 1);
}