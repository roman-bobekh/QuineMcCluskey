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

	//drawFunction.minimize();
	//winFunction.minimize();
	
	board.restartGame();
	std::cout << "First move: You (y) or engine (e): ";
	std::string input;
	std::cin >> input;

	int engineId = input == "y" ? O_ID : X_ID;
	while (board.checkWin() == EMPTY && !board.checkDraw()) {
		if (board.getTurn() != engineId) {
			std::cout << "Cell: ";
			std::cin >> input;
			board.makeMove(std::stoi(input) - 1);
		}
		else {
			bool startDraw = drawFunction.evaluate(board.toBinary());
			bool startWin = winFunction.evaluate(board.toBinary());

			for (int i = 0; i < 9; i++) {
				if (!board.isTaken(i)) {
					board.makeMove(i);
					
					bool newDraw, newWin;
					if (board.checkWin() != EMPTY) {
						newDraw = false;
						newWin = true;
					}
					else if (board.checkDraw()) {
						newDraw = true;
						newWin = true;
					}
					else {
						newDraw = drawFunction.evaluate(board.toBinary());
						newWin = !winFunction.evaluate(board.toBinary());
					}

					if ((startDraw && newDraw) || ((!startDraw) && (!newDraw) && (startWin == newWin))) {
						break;
					}

					board.unmakeMove(i);
				}
			}
		}

		std::cout << "\n";
		board.print();
		std::cout << "\n";
	}

	return 0;
}