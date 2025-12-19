#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <mutex>

class Observer {
public:
    virtual void update(const std::string& message) = 0;
    virtual ~Observer() = default;
};

// Глобальный мьютекс для печати
inline std::mutex cout_mutex;

class ConsoleLogger : public Observer {
public:
    void update(const std::string& msg) override {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "[LOG]: " << msg << std::endl;
    }
};

class FileLogger : public Observer {
    std::ofstream file{"log.txt", std::ios::app};
public:
    void update(const std::string& msg) override {
        static std::mutex file_mutex;
        std::lock_guard<std::mutex> lock(file_mutex);
        if (file.is_open()) file << msg << std::endl;
    }
};

class Subject {
    std::vector<Observer*> observers;
public:
    void attach(Observer* obs) { observers.push_back(obs); }
    void notify(const std::string& msg) {
        for (auto* obs : observers) obs->update(msg);
    }
};