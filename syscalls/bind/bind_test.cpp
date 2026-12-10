#include <iostream> //Input/output streams for messages and keyboard input.
#include <cstring> //Provides std::memset() and std::strerror().
#include <cerrno> //Provides errno, the code of the last system error.
#include <cstdlib> //Provides (EXIT_FAILURE) and (EXIT_SUCCES).

#include <unistd.h> //Provides close() to release a file descriptor.
#include <arpa/inet.h> //Provides sockaddr_in, htons() and inet_pton() for IPv4 address.
#include <sys/socket.h> //Provides socket() and bind().

int main()
{
	int socket_fd = socket(AF_INET, SOCK_STREAM, 0); //Create an IPv4 TCP socket.
	if(socket_fd == 1)
	{
		std::cerr << "socket: " << std::strerror(errno) << std::endl;
		return(EXIT_FAILURE);
	}

	/*Declare the structure that will contain the local IPv4 address  and initialize every field to zero
	  before filling the required fields.*/
	sockaddr_in local_address;
	std::memset(&local_address, 0, sizeof(local_address));

	local_address.sin_family = AF_INET; //Specify the IPv4 address family.
	local_address.sin_port = htons(8080); //Store port 8080 in network byte order.

	if(inet_pton(AF_INET, "127.0.0.1", &local_address.sin_addr) != 1) //Convert the textual local IP address into its binary representation.
	{
		std::cerr << "Invalid IP address << std::endl";
		close(socket_fd);
		return(EXIT_FAILURE);
	}

	if(bind(socket_fd, reinterpret_cast<sockaddr *>(&local_address), sizeof(local_address)) == -1) //Assign 127.0.0.1:8080 as the local address of this socket.
	{
		std::cerr << "bind: " << std::strerror(errno) << std::endl;
		close(socket_fd);
		return(EXIT_FAILURE);
	}

	std::cout << "Socket bound to 127.0.0.1:8080" << std::endl;
	std::cout << "Press Enter to close the socket and release the port." << std::endl;

	std::cin.get();

	close(socket_fd);
	return(EXIT_SUCCESS);
}