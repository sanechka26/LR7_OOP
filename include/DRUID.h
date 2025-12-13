#pragma once
 
#include "../include/NPC.h"
#include <string>  

class DRUID : public NPC
{
public:
    DRUID(std::string name, int x, int y);
    std::string getType() const override;
};