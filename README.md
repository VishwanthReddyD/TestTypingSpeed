# Typing Speed Test (C++ OOP Console)

A solo project implementing a terminal-based typing speed test using modern C++ and Object-Oriented Programming. Includes multiple difficulty modes, real-time progress coloring, configurable time limits, and persistent scorecard.

## 🚀 Features

- **Multiple difficulty modes**: Beginner, Easy, Normal, Hard
- **Time-based gameplay**: 0.5, 1, 2, or 5 minutes (configurable from menu)
- **Real-time feedback**: Green progress for typed characters, mistakes counted
- **Keyboard visualization**: Colored, on-screen keyboard layout
- **Scorecard**: Appends scores to `file.txt` and displays in terminal
- **OOP architecture**: Inheritance, polymorphism, SOLID-aligned design

## 🏗️ Minimal Repository Structure

```
TypingSpeedTestCPP/
├── include/            # Header files (Console.hpp, Game.hpp, GameMode.hpp, ...)
├── src/                # Source files (Game.cpp, EasyMode.cpp, ...)
README.md               # This file
```

- For a clean GitHub repo, keeping only `include/`, `src/`, `CMakeLists.txt`, and `README.md` is sufficient.
- You do not need the web/WASM assets if you’re publishing the console version.

## 🖼️ Screenshots

> Place the images in `docs/images/` with the filenames below; the README will render them automatically on GitHub.

### Main Menu and Keyboard

![Main Menu](docs/images/main-menu.png)

### Set Time Limit

![Set Time Limit](docs/images/time-limit.png)

### Paragraph Mode (Hard)

![Paragraph Mode](docs/images/paragraph-mode.png)

### Help / Rules Screen

![Help Screen](docs/images/help-screen.png)

## 🔧 Build Instructions (Windows)

### Option A: Visual Studio (MSVC)
```cmd
cd TypingSpeedTestCPP
cmake -S . -B build
cmake --build build --config Release
build\Release\typing_test.exe
```

### Option B: MinGW-w64 (g++)
```powershell
cd TypingSpeedTestCPP
g++ -std=c++17 -I ".\include" .\src\*.cpp -o typing_test.exe
.\typing_test.exe
```

## 🎮 How to Play

1. Launch the executable.
2. From the main menu:
   - Start Game
   - Scorecard
   - Set the time limit
   - Help / About
   - Exit
3. Select difficulty and type the shown characters/words/sentences; progress turns green as you match.
4. After time ends, see results and the updated scorecard.

## 📚 OOP Design Highlights

- **Class hierarchy**: `GameMode` (abstract) → `BeginnerMode`, `EasyMode`, `NormalMode`, `HardMode`
- **Composition**: `Game` owns `Player`, `Timer`, `ScoreManager`, `Keyboard`
- **Polymorphism**: `GameMode::run()` is virtual and overridden per mode
- **Utilities**: `Console` and `NonBlockingInput` provide a clean interface over platform APIs

## 🐛 Troubleshooting

- If the console keyboard looks misaligned, enlarge the terminal or adjust the origin in code via `Keyboard::setOrigin(x, y)`.
- If time settings don’t apply, ensure you set the limit from the menu before starting a game (the chosen duration is applied immediately to the `Timer`).

---

Built from scratch in **C++** with **OOP** principles for clarity, maintainability, and extensibility.