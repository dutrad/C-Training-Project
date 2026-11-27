#include "Timer.h"
#include <stdexcept>
#include <iostream>
#include <cmath>

Timer::Timer(const std::string& name)
    : m_name(name)
{
}

Timer::~Timer()
{
    auto avgDuration = 0.0;
    for (const auto& duration : m_durationsMiliseconds) {
        avgDuration += duration;
    }
    avgDuration /= m_durationsMiliseconds.size();

    
    auto variance = 0.0;
    for (const auto& duration : m_durationsMiliseconds) {
        auto diff = duration - avgDuration;
        variance += diff * diff;
    }
    variance /= m_durationsMiliseconds.size();
    auto stddev = std::sqrt(variance);

    std::string stats = "Timer [" + m_name + "] statistics:\n";
    stats += "Average duration: " + std::to_string(avgDuration) + " ms\n";
    stats += "Standard deviation: " + std::to_string(stddev) + " ms\n";
    std::cout << stats;
}

void Timer::start()
{
    if (m_startTime.time_since_epoch().count() != 0) {
        throw std::runtime_error("Timer already started");
    }

    m_startTime = std::chrono::high_resolution_clock::now();
}

void Timer::stop()
{
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - m_startTime);
    m_durationsMiliseconds.push_back(duration.count());
    m_startTime = std::chrono::time_point<std::chrono::high_resolution_clock>();
}
