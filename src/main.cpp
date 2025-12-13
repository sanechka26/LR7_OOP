#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <random>
#include <chrono>
#include <thread>
#include "../include/NPC.h"
#include "../include/DRUID.h"
#include "../include/ORK.h"
#include "../include/SLAVER.h"
#include "../include/NPCContaner.h"
#include "../include/NPCFactory.h"
#include "../include/OBSERVER.h"
#include "../include/SUBJECTS.h"
#include "../include/BattleVisitor.h"
#include <cstdlib>
#include <ctime>

int main() {
    try {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));

        NPCContaner container;
        NPCFactory factory;
        SUBJECTS subject;

        Observer_CMD consoleObserver;
        Observer_File fileObserver;
        subject.attach(&consoleObserver);
        subject.attach(&fileObserver);

        for (int i = 0; i < 50; ++i) {
            std::string type;
            int typeIndex = std::rand() % 3;
            switch (typeIndex) {
                case 0: type = "ORK"; break;
                case 1: type = "DRUID"; break;
                case 2: type = "SLAVER"; break;
            }
            std::string name = "NPC_" + std::to_string(i+1);
            int x = std::rand() % 101;
            int y = std::rand() % 101;
            factory.createNPC(container, type, name, x, y);
        }
        std::cout << "Creating 50 NPC.\n";

        BATTLEVisitor visitor(container, subject);
        visitor.startBattle();

        std::cout << "Game started....\n";
        std::this_thread::sleep_for(std::chrono::seconds(30));

        visitor.stopBattle();
        std::cout << "Game end.\n";

        std::cout << "\n--- Survived NPC ---\n";
        auto survivors = container.getAliveNPCs();
        if (survivors.empty()) {
            std::cout << "All NPC dead.\n";
        } else {
            for (const auto& npc : survivors) {
                std::cout << npc->getType() << " \"" << npc->getName()
                          << "\" @ (" << npc->getX() << ", " << npc->getY() << ")\n";
            }
        }

    } catch (const std::exception& e) {
        std::cerr << "Critical error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}