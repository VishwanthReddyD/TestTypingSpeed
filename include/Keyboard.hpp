#ifndef KEYBOARD_HPP
#define KEYBOARD_HPP

#include <string>
#include <vector>
#include "Console.hpp"

struct Key {
    char character;
    bool highlighted;
};

class Keyboard {
private:
    std::vector<Key> keys; // List of keys with their state
    std::string layout;    // Keyboard layout (simplified for now)
    int originX;
    int originY;

public:
    Keyboard();
    void setOrigin(int x, int y);
    void drawKeyboard(); // Renders the keyboard
    void highlightKey(char c); // Highlights a specific key
};

#endif