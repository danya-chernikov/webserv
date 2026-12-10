#include <iostream> //Input output streams
#include <cstring> //strings utilities and stererror
#include <cerrno> // errno error code

#include <unistd.h> //close()
#include <arpa/inet.h>// sockaddr_in, htons(), inet_pton
#include <sys/socket.h>// socket() and connect()

int main()
{
	//Create anIPv4 TCP socket.
	int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	if(socket_fd == -1)
	{
		std::cerr << "socket: " <<std::strerror(errno) << std::endl;
		return(1);
	}

	/*Declare the structure that will hold the server IPv4 address and port
	and set every byte of the structure to zero before filling its fields.*/
	sockaddr_in server_addres;
	std::memset(&server_addres, 0, sizeof(server_addres));

	/*Specify that this is an IPv4 address
	and store port 8080 in network byte order*/
	server_addres.sin_family = AF_INET;
	server_addres.sin_port = htons(8080);

	/*Convert the printable IPv4 address into binary form*/
	if(inet_pton(AF_INET, "127.0.0.1", &server_addres.sin_addr) != 1)
	{
		std::cerr << "IP no valid" << std::endl;
		close(socket_fd);
		return(1);
	}

	/*Request a TCP connection tothe specified server address*/
	if(connect(socket_fd, reinterpret_cast<sockaddr *>(&server_addres), sizeof(server_addres)) == -1)
	{
		std::cerr << "connect: " << std::strerror(errno) << std::endl;
		close(socket_fd);
		return(1);
	}
	std::cout << "Conection established" << std::endl;
	close(socket_fd);
	return(0);
}