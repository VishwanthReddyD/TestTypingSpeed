#include "NormalMode.hpp"
#include "Console.hpp"
#include "Keyboard.hpp"
#include "NonBlockingInput.hpp"
#include <cstdlib>
#include <ctime>
#include <cstring>

NormalMode::NormalMode(int level, Player* player, Timer* timer)
    : GameMode(level, player, timer) {
    // Generate random sentences (simplified for demonstration)
    srand(time(0));
    const std::string sentenceList[] = {
        "The sun is bright.",
        "A dog runs fast.",
        "Birds fly high in the sky."
    };
    for (int i = 0; i < 3; ++i) {
        sentences.push_back(sentenceList[rand() % 3]);
    }
}

void NormalMode::run() {
    Console::clear();
    Console::setBufferSize(200, 48);
    int sentencesTyped = 0, mistakes = 0;

    Console::setCursorPosition(33, 2);
    Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    DWORD written; WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Normal Mode - Type the sentence", 31, &written, nullptr);

    Keyboard kb; kb.setOrigin(10, 20); kb.drawKeyboard();

    // Time-based loop: keep serving sentences until timer ends
    const std::string sentenceList[] = {
        "No one will come after me",
        "She likes to paint by herself",
        "We went fishing after school",
        "You are very lazy"
    };
    while (!timer->isTimeUp()) {
        std::string target = sentenceList[rand() % 4];

        Console::clearRegion(33, 6, 120);
        Console::clearRegion(33, 7, 120);
        Console::clearRegion(33, 8, 120);
        Console::setCursorPosition(33, 6);
        Console::setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
        WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Enter the below sentence:", 27, &written, nullptr);
        Console::writeProgress(33, 8, target, 0,
            FOREGROUND_GREEN | FOREGROUND_INTENSITY,
            FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        std::string input;
        int idx = 0;
        while (!timer->isTimeUp() && idx < static_cast<int>(target.size())) {
            if (NonBlockingInput::hasKey()) {
                int ch = NonBlockingInput::getChar();
                if (ch == 8) {
                    if (idx > 0) { idx--; input.pop_back(); }
                } else if (ch >= 32 && ch <= 126) {
                    input.push_back(static_cast<char>(ch));
                    if (target[idx] != static_cast<char>(ch)) { mistakes++; }
                    if (target[idx] == static_cast<char>(ch)) { idx++; }
                    // progress coloring: done in green, pending cyan (overwrite same line)
                    Console::writeProgress(33, 8, target, idx,
                        FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                        FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
                }
            }
        }
        if (timer->isTimeUp()) break;
        if (idx == static_cast<int>(target.size())) {
            sentencesTyped++;
            Console::setCursorPosition(33, 10);
            Console::setColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), "Correct!                 ", 24, &written, nullptr);
        }
    }
    int score = calculateScore(sentencesTyped, mistakes);
    player->updateScore(score);
    int speed = sentencesTyped * 60 / (timer->getElapsedTime() + 1);
    player->setSpeed(speed);

    Console::setCursorPosition(33, 12);
    Console::setColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    char out[64]; std::snprintf(out, sizeof(out), "Score: %d, Speed: %d SPM   ", score, speed);
    WriteConsoleA(GetStdHandle(STD_OUTPUT_HANDLE), out, static_cast<DWORD>(strlen(out)), &written, nullptr);
}

int NormalMode::calculateScore(int sentencesTyped, int mistakes) {
    return sentencesTyped * 15 - mistakes * 5; // Scoring for Normal mode
}