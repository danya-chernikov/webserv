#include <arpa/inet.h>

#include <iostream>

int main()
{
	uint32_t address = 0x12345678;

	uint32_t converted = htonl(address);

	std::cout << "0x" << std::hex << address << std::endl;
	std::cout << "0x" << std::hex << converted << std::endl;
	
	return 0;
}

// Compilation
// g++ -Wall -O0 -g3 little-endian_to_big-endian_dword.cpp -o little-endian_to_big-endian_dword
