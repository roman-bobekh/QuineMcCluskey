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

	for (int i = 0; i < 9; i++) 
	{
		if (!board->isTaken(i)) 
		{
			board->makeMove(i);
			int score = -negaMax(board, -beta, -bestScore, ply + 1);
			board->unmakeMove(i);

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