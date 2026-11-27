#pragma once

#include <string>
#include <chrono>
#include <vector>

class Timer {
public:
    Timer(const std::string& name = "");
    ~Timer();

    void start();
    void stop();
private:
    std::string m_name;
    std::chrono::time_point<std::chrono::high_resolution_clock> m_startTime;
    std::vector<double> m_durationsMiliseconds;
};
