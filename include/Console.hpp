#ifndef CONSOLE_HPP
#define CONSOLE_HPP

#include <windows.h>
#include <string>

class Console {
public:
	// Position
	static void setCursorPosition(int x, int y) {
		COORD coord; coord.X = static_cast<SHORT>(x); coord.Y = static_cast<SHORT>(y);
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
	}

	// Colors (foreground on background)
	static void setColor(WORD attributes) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attributes);
	}

	static void clear() {
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		DWORD cellCount;
		DWORD count;
		COORD homeCoords = { 0, 0 };
		if (hOut == INVALID_HANDLE_VALUE) return;
		if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;
		cellCount = csbi.dwSize.X * csbi.dwSize.Y;
		FillConsoleOutputCharacter(hOut, (TCHAR)' ', cellCount, homeCoords, &count);
		FillConsoleOutputAttribute(hOut, csbi.wAttributes, cellCount, homeCoords, &count);
		SetConsoleCursorPosition(hOut, homeCoords);
	}

	// Draw filled rectangle with text (for keys)
	static void drawFilledRect(int x, int y, int width, int height, WORD bgAttributes, const std::string& label = "") {
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		for (int row = 0; row < height; ++row) {
			setCursorPosition(x, y + row);
			setColor(bgAttributes);
			for (int col = 0; col < width; ++col) {
				DWORD written;
				WriteConsoleA(hOut, "\xDB", 1, &written, nullptr);
			}
		}
		// Write label centered
		if (!label.empty()) {
			int labelX = x + (width - static_cast<int>(label.size())) / 2;
			int labelY = y + height / 2;
			setCursorPosition(labelX, labelY);
			WriteConsoleA(hOut, label.c_str(), static_cast<DWORD>(label.size()), nullptr, nullptr);
		}
		// Reset
		setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}

	static void setBufferSize(int width, int height) {
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		COORD size = { static_cast<SHORT>(width), static_cast<SHORT>(height) };
		SetConsoleScreenBufferSize(hOut, size);
	}

	// Write a string at position with a specific color (restores color after)
	static void writeAt(int x, int y, const std::string& text, WORD attributes) {
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		setCursorPosition(x, y);
		setColor(attributes);
		DWORD written; WriteConsoleA(hOut, text.c_str(), static_cast<DWORD>(text.size()), &written, nullptr);
		setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}

	// Write progress: first idx chars in colorDone, remainder in colorPending
	static void writeProgress(int x, int y, const std::string& text, int idx, WORD colorDone, WORD colorPending) {
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		setCursorPosition(x, y);
		// Done part
		setColor(colorDone);
		DWORD written;
		if (idx > 0) {
			std::string done = text.substr(0, static_cast<size_t>(idx));
			WriteConsoleA(hOut, done.c_str(), static_cast<DWORD>(done.size()), &written, nullptr);
		}
		// Pending part
		setColor(colorPending);
		std::string rest = text.substr(static_cast<size_t>(std::max(0, idx)));
		WriteConsoleA(hOut, rest.c_str(), static_cast<DWORD>(rest.size()), &written, nullptr);
		// Reset
		setColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
	}

	// Clear a horizontal region (width characters) starting at (x,y)
	static void clearRegion(int x, int y, int width) {
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		setCursorPosition(x, y);
		std::string spaces(static_cast<size_t>(width), ' ');
		DWORD written; WriteConsoleA(hOut, spaces.c_str(), static_cast<DWORD>(spaces.size()), &written, nullptr);
	}

	// Clear a box area of width x height starting at (x,y)
	static void clearBox(int x, int y, int width, int height) {
		for (int r = 0; r < height; ++r) {
			clearRegion(x, y + r, width);
		}
	}
};

#endif // CONSOLE_HPP
