#include "../include/SLAVER.h"

SLAVER::SLAVER(std::string name, int x, int y) : NPC(name, x, y, 10.0, 10.0) {}

std::string SLAVER::getType() const {
    return "SLAVER";
}