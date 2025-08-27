#include "HardMode.hpp"
#include "Console.hpp"
#include "Keyboard.hpp"
#include "NonBlockingInput.hpp"
#include <cstdlib>
#include <ctime>
#include <cstring>

HardMode::HardMode(int level, Player* player, Timer* timer)
    : GameMode(level, player, timer) {
    // Generate random paragraphs (simplified for demonstration)
    srand(time(0));
    const std::string paragraphList[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "In the middle of difficulty lies opportunity."
    };
    for (int i = 0; i < 2; ++i) {
        paragraphs.push_back(paragraphList[rand() % 3]);
    }
}

void HardMode::run() {
    Console::clear();
    Console::setBufferSize(200, 48);
    int paragraphsTyped = 0, mistakes = 0;

    Console::setCursorPosition(33, 2);
    Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    DWORD written; WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Hard Mode - Type the paragraph", 31, &written, nullptr);

    Keyboard kb; kb.setOrigin(10, 20); kb.drawKeyboard();

    // Time-based loop: keep serving paragraphs until timer ends
    const std::string paragraphList[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "In the middle of difficulty lies opportunity."
    };
    while (!timer->isTimeUp()) {
        std::string target = paragraphList[rand() % 3];

        // Render baseline target (wrapping could be added later, single line like C normal screen is fine)
        Console::clearRegion(33, 6, 120);
        Console::clearRegion(33, 7, 120);
        Console::clearRegion(33, 8, 120);
        Console::setCursorPosition(33, 6);
        Console::setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Enter the below paragraph:", 28, &written, nullptr);
        Console::writeProgress(33, 8, target, 0,
            FOREGROUND_GREEN | FOREGROUND_INTENSITY,
            FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        // Input with inline corrections, across wrapped lines
        std::string input; int idx = 0;
        while (!timer->isTimeUp() && idx < static_cast<int>(target.size())) {
            if (NonBlockingInput::hasKey()) {
                int ch = NonBlockingInput::getChar();
                if (ch == 8) {
                    if (idx > 0) { idx--; input.pop_back(); }
                } else if (ch >= 32 && ch <= 126) {
                    input.push_back(static_cast<char>(ch));
                    char t = target[idx];
                    if (t != static_cast<char>(ch)) {
                        mistakes++;
                    } else {
                        idx++;
                    }
                    Console::writeProgress(33, 8, target, idx,
                        FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                        FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                }
            }
        }
        if (timer->isTimeUp()) break;
        if (idx == static_cast<int>(target.size())) {
            paragraphsTyped++;
            Console::setCursorPosition(33, 10);
            Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Correct!                 ", 24, &written, nullptr);
        }
    }
    int score = calculateScore(paragraphsTyped, mistakes);
    player->updateScore(score);
    int speed = paragraphsTyped * 60 / (timer->getElapsedTime() + 1);
    player->setSpeed(speed);

    Console::setCursorPosition(33, 14);
    Console::setColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    char out[64]; std::snprintf(out, sizeof(out), "Score: %d, Speed: %d PPM   ", score, speed);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), out, static_cast<DWORD>(strlen(out)), &written, nullptr);
}

int HardMode::calculateScore(int paragraphsTyped, int mistakes) {
    return paragraphsTyped * 20 - mistakes * 7; // Scoring for Hard mode
}