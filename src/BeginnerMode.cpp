#include "BeginnerMode.hpp"
#include "Console.hpp"
#include "Keyboard.hpp"
#include "NonBlockingInput.hpp"
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cstdio>

BeginnerMode::BeginnerMode(int level, Player* player, Timer* timer)
    : GameMode(level, player, timer) {
    // Generate random characters to type
    srand(time(0));
    for (int i = 0; i < 10; ++i) {
        characters.push_back('a' + (rand() % 26)); // Random lowercase letters
    }
}

void BeginnerMode::run() {
    Console::clear();
    Console::setBufferSize(200, 48);
    int charsTyped = 0, mistakes = 0;

    // Render header
    Console::setCursorPosition(33, 2);
    Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    DWORD written; WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Beginner Mode - Type the characters shown", 43, &written, nullptr);

    // Draw keyboard layout for guidance
    Keyboard kb; kb.setOrigin(15, 30); kb.drawKeyboard();

    // Keep producing random characters until time is up
    while (!timer->isTimeUp()) {
        char target = 'a' + (rand() % 26);

        // Show target char
        Console::setCursorPosition(33, 6);
        Console::setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "Type: %c   ", target);
        WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), buf, static_cast<DWORD>(strlen(buf)), &written, nullptr);
        // Progress area: we draw green when correct
        Console::writeProgress(33, 8, std::string(1, target), 0,
            FOREGROUND_GREEN | FOREGROUND_INTENSITY,
            FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        // Wait for a key without Enter
        int ch = -1;
        while (!timer->isTimeUp()) {
            if (NonBlockingInput::hasKey()) { ch = NonBlockingInput::getChar(); break; }
        }
        if (timer->isTimeUp()) break;

        if (ch != target) {
            mistakes++;
            Console::setCursorPosition(33, 8);
            Console::setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Mistake! Try again.      ", 24, &written, nullptr);
        } else {
            charsTyped++;
            Console::writeProgress(33, 8, std::string(1, target), 1,
                FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        }
    }
    int score = calculateScore(charsTyped, mistakes);
    player->updateScore(score);
    int speed = charsTyped * 60 / (timer->getElapsedTime() + 1);
    player->setSpeed(speed);

    Console::setCursorPosition(33, 10);
    Console::setColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    char out[64]; std::snprintf(out, sizeof(out), "Score: %d, Speed: %d CPM   ", score, speed);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), out, static_cast<DWORD>(strlen(out)), &written, nullptr);
}

int BeginnerMode::calculateScore(int charsTyped, int mistakes) {
    return charsTyped * 5 - mistakes * 2; // Simplified scoring for Beginner mode
}