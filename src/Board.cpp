#include "Board.h"

Board::Board() {

}

void Board::clear() {
	bitboard = U16(0);
}

void Board::flip(int pos) {
	bitboard ^= flipArray[pos];
}

U16 Board::simulate(U16 flips) {
	clear();

	for (int pos = 0; pos < 16; pos++) {
		if ((flips & (U16(1) << pos)) != 0) {
			flip(pos);
		}
	}

	return bitboard;
}