#include "../include/BattleVisitor.h"
#include <cmath>
#include <iomanip>

BATTLEVisitor::BATTLEVisitor(NPCContaner& c, SUBJECTS& s) : contaner(c), subj(s), running(true) {}

BATTLEVisitor::~BATTLEVisitor() {
    stopBattle();
}

void BATTLEVisitor::startBattle() {
    movementThread = std::thread(&BATTLEVisitor::movementLoop, this);
    battleThread = std::thread(&BATTLEVisitor::battleLoop, this);
    displayThread = std::thread(&BATTLEVisitor::displayLoop, this);
}

void BATTLEVisitor::stopBattle() {
    running = false;
    if (movementThread.joinable()) movementThread.join();
    if (battleThread.joinable()) battleThread.join();
    if (displayThread.joinable()) displayThread.join();
}

void BATTLEVisitor::movementLoop() {
    while (running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        auto npcs = contaner.getAliveNPCs();
        for (auto npc : npcs) {
            npc->moveRandomly();
        }
    }
}

void BATTLEVisitor::battleLoop() {
    while (running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        auto npcs = contaner.getAliveNPCs();
        if (npcs.size() < 2) continue;

        for (size_t i = 0; i < npcs.size(); ++i) {
            for (size_t j = i + 1; j < npcs.size(); ++j) {
                double dx = npcs[i]->getX() - npcs[j]->getY();
                double dy = npcs[i]->getY() - npcs[j]->getY();
                double dist = std::sqrt(dx*dx + dy*dy);

                if (dist <= npcs[i]->getKillRange()) {
                    npcs[i]->fight(*npcs[j]);
                    if (!npcs[j]->getIsAlive()) {
                        std::string message = npcs[i]->getType() + " " + npcs[i]->getName() +
                                              " kill " + npcs[j]->getType() + " " + npcs[j]->getName();
                        subj.notifyObservers(message);
                    }
                }
                if (dist <= npcs[j]->getKillRange()) {
                    npcs[j]->fight(*npcs[i]);
                    if (!npcs[i]->getIsAlive()) {
                        std::string message = npcs[j]->getType() + " " + npcs[j]->getName() +
                                              " kill " + npcs[i]->getType() + " " + npcs[i]->getName();
                        subj.notifyObservers(message);
                    }
                }
            }
        }
    }
}

void BATTLEVisitor::displayLoop() {
    while (running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        auto npcs = contaner.getAliveNPCs();

        std::cout << "\n--- Map (100x100) ---\n";
        char map[100][100];
        for (int i = 0; i < 100; ++i) {
            for (int j = 0; j < 100; ++j) {
                map[i][j] = ' ';
            }
        }

        for (auto npc : npcs) {
            int x = static_cast<int>(npc->getX());
            int y = static_cast<int>(npc->getY());
            if (x >= 0 && x < 100 && y >= 0 && y < 100) {
                char symbol = ' ';
                if (npc->getType() == "ORK") symbol = 'O';
                else if (npc->getType() == "DRUID") symbol = 'D';
                else if (npc->getType() == "SLAVER") symbol = 'S';
                map[x][y] = symbol;
            }
        }

        for (int i = 0; i < 100; ++i) {
            for (int j = 0; j < 100; ++j) {
                std::cout << '[' << map[i][j] << ']';
            }
            std::cout << '\n';
        }
    }
}