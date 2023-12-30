#include <iostream>
#include <array>
#include <cstdlib>
#include "Function.h"

int main() {
	std::array<bool, 32768> table2;
	table2.fill(false);

	
	table2[0] = true;
	table2[1] = true;
	table2[2] = true;
	table2[3] = false;
	table2[4] = false;
	table2[5] = true;
	table2[6] = true;
	table2[7] = true;

	//for (int i = 0; i < 32768; i++) {
	//	table2[i] = (std::rand() % 2) == 0;
	//}

	Function<15> func2(table2);
	func2.simplify();
	//func2.print();
	
	/*
	func2.simplify();
	func2.print();

	return 0;*/
}
