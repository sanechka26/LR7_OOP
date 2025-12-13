#pragma once

#include <string>
#include <cstdlib>
#include <cmath>

class NPC
{
private:
    std::string name;
    int x;
    int y;
    bool isAlive;
    int walkRange;
    int killRange;

public:
    NPC(std::string name, int x, int y, int walkRange, int killRange);
    virtual ~NPC() = default;

    virtual std::string getType() const = 0;

    virtual void fight(NPC& other);

    std::string getName() const;
    int getX() const;
    int getY() const;
    bool getIsAlive() const;
    int getWalkRange() const;
    int getKillRange() const;

    void moveRandomly();
    void setIsAlive(bool alive);
};