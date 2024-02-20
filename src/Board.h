#pragma once
#include <iostream>

typedef uint16_t U16;

enum IDs {
	EMPTY,
	X_ID,
	O_ID
};

enum WinFlags
{
	HORIZONTAL = 1,
	VERTICAL = 2,
	DIAGONAL = 4,
	ROW0 = 8,
	ROW1 = 16,
	ROW2 = 32
};

#include <array>

class Board
{
		std::array<U16, 3> bitboards;
		int turn;
		
	public:
		Board();

		bool loadFromIndex(int index);
		std::array<bool, 18> toBinary();

		void makeMove(int i);
		void unmakeMove(int i);
		bool isTaken(int i);

		bool checkWin();
		bool checkDraw();

		void restartGame();

		int getTurn();

		void print();
};