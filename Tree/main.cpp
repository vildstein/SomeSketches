#include <iostream>

#include "Tree.h"



int main (const int argc, char** argv) {

	Tree tr;
	tr.addItem(char(45));
	tr.addItem(char(35));
	tr.addItem(char(75));
	tr.addItem(char(25));
	tr.addItem(char(80));
	tr.addItem(char(79));
	tr.addItem(char(88));

	auto finded = tr.findItem(char(89));

	if (finded.first != nullptr && finded.second) {
		std::cout << finded.first->nodeValue << std::endl;
	} else {
		std::cout << "Not finded" << std::endl;
	}

	char ch_0 = '0';
	char ch_1 = 64;

	return 0;
}
