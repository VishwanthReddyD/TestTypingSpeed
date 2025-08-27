#ifndef GAMEMODE_HPP
#define GAMEMODE_HPP

#include "Player.hpp"
#include "Timer.hpp"

class GameMode {
protected:
    int level; // Mode identifier (e.g., 1 for Beginner)
    Player* player; // Reference to player
    Timer* timer;   // Reference to timer

public:
    GameMode(int level, Player* player, Timer* timer);
    virtual ~GameMode() = default;
    virtual void run() = 0; // Pure virtual method for mode-specific logic
    virtual int calculateScore(int words, int mistakes);
    int getLevel() const;
};

#endif