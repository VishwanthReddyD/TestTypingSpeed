#include "Keyboard.hpp"

Keyboard::Keyboard() : layout("qwerty"), originX(10), originY(15) {
    for (char c = 'a'; c <= 'z'; ++c) {
        keys.push_back({c, false});
    }
}

void Keyboard::setOrigin(int x, int y) {
	originX = x;
	originY = y;
}

void Keyboard::drawKeyboard() {
	// Replicate original C layout sizing/positions
	Console::setBufferSize(200, 48);
	const int l = 11; // key width (bigger)
	const int b = 3;  // key height
	const int x = originX;
	const int y = originY;

	// Clear a large box to avoid color artifacts
	Console::clearBox(x - 6, y - 4, 170, 26);

	auto colorByIndex = [](int idx) -> WORD {
		switch (idx % 5) {
			case 0: return BACKGROUND_GREEN | BACKGROUND_INTENSITY;                 // 10
			case 1: return BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY; // 11
			case 2: return BACKGROUND_RED   | BACKGROUND_INTENSITY;                 // 12
			case 3: return BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY; // 14
			default:return BACKGROUND_BLUE  | BACKGROUND_RED | BACKGROUND_INTENSITY; // 13
		}
	};

	// Row 1 + Backspace
	std::string row1 = "`1234567890-=";
	for (int i = 0; i < static_cast<int>(row1.size()); ++i) {
		Console::drawFilledRect(x + i * (l + 1), y, l, b, colorByIndex(i), std::string(1, row1[i]));
	}
	Console::drawFilledRect(x + 14 * (l + 1), y, 14, b, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY, "BACKSPACE");

	// Row 2 + TAB
	std::string row2 = "QWERTYUIOP[]\\";
	int x1 = x + (3 * l / 2);
	for (int i = 0; i < static_cast<int>(row2.size()); ++i) {
		Console::drawFilledRect(x1 + i * (l + 1), y + 4, l, b, colorByIndex(i + 1), std::string(1, row2[i]));
	}
	Console::drawFilledRect(x, y + 4, 12, b, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY, "TAB");

	// Row 3 + CAPS + ENTER
	std::string row3 = "ASDFGHJKL;'";
	int x2 = x + (2 * l - 1);
	for (int i = 0; i < static_cast<int>(row3.size()); ++i) {
		Console::drawFilledRect(x2 + i * (l + 1), y + 8, l, b, colorByIndex(i + 2), std::string(1, row3[i]));
	}
	Console::drawFilledRect(x, y + 8, 16, b, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY, "CAPS LOCK");
	Console::drawFilledRect(x2 + 10 * (l + 1) + 2, y + 8, 14, b, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY, "ENTER");

	// Row 4 + SHIFTs
	std::string row4 = "ZXCVBNM,./";
	int x3 = x + 2 * l + 3;
	for (int i = 0; i < static_cast<int>(row4.size()); ++i) {
		Console::drawFilledRect(x3 + i * (l + 1), y + 12, l, b, colorByIndex(i + 3), std::string(1, row4[i]));
	}
	Console::drawFilledRect(x, y + 12, x3 - 1 - x + 4, b, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY, "SHIFT");
	Console::drawFilledRect(x3 + 10 * (l + 1), y + 12, 16, b, BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY, "SHIFT");

	// Space bar
	Console::drawFilledRect(x + 6 * (l + 1), y + 16, 8 * (l + 1), b, BACKGROUND_BLUE | BACKGROUND_RED | BACKGROUND_INTENSITY, "SPACE");
}

void Keyboard::highlightKey(char c) {
	// Draw a bright rectangle over the key area by re-drawing entire keyboard (simple approach)
    drawKeyboard();
}