#include "Game.hpp"
#include "BeginnerMode.hpp"
#include "EasyMode.hpp"
#include "NormalMode.hpp"
#include "HardMode.hpp"
#include <iostream>
#include "Console.hpp"
#include <windows.h>
#include "NonBlockingInput.hpp"

Game::Game() : timeLimit(30), player(new Player()), currentMode(nullptr),
               keyboard(new Keyboard()), scoreManager(new ScoreManager()),
               timer(new Timer()) {}

Game::~Game() {
    delete player;
    delete currentMode;
    delete keyboard;
    delete scoreManager;
    delete timer;
}

void Game::startGame() {
    while (true) {
        displayMenu();
        // Non-blocking single-key read
        int choice = 0;
        while (!NonBlockingInput::hasKey()) { /* spin */ }
        choice = NonBlockingInput::getChar();

        if (choice == '1') {
            // Mode selection
            Console::clear();
            Console::setCursorPosition(33, 5);
            DWORD written; Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Select Mode:", 12, &written, nullptr);
            Console::setCursorPosition(33, 7); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "1. Beginner", 12, &written, nullptr);
            Console::setCursorPosition(33, 8); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "2. Easy", 8, &written, nullptr);
            Console::setCursorPosition(33, 9); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "3. Normal", 10, &written, nullptr);
            Console::setCursorPosition(33,10); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "4. Hard", 8, &written, nullptr);

            int mode = 0; while (!NonBlockingInput::hasKey()) { /* wait */ } mode = NonBlockingInput::getChar();
            switch (mode) {
                case '1': currentMode = new BeginnerMode(1, player, timer); break;
                case '2': currentMode = new EasyMode(2, player, timer); break;
                case '3': currentMode = new NormalMode(3, player, timer); break;
                case '4': currentMode = new HardMode(4, player, timer); break;
                default: continue; // back to main menu
            }
            run();
        } else if (choice == '2') {
            // Scorecard
            Console::clear();
            Console::setCursorPosition(33, 5);
            DWORD written; Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "\t\t\t....The scores are...", 31, &written, nullptr);
            Console::setCursorPosition(33, 7);
            scoreManager->displayScorecard();
            Console::setCursorPosition(33, 20);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Press any key to return", 23, &written, nullptr);
            while (!NonBlockingInput::hasKey()) {}
            NonBlockingInput::getChar();
        } else if (choice == '3') {
            // Time limit submenu (like original C)
            Console::clear();
            Console::setCursorPosition(33, 5);
            DWORD written; Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Set the time limit (minutes):", 30, &written, nullptr);
            Console::setCursorPosition(33, 7); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "0. 0.5 minute", 14, &written, nullptr);
            Console::setCursorPosition(33, 8); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "1. 1 minute", 12, &written, nullptr);
            Console::setCursorPosition(33, 9); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "2. 2 minutes", 13, &written, nullptr);
            Console::setCursorPosition(33,10); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "3. 5 minutes", 13, &written, nullptr);
            Console::setCursorPosition(33,11); WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "4. Back to main menu", 22, &written, nullptr);

            int tSel = 0; while (!NonBlockingInput::hasKey()) { /* wait */ } tSel = NonBlockingInput::getChar();
            switch (tSel) {
                case '0': timeLimit = 30; timer->setDuration(timeLimit); break;
                case '1': timeLimit = 60; timer->setDuration(timeLimit); break;
                case '2': timeLimit = 120; timer->setDuration(timeLimit); break;
                case '3': timeLimit = 300; timer->setDuration(timeLimit); break;
                case '4': default: break; // back
            }
        } else if (choice == '0') {
            Console::clear();
            Console::setCursorPosition(33, 7);
            DWORD written; WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Exiting...", 10, &written, nullptr);
            break;
        } else if (choice == '4') { // Help
            Console::clear();
            Console::setCursorPosition(33, 5);
            DWORD written; Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "#......Rules of the Game......#", 31, &written, nullptr);
            Console::setCursorPosition(33, 7);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Enter your name as player name", 30, &written, nullptr);
            Console::setCursorPosition(33, 8);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Set the time limit from menu", 27, &written, nullptr);
            Console::setCursorPosition(33, 9);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Select level and type as fast as you can", 41, &written, nullptr);
            Console::setCursorPosition(33, 12);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Press any key to return", 23, &written, nullptr);
            while (!NonBlockingInput::hasKey()) {}
            NonBlockingInput::getChar();
        } else if (choice == '5') { // About
            Console::clear();
            Console::setCursorPosition(33, 7);
            DWORD written; Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "This project is an OOPS port of the classic C version", 55, &written, nullptr);
            Console::setCursorPosition(33, 9);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Contributors: M Ravindra Reddy, D Vishwanth Reddy, N Hari Naik, A Sethu Raman, G Phanindra Kumar", 110, &written, nullptr);
            Console::setCursorPosition(33, 12);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Press any key to return", 23, &written, nullptr);
            while (!NonBlockingInput::hasKey()) {}
            NonBlockingInput::getChar();
        }
    }
}

void Game::displayMenu() {
    Console::clear();
    Console::setBufferSize(200, 48);
    // Header like original
    DWORD written;
    Console::writeAt(50, 2, "TYPING SPEED TEST", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    // Time (skipped for brevity)
    Console::writeAt(33, 6, ".......................", FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33, 7, "Enter player's name::", FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    // We do not prompt every time; if player name empty, ask using blocking std::getline just once at startup
    if (player->getName() == "Player") {
        std::string name; std::getline(std::cin, name); if (!name.empty()) player->setName(name);
    }
    Console::writeAt(33, 8, ".......................", FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,10, "#..MAIN MENU..#", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,11, ".......................", FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,12, "1.startgame", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,13, "2.scorecard", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,14, "3.Set the time limit::", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,15, "4.Help", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,16, "5.About me", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,17, "0.exit", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    Console::writeAt(33,19, "Enter your choice:", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void Game::setTimeLimit(int minutes) {
    timeLimit = minutes * 60; // Convert minutes to seconds
    timer->setDuration(timeLimit);
}

void Game::run() {
    if (!currentMode) {
        std::cout << "No game mode selected!\n";
        return;
    }
    timer->start();
    currentMode->run();
    scoreManager->saveScore(player, currentMode->getLevel());
    // Show scorecard and wait for user before returning to menu
    Console::clear();
    Console::setCursorPosition(33, 5);
    DWORD written; Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "\t\t\t....The scores are...", 31, &written, nullptr);
    Console::setCursorPosition(33, 7);
    scoreManager->displayScorecard();
    Console::setCursorPosition(10, 18);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Press any key to return", 23, &written, nullptr);
    while (!NonBlockingInput::hasKey()) {}
    NonBlockingInput::getChar();
}