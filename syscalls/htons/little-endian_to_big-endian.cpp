#include <arpa/inet.h>

#include <iostream>

int main()
{
	uint16_t port = 0x1234;

	uint16_t converted = htons(port);

	std::cout << "0x" << std::hex << port << std::endl;
	std::cout << "0x" << std::hex << converted << std::endl;
	
	return 0;
}

// Compilation
// g++ -Wall -O0 -g3 little-endian_to_big-endian.cpp -o little-endian_to_big-endian && ./little-endian_to_big-endian
