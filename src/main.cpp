#include <iostream>
#include <array>
#include <cstdlib>
#include "Function.h"

int main() {
	Function<18> func;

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

	
	for (int i = 0; i < 262144; i++) {
		func.setIndexValue(i, std::rand() % 2 == 0);
	}

	//func.printMinimized(func.minimize());
	func.minimize();

	return 0;
}