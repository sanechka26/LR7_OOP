#include "../include/DRUID.h"

DRUID::DRUID(std::string name, int x, int y) : NPC(name, x, y, 10.0, 10.0) {}

std::string DRUID::getType() const {
    return "DRUID";
}