#include <iostream>
#include <array>
#include <cstdlib>
#include "Function.h"

int main() {
	Function<14> func;

	/*
	func.setIndexValue(0, true);
	func.setIndexValue(1, true);
	func.setIndexValue(2, true);
	func.setIndexValue(3, false);
	func.setIndexValue(4, false);
	func.setIndexValue(5, true);
	func.setIndexValue(6, true);
	func.setIndexValue(7, true);
	*/

	/*
	func.setIndexDontCare(0);
	func.setIndexValue(1, false);
	func.setIndexValue(3, false);
	func.setIndexValue(2, false);
	func.setIndexValue(4, true);
	func.setIndexValue(5, true);
	func.setIndexValue(7, true);
	func.setIndexValue(6, true);
	func.setIndexValue(12, false);
	func.setIndexValue(13, false);
	func.setIndexDontCare(15);
	func.setIndexValue(14, true);
	func.setIndexValue(8, false);
	func.setIndexValue(9, false);
	func.setIndexDontCare(11);
	func.setIndexValue(10, false);
	*/

	
	for (int i = 0; i < 16384; i++) {
		if (std::rand() % 2 == 0) {
			func.setIndexValue(i, std::rand() % 2 == 0);
		}
		else {
			func.setIndexDontCare(i);
		}
	}

	//func.printMinimized(func.minimize());
	func.minimize();

	return 0;
}