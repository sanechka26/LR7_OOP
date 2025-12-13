#pragma once

#include "../include/NPCContaner.h"
#include "../include/SUBJECTS.h"
#include <thread>
#include <atomic>
#include <chrono>

class BATTLEVisitor
{
private:
    NPCContaner& contaner;
    SUBJECTS& subj;
    std::atomic<bool> running;
    std::thread movementThread;
    std::thread battleThread;
    std::thread displayThread;

    void movementLoop();
    void battleLoop();
    void displayLoop();

public:
    BATTLEVisitor(NPCContaner& c, SUBJECTS& s);
    ~BATTLEVisitor();

    void startBattle();
    void stopBattle();
};