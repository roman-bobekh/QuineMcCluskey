#include <iostream>
#include <array>
#include "Function.h"

int main() {
	std::array<bool, 65536> table2;
	table2.fill(true);

	/*
	table2[0] = true;
	table2[1] = true;
	table2[2] = true;
	table2[3] = false;
	table2[4] = false;
	table2[5] = true;
	table2[6] = true;
	table2[7] = true;*/

	Function<16> func2(table2);
	func2.simplify();
	func2.print();
	
	/*
	func2.simplify();
	func2.print();

	return 0;*/
}
