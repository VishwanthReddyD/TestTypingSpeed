#ifndef NON_BLOCKING_INPUT_HPP
#define NON_BLOCKING_INPUT_HPP

#include <conio.h>

class NonBlockingInput {
public:
	static bool hasKey() {
		return _kbhit() != 0;
	}
	static int getChar() {
		return _getch();
	}
};

#endif // NON_BLOCKING_INPUT_HPP
