#include <iostream>
#include <array>
#include <cstdlib>
#include <chrono>
#include "Function.h"
#include "Board.h"
#include "Engine.h"

int main() {
	Board board;
	Engine engine;

	Function<18> drawFunction;
	Function<18> winFunction;

	std::cout << "Generating function\n";
	for (int i = 0; i < 262144; i++) {
		if (board.loadFromIndex(i)) {
			int eval = engine.solvePosition(&board);
			switch (eval) {
			case WIN:
				drawFunction.setIndexValue(i, false);
				winFunction.setIndexValue(i, true);
				break;
			case LOSS:
				drawFunction.setIndexValue(i, false);
				winFunction.setIndexValue(i, false);
				break;
			case DRAW:
				drawFunction.setIndexValue(i, true);
				winFunction.setIndexDontCare(i);
				break;
			}
		}
		else {
			drawFunction.setIndexDontCare(i);
			winFunction.setIndexDontCare(i);
		}
	}

	drawFunction.minimize();
	winFunction.minimize();

	return 0;
}