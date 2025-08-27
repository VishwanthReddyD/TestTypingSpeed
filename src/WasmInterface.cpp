#include "WasmInterface.hpp"
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Global instance for WASM functions
static WasmInterface* g_interface = nullptr;

WasmInterface::WasmInterface() 
    : currentMode(1), timeLimit(300), currentScore(0), 
      wordsTyped(0), mistakes(0), gameActive(false), 
      currentWordIndex(0) {
    
    // Initialize word lists for different modes
    beginnerWords = {"cat", "dog", "sun", "moon", "star", "tree", "book", "door", "fish", "bird"};
    easyWords = {"hello", "world", "computer", "program", "coding", "software", "developer", "algorithm", "database", "network"};
    normalWords = {"programming", "algorithm", "database", "framework", "interface", "component", "architecture", "deployment", "optimization", "maintenance"};
    hardWords = {"supercalifragilisticexpialidocious", "pneumonoultramicroscopicsilicovolcanoconios", "antidisestablishmentarianism", "floccinaucinihilipilification", "hippopotomonstrosesquippedaliophobia"};
    
    // Seed random number generator
    srand(time(0));
    
    // Set global instance
    g_interface = this;
}

void WasmInterface::startGame(int mode, int timeMinutes) {
    currentMode = mode;
    timeLimit = timeMinutes * 60;
    currentScore = 0;
    wordsTyped = 0;
    mistakes = 0;
    gameActive = true;
    currentWordIndex = 0;
    
    // Get first word
    currentWord = getNextWord();
}

void WasmInterface::endGame() {
    gameActive = false;
}

bool WasmInterface::isGameActive() const {
    return gameActive;
}

std::string WasmInterface::getCurrentWord() const {
    return currentWord;
}

std::string WasmInterface::getNextWord() {
    std::vector<std::string>* wordList = nullptr;
    
    switch (currentMode) {
        case 1: wordList = &beginnerWords; break;
        case 2: wordList = &easyWords; break;
        case 3: wordList = &normalWords; break;
        case 4: wordList = &hardWords; break;
        default: wordList = &easyWords; break;
    }
    
    if (wordList->empty()) return "";
    
    // Get random word from the list
    int randomIndex = rand() % wordList->size();
    currentWord = (*wordList)[randomIndex];
    currentWordIndex++;
    
    return currentWord;
}

bool WasmInterface::checkWord(const std::string& input) {
    if (input == currentWord) {
        wordsTyped++;
        currentScore += 10;
        currentWord = getNextWord();
        return true;
    } else {
        mistakes++;
        currentScore = std::max(0, currentScore - 3);
        return false;
    }
}

int WasmInterface::getTotalWords() const {
    switch (currentMode) {
        case 1: return beginnerWords.size();
        case 2: return easyWords.size();
        case 3: return normalWords.size();
        case 4: return hardWords.size();
        default: return easyWords.size();
    }
}

int WasmInterface::getCurrentWordIndex() const {
    return currentWordIndex;
}

int WasmInterface::getCurrentScore() const {
    return currentScore;
}

int WasmInterface::getWordsTyped() const {
    return wordsTyped;
}

int WasmInterface::getMistakes() const {
    return mistakes;
}

int WasmInterface::getTimeRemaining() const {
    // Simplified time calculation - in real implementation, you'd track actual elapsed time
    return timeLimit;
}

int WasmInterface::getWPM() const {
    // Simplified WPM calculation
    if (timeLimit > 0) {
        return (wordsTyped * 60) / timeLimit;
    }
    return 0;
}

void WasmInterface::setMode(int mode) {
    currentMode = mode;
}

int WasmInterface::getCurrentMode() const {
    return currentMode;
}

void WasmInterface::resetGame() {
    currentScore = 0;
    wordsTyped = 0;
    mistakes = 0;
    gameActive = false;
    currentWordIndex = 0;
}

std::string WasmInterface::getModeName() const {
    switch (currentMode) {
        case 1: return "Beginner";
        case 2: return "Easy";
        case 3: return "Normal";
        case 4: return "Hard";
        default: return "Unknown";
    }
}

// C-style function implementations for WASM export
extern "C" {
    void wasm_start_game(int mode, int timeMinutes) {
        if (g_interface) g_interface->startGame(mode, timeMinutes);
    }
    
    void wasm_end_game() {
        if (g_interface) g_interface->endGame();
    }
    
    int wasm_is_game_active() {
        return g_interface ? g_interface->isGameActive() : 0;
    }
    
    const char* wasm_get_current_word() {
        if (!g_interface) return "";
        static std::string result = g_interface->getCurrentWord();
        return result.c_str();
    }
    
    const char* wasm_get_next_word() {
        if (!g_interface) return "";
        static std::string result = g_interface->getNextWord();
        return result.c_str();
    }
    
    int wasm_check_word(const char* input) {
        if (!g_interface || !input) return 0;
        return g_interface->checkWord(std::string(input)) ? 1 : 0;
    }
    
    int wasm_get_total_words() {
        return g_interface ? g_interface->getTotalWords() : 0;
    }
    
    int wasm_get_current_word_index() {
        return g_interface ? g_interface->getCurrentWordIndex() : 0;
    }
    
    int wasm_get_current_score() {
        return g_interface ? g_interface->getCurrentScore() : 0;
    }
    
    int wasm_get_words_typed() {
        return g_interface ? g_interface->getWordsTyped() : 0;
    }
    
    int wasm_get_mistakes() {
        return g_interface ? g_interface->getMistakes() : 0;
    }
    
    int wasm_get_time_remaining() {
        return g_interface ? g_interface->getTimeRemaining() : 0;
    }
    
    int wasm_get_wpm() {
        return g_interface ? g_interface->getWPM() : 0;
    }
    
    void wasm_set_mode(int mode) {
        if (g_interface) g_interface->setMode(mode);
    }
    
    int wasm_get_current_mode() {
        return g_interface ? g_interface->getCurrentMode() : 0;
    }
    
    void wasm_reset_game() {
        if (g_interface) g_interface->resetGame();
    }
    
    const char* wasm_get_mode_name() {
        if (!g_interface) return "";
        static std::string result = g_interface->getModeName();
        return result.c_str();
    }
}

#ifdef __EMSCRIPTEN__
// Emscripten bindings
EMSCRIPTEN_BINDINGS(typing_test_module) {
    emscripten::class_<WasmInterface>("WasmInterface")
        .constructor<>()
        .function("startGame", &WasmInterface::startGame)
        .function("endGame", &WasmInterface::endGame)
        .function("isGameActive", &WasmInterface::isGameActive)
        .function("getCurrentWord", &WasmInterface::getCurrentWord)
        .function("getNextWord", &WasmInterface::getNextWord)
        .function("checkWord", &WasmInterface::checkWord)
        .function("getTotalWords", &WasmInterface::getTotalWords)
        .function("getCurrentWordIndex", &WasmInterface::getCurrentWordIndex)
        .function("getCurrentScore", &WasmInterface::getCurrentScore)
        .function("getWordsTyped", &WasmInterface::getWordsTyped)
        .function("getMistakes", &WasmInterface::getMistakes)
        .function("getTimeRemaining", &WasmInterface::getTimeRemaining)
        .function("getWPM", &WasmInterface::getWPM)
        .function("setMode", &WasmInterface::setMode)
        .function("getCurrentMode", &WasmInterface::getCurrentMode)
        .function("resetGame", &WasmInterface::resetGame)
        .function("getModeName", &WasmInterface::getModeName);
}
#endif
