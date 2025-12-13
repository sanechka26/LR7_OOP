#include "../include/NPCContaner.h"

NPCContaner::~NPCContaner() {
    for (auto npc : pull) {
        delete npc;
    }
}

NPCContaner& NPCContaner::add(NPC* other) {
    if (other == nullptr) 
    {
        throw std::invalid_argument("NPC pointer is null");
    }
    std::lock_guard<std::shared_mutex> lock(mutex);
    pull.push_back(other);
    return *this;
}

// NPCContaner& NPCContaner::remove(std::string name) {
//     std::lock_guard<std::shared_mutex> lock(mutex);
//     for (auto it = pull.begin(); it != pull.end(); ++it)
//     {
//         if ((*it)->getName() == name)
//         {
//             delete *it;
//             pull.erase(it);
//             break;
//         }
//     }
//     return *this;
// }

bool NPCContaner::hasName(std::string name) const {
    std::shared_lock<std::shared_mutex> lock(mutex);
    for (const auto& i : pull)
    {
        if (i->getName() == name)
        {
            return true;
        }
    }
    return false;
}

std::vector<NPC*> NPCContaner::getAll() const {
    std::shared_lock<std::shared_mutex> lock(mutex);
    return pull;
}

std::vector<NPC*> NPCContaner::getAliveNPCs() const {
    std::shared_lock<std::shared_mutex> lock(mutex);
    std::vector<NPC*> alive;
    for (const auto& npc : pull) {
        if (npc->getIsAlive()) {
            alive.push_back(npc);
        }
    }
    return alive;
}