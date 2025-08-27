#ifndef TIMER_HPP
#define TIMER_HPP

#include <chrono>

class Timer {
private:
    std::chrono::steady_clock::time_point startTime; // Start time of the game
    int duration; // Time limit in seconds

public:
    Timer();
    void setDuration(int seconds);
    void start(); // Starts the timer
    bool isTimeUp() const; // Checks if time limit is reached
    int getElapsedTime() const; // Returns elapsed time in seconds
};

#endif