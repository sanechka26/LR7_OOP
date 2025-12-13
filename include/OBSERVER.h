#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <mutex>

class OBSERVER
{
public:
    virtual void update(std::string message) = 0;
};

class Observer_File : public OBSERVER {
private:
    std::ofstream out;
    mutable std::mutex fileMutex;
public:
    Observer_File() {
        out.open("log.txt", std::ios::app);
        if (!out.is_open()) {
            throw std::runtime_error("Cannot open log file");
        }
    }

    ~Observer_File() {
        if (out.is_open()) {
            out.close();
        }
    }

    void update(std::string message) override {
        std::lock_guard<std::mutex> lock(fileMutex);
        out << message << std::endl;
    }
};

class Observer_CMD : public OBSERVER
{
private:
    mutable std::mutex coutMutex;
public:
    void update(std::string message) override {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cout << message << std::endl;
    };
};