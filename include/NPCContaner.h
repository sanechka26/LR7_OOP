#pragma once

#include "../include/NPC.h"
#include <mutex>
#include <shared_mutex>
#include <vector>
#include <string>
#include <stdexcept>

class NPCContaner
{
private:
    std::vector<NPC*> pull;
    mutable std::shared_mutex mutex;

public:
    NPCContaner() = default;
    virtual ~NPCContaner();

    NPCContaner& add(NPC* other);
    bool hasName(std::string name) const;
    std::vector<NPC*> getAll() const;
    std::vector<NPC*> getAliveNPCs() const;
};