#include <iostream>
#include "chars.hpp"
#include "fonts/4x4.hpp"
#include "figparse.hpp"


int main(int argc, char **argv) {
	const struct Img &test = space;
	std::cout << test << std::endl;
	test.write("char.png");

	if (argc < 2) {
		std::cerr << "Error: missing font argument" << std::endl;
	}

	const struct Figlet fig = parseFiglet("3D-ASCII.flf");

	genFont(fig).write("font.png");
	return 0;
}