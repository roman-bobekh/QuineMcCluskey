#include <iostream>
#include <array>
#include <cstdlib>
#include "Function.h"

int main() {
	std::array<bool, 65536> table2;
	//table2.fill(true);

	
	/*table2[0] = true;
	table2[1] = true;
	table2[2] = true;
	table2[3] = false;
	table2[4] = false;
	table2[5] = true;
	table2[6] = true;
	table2[7] = true;*/

	for (int i = 0; i < 65536; i++) {
		table2[i] = (std::rand() % 2) == 0;
	}

	Function<16> func2(table2);
	func2.simplify();
	//func2.print();
	
	/*
	func2.simplify();
	func2.print();

	return 0;*/
}
