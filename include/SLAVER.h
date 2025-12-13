#pragma once
 
#include "../include/NPC.h"
#include <string>  

class SLAVER : public NPC
{
public:
    SLAVER(std::string name, int x, int y);
    std::string getType() const override;
};