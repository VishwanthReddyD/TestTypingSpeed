#include "EasyMode.hpp"
#include "Console.hpp"
#include "Keyboard.hpp"
#include "NonBlockingInput.hpp"
#include <cstdlib>
#include <ctime>
#include <cstring>

EasyMode::EasyMode(int level, Player* player, Timer* timer)
    : GameMode(level, player, timer) {
    // Generate random words (simplified for demonstration)
    srand(time(0));
    const std::string wordList[] = {"cat", "dog", "sun", "moon", "star"};
    for (int i = 0; i < 5; ++i) {
        words.push_back(wordList[rand() % 5]);
    }
}

void EasyMode::run() {
    Console::clear();
    Console::setBufferSize(200, 48);
    int wordsTyped = 0, mistakes = 0;

    Console::setCursorPosition(33, 2);
    Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    DWORD written; WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Easy Mode - Type the words shown", 32, &written, nullptr);

    Keyboard kb; kb.setOrigin(10, 20); kb.drawKeyboard();

    // Keep generating words until time is up
    const std::string wordList[] = {"cat", "dog", "sun", "moon", "star"};
    while (!timer->isTimeUp()) {
        std::string target = wordList[rand() % 5];

        // Clear previous render, then draw label and target baseline
        Console::clearRegion(33, 6, 120);
        Console::clearRegion(33, 7, 120);
        Console::clearRegion(33, 8, 120);
        Console::setCursorPosition(33, 6);
        Console::setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Type:", 5, &written, nullptr);
        Console::writeProgress(40, 6, target, 0,
            FOREGROUND_GREEN | FOREGROUND_INTENSITY,
            FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        // Per-character typing (no space required)
        int idx = 0;
        while (!timer->isTimeUp() && idx < static_cast<int>(target.size())) {
            if (NonBlockingInput::hasKey()) {
                int ch = NonBlockingInput::getChar();
                if (ch == 8) { if (idx > 0) idx--; }
                else if (ch >= 32 && ch <= 126) {
                    if (target[idx] != static_cast<char>(ch)) { mistakes++; }
                    if (target[idx] == static_cast<char>(ch)) { idx++; }
                    Console::writeProgress(40, 6, target, idx,
                        FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                        FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                }
            }
        }
        if (timer->isTimeUp()) break;
        if (idx == static_cast<int>(target.size())) {
            ++wordsTyped;
            Console::setCursorPosition(33, 10);
            Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Correct!                 ", 24, &written, nullptr);
        } else {
            ++mistakes;
            Console::setCursorPosition(33, 10);
            Console::setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Mistake! Try again.      ", 24, &written, nullptr);
        }
        // brief visual ack; immediately move to next word if time remains
        if (timer->isTimeUp()) break;
    }
    int score = calculateScore(wordsTyped, mistakes);
    player->updateScore(score);
    int speed = wordsTyped * 60 / (timer->getElapsedTime() + 1);
    player->setSpeed(speed);

    Console::setCursorPosition(33, 12);
    Console::setColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    char out[64]; std::snprintf(out, sizeof(out), "Score: %d, Speed: %d WPM   ", score, speed);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), out, static_cast<DWORD>(strlen(out)), &written, nullptr);
}

int EasyMode::calculateScore(int wordsTyped, int mistakes) {
    return wordsTyped * 10 - mistakes * 3; // Scoring for Easy mode
}