#include "Board.h"
#include "Engine.h"

Engine::Engine()
{
}

int Engine::negaMax(Board* board, int alpha, int beta, int ply)
{
	// evaluate board
	int boardScore = evaluate(board);
	if (boardScore != UNDECIDED)
	{
		return boardScore;
	}

	int bestScore = alpha;

	for (int x = 0; x < 3; x++) 
	{
		for (int y = 0; y < 3; y++)
		{
			if (!board->isTaken(x, y)) 
			{
				board->makeMove(x, y);
				int score = -negaMax(board, -beta, -bestScore, ply + 1);
				board->unmakeMove(x, y);

				if (score > bestScore)
				{
					bestScore = score;

					// if this move is guaranteed to not be played, stop analyzing this position
					if (bestScore >= beta)
					{
						break;
					}
				}
			}
		}
	}

	return bestScore;
}

int Engine::evaluate(Board* board)
{
	int win = board->checkWin();
	if (win == EMPTY) 
	{
		return board->isDraw() ? DRAW : UNDECIDED;
	} 
	else 
	{
		return LOSS;
	}
}

int Engine::solvePosition(Board* board)
{
	return negaMax(board, -2, 2, 0);
}