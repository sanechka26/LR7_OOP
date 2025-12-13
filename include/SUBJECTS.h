#pragma once

#include "../include/OBSERVER.h"
#include <vector>
#include <algorithm>
#include <mutex>

class SUBJECTS
{
private:
    std::vector<OBSERVER*> obs_list;
    mutable std::mutex mutex;

public:
    SUBJECTS() = default;
    ~SUBJECTS() = default;
    SUBJECTS& attach(OBSERVER* observer);
    SUBJECTS& detach(OBSERVER* observer);
    void notifyObservers(std::string message) noexcept;
};