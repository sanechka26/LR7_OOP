#include "../include/ORK.h"

ORK::ORK(std::string name, int x, int y) : NPC(name, x, y, 20.0, 10.0) {}

std::string ORK::getType() const {
    return "ORK";
}