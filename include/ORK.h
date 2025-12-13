#pragma once
 
#include "../include/NPC.h"
#include <string>  

class ORK : public NPC
{
public:
    ORK(std::string name, int x, int y);
    std::string getType() const override;
};