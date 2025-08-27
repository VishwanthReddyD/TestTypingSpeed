#include "Timer.hpp"

Timer::Timer() : duration(30) {} // Default duration: 30 seconds

void Timer::setDuration(int seconds) {
    duration = seconds;
}

void Timer::start() {
    startTime = std::chrono::steady_clock::now();
}

bool Timer::isTimeUp() const {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count();
    return elapsed >= duration;
}

int Timer::getElapsedTime() const {
    auto now = std::chrono::steady_clock::now();
    return static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count());
}