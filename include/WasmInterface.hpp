#ifndef WASM_INTERFACE_HPP
#define WASM_INTERFACE_HPP

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <emscripten/bind.h>
#endif

#include <string>
#include <vector>

// WASM-compatible interface for typing test
class WasmInterface {
private:
    // Game state
    int currentMode;
    int timeLimit;
    int currentScore;
    int wordsTyped;
    int mistakes;
    bool gameActive;
    
    // Word lists for different modes
    std::vector<std::string> beginnerWords;
    std::vector<std::string> easyWords;
    std::vector<std::string> normalWords;
    std::vector<std::string> hardWords;
    
    // Current word to type
    std::string currentWord;
    int currentWordIndex;

public:
    WasmInterface();
    
    // Game control functions
    void startGame(int mode, int timeMinutes);
    void endGame();
    bool isGameActive() const;
    
    // Word management
    std::string getCurrentWord() const;
    std::string getNextWord();
    bool checkWord(const std::string& input);
    int getTotalWords() const;
    int getCurrentWordIndex() const;
    
    // Game state
    int getCurrentScore() const;
    int getWordsTyped() const;
    int getMistakes() const;
    int getTimeRemaining() const;
    int getWPM() const;
    
    // Mode-specific functions
    void setMode(int mode);
    int getCurrentMode() const;
    
    // Utility functions
    void resetGame();
    std::string getModeName() const;
};

// C-style functions for WASM export
extern "C" {
    // Game control
    void wasm_start_game(int mode, int timeMinutes);
    void wasm_end_game();
    int wasm_is_game_active();
    
    // Word management
    const char* wasm_get_current_word();
    const char* wasm_get_next_word();
    int wasm_check_word(const char* input);
    int wasm_get_total_words();
    int wasm_get_current_word_index();
    
    // Game state
    int wasm_get_current_score();
    int wasm_get_words_typed();
    int wasm_get_mistakes();
    int wasm_get_time_remaining();
    int wasm_get_wpm();
    
    // Mode management
    void wasm_set_mode(int mode);
    int wasm_get_current_mode();
    
    // Utility
    void wasm_reset_game();
    const char* wasm_get_mode_name();
}

#endif // WASM_INTERFACE_HPP
