#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>

class Player {
private:
    std::string name;
    int score;
    int speed; // Typing speed in words/characters per minute

public:
    Player();
    std::string getName() const;
    void setName(const std::string& name);
    void updateScore(int points);
    void setSpeed(int speed);
    int getScore() const;
    int getSpeed() const;
};

#endif