#include <iostream> // std::cout and std::cerr / salida y errores.
#include <cstring> // std::memset / inicializar memoria.

#include <arpa/inet.h> // sockaddr_in, htons() and ntohs().

int main()
{
	/*
	  Create an IPv4 address structure and clear every field first.
	 */
	sockaddr_in address;
	std::memset(&address, 0, sizeof(address));

	/*
	  A TCP/IPv4 port stored in sockaddr_in must use network byte order.
	 */
	address.sin_port = htons(8080);

	/*
	  Convert the stored 16-bit network value back to host byte order.
	 */
	unsigned short port = ntohs(address.sin_port);

	std::cout << "Port in host byte order: " << port << std::endl;
	return (0);
}
