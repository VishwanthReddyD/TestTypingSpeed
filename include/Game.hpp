#ifndef GAME_HPP
#define GAME_HPP

#include "Player.hpp"
#include "GameMode.hpp"
#include "Keyboard.hpp"
#include "ScoreManager.hpp"
#include "Timer.hpp"

class Game {
private:
    int timeLimit;          // Duration of the game in seconds
    Player* player;         // Player instance
    GameMode* currentMode;  // Polymorphic pointer to active game mode
    Keyboard* keyboard;     // Keyboard display
    ScoreManager* scoreManager; // Score handling
    Timer* timer;           // Time tracking

public:
    Game();
    ~Game();
    void startGame();            // Initiates game loop
    void displayMenu();          // Shows main menu
    void setTimeLimit(int minutes); // Sets game duration
    void run();                  // Runs the selected mode
};

#endif