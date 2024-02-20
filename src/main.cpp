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
				winFunction.setIndexValue(i, board.getTurn() == O_ID);
				break;
			case LOSS:
				drawFunction.setIndexValue(i, false);
				winFunction.setIndexValue(i, board.getTurn() == X_ID);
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

	MinimizedFunction<18> minDrawFunction = drawFunction.minimize();
	MinimizedFunction<18> minWinFunction = winFunction.minimize();

	minDrawFunction.print();
	minWinFunction.print();
	
	while (true) {
		std::string input;
		std::cout << "Random seed: ";
		std::cin >> input;
		unsigned long long randomSeed = std::stoull(input);

		board.restartGame();
		std::cout << "First move: You (y) or engine (e): ";
		std::cin >> input;

		int engineId = input == "y" ? O_ID : X_ID;

		int possibilities = 1;
		while (board.checkWin() == EMPTY && !board.checkDraw()) {
			if (board.getTurn() != engineId) {
				int cell;
				std::cout << "Cell: ";
				std::cin >> cell;
				board.makeMove(cell - 1);
			}
			else {
				bool startDraw = minDrawFunction.evaluate(board.toBinary());
				bool startWin = minWinFunction.evaluate(board.toBinary());
				std::array<int, 9> winIndices;
				int winCount = 0;

				for (int i = 0; i < 9; i++) {
					if (!board.isTaken(i)) {
						board.makeMove(i);

						bool newDraw, newWin;
						if (board.checkWin() != EMPTY) {
							newDraw = false;
							newWin = board.getTurn() == X_ID;
						}
						else if (board.checkDraw()) {
							newDraw = true;
							newWin = true;
						}
						else {
							newDraw = minDrawFunction.evaluate(board.toBinary());
							newWin = minWinFunction.evaluate(board.toBinary());
						}

						if ((startDraw && newDraw) || ((!startDraw) && (!newDraw) && (startWin == newWin))) {
							winIndices[winCount] = i;
							winCount++;
						}

						board.unmakeMove(i);
					}
				}

				std::cout << "Choice out of " << winCount << "\n";
				possibilities *= winCount;

				board.makeMove(winIndices[randomSeed % winCount]);
				randomSeed /= winCount;
			}

			std::cout << "\n";
			board.print();
			std::cout << "\n";
		}

		std::cout << possibilities << " possiblities\n";
	}

	return 0;
}