#pragma once
#include "Board.h"

enum Score
{
	LOSS = -1,
	DRAW = 0,
	WIN = 1,
	UNDECIDED = 2
};

class Engine
{
	private:
		int negaMax(Board* board, int alpha, int beta, int ply);
		int evaluate(Board* board);

	public:
		Engine();
		int solvePosition(Board* board);

};