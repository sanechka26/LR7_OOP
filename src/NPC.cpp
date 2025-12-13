#include "../include/NPC.h"
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <ctime>

NPC::NPC(std::string name, int x, int y, int walkRange, int killRange)
    : name(name), x(x), y(y), isAlive(true), walkRange(walkRange), killRange(killRange)
{}

std::string NPC::getName() const {
    return name;
}

int NPC::getX() const {
    return x;
}

int NPC::getY() const {
    return y;
}

bool NPC::getIsAlive() const {
    return isAlive;
}

int NPC::getWalkRange() const {
    return walkRange;
}

int NPC::getKillRange() const {
    return killRange;
}

void NPC::setIsAlive(bool alive) {
    isAlive = alive;
}

void NPC::moveRandomly() {
    if (!isAlive) return;
    int maxSteps = static_cast<int>(walkRange);
    int steps = std::rand() % (maxSteps + 1);
    if (steps == 0) return;
    int dir = std::rand() % 4;
    switch (dir) {
        case 0: x += steps; break;
        case 1: x -= steps; break;
        case 2: y += steps; break;
        case 3: y -= steps; break;
    }
    x = std::max(0, std::min(100, x));
    y = std::max(0, std::min(100, y));
}

void NPC::fight(NPC& other) {
    if (!isAlive || !other.getIsAlive()) return;
    int attack = std::rand() % 6 + 1;
    int defense = std::rand() % 6 + 1;
    if (attack > defense) {
        other.setIsAlive(false);
    }
}