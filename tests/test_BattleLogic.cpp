#include <gtest/gtest.h>
#include "../include/ORK.h"
#include "../include/DRUID.h"

TEST(BattleTest, ORKCanKillDRUID) {
    std::srand(42); // фиксируем seed для воспроизводимости
    
    ORK orc("Orc", 0, 0);
    DRUID druid("Malfurion", 0, 0); // расстояние = 0 < killRange(10)

    // Пробуем побить до победы
    bool orcWins = false;
    for (int i = 0; i < 100; ++i) {
        orc.fight(druid);
        if (!druid.getIsAlive()) {
            orcWins = true;
            break;
        }
    }

    // Теоретически, за 100 попыток друид почти наверняка умрёт
    // (шанс выжить 100 раз подряд: (50%)^100 — пренебрежимо мал)
    EXPECT_TRUE(orcWins);
}