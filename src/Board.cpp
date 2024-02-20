#include "Board.h"

Board::Board() 
{
	restartGame();
}

// loads board from binary index (for each spot two bits for x and o) and returns whether index is valid
bool Board::loadFromIndex(int index) {
	std::array<bool, 18> binary;
	for (int i = 17; i >= 0; i--) {
		binary[i] = index % 2;
		index /= 2;
	}

	restartGame();

	int turnCount = 0;
	int notTurnCount = 0;
	for (int i = 0; i < 9; i++) {
		if (binary[2 * i] && binary[2 * i + 1]) return false;
		if (binary[2 * i]) turnCount++;
		if (binary[2 * i + 1]) notTurnCount++;
	}

	if (turnCount == notTurnCount) {
		turn = X_ID;
	}
	else if (turnCount == notTurnCount - 1) {
		turn = O_ID;
	}
	else {
		return false;
	}

	int notTurn = turn == O_ID ? X_ID : O_ID;

	for (int i = 0; i < 9; i++) {
		if (binary[2 * i]) {
			bitboards[turn] ^= U16(1) << i;
			bitboards[EMPTY] ^= U16(1) << i;
		}

		if (binary[2 * i + 1]) {
			bitboards[notTurn] ^= U16(1) << i;
			bitboards[EMPTY] ^= U16(1) << i;
		}
	}

	if (checkDraw() || checkWin() != EMPTY) return false;

	return true;
}

std::array<bool, 18> Board::toBinary() {
	std::array<bool, 18> binary;
	binary.fill(false);

	int notTurn = turn == O_ID ? X_ID : O_ID;
	for (int i = 0; i < 9; i++) {
		if ((bitboards[turn] & (U16(1) << i)) != 0) {
			binary[2 * i] = true;
		}
		if ((bitboards[notTurn] & (U16(1) << i)) != 0) {
			binary[2 * i + 1] = true;
		}
	}

	return binary;
}

void Board::restartGame()
{
	turn = X_ID;

	// full bitboard for empty squares, empty bitboards for x and o squares
	bitboards[EMPTY] = (U16(1) << 9) - 1;
	bitboards[X_ID] = 0;
	bitboards[O_ID] = 0;
}

void Board::makeMove(int i)
{
	U16 spot = U16(1) << i;
	bitboards[turn] ^= spot;
	bitboards[EMPTY] ^= spot;

	turn = (turn == X_ID) ? O_ID : X_ID;
}

void Board::unmakeMove(int i)
{
	turn = (turn == X_ID) ? O_ID : X_ID;

	U16 spot = U16(1) << i;
	bitboards[turn] ^= spot;
	bitboards[EMPTY] ^= spot;
}

bool Board::isTaken(int i) 
{
	return (bitboards[EMPTY] & (U16(1) << i)) == 0;
}


bool Board::checkWin()
{
	// check if bitboards contain winning rows
	U16 bbX = bitboards[X_ID];
	if ((bbX & 448) == 448 || // 111000000
		(bbX & 56) == 56 || // 000111000
		(bbX & 7) == 7 || // 000000111
		(bbX & 292) == 292 || // 100100100
		(bbX & 146) == 146 || // 010010010
		(bbX & 73) == 73 || // 001001001
		(bbX & 273) == 273 || // 100010001
		(bbX & 84) == 84)  // 001010100
	{
		return true;
	}

	U16 bbO = bitboards[O_ID];
	if ((bbO & 448) == 448 || // 111000000
		(bbO & 56) == 56 || // 000111000
		(bbO & 7) == 7 || // 000000111
		(bbO & 292) == 292 || // 100100100
		(bbO & 146) == 146 || // 010010010
		(bbO & 73) == 73 || // 001001001
		(bbO & 273) == 273 || // 100010001
		(bbO & 84) == 84)  // 001010100
	{
		return true;
	}

	return false;
}

bool Board::checkDraw()
{
	return bitboards[EMPTY] == 0;
}

int Board::getTurn()
{
	return turn;
}

void Board::print()
{
	std::cout << "-------\n";
	for (int i = 0; i < 3; i++) {
		std::cout << "|";
		for (int j = 0; j < 3; j++) {
			U16 spot = U16(1) << (i * 3 + j);
			std::cout << (((bitboards[X_ID] & spot) != 0) ? "X" : (((bitboards[O_ID] & spot) != 0) ? "O" : " "));
			std::cout << "|";
		}
		std::cout << "\n-------\n";
	}
}