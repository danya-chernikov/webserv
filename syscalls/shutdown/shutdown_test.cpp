#include <iostream> // std::cout and std::cerr / salida y errores.
#include <cstring> // std::strerror / texto de errores.
#include <cerrno> // errno / código del último error.

#include <unistd.h> // close().
#include <sys/socket.h> // socketpair(), send(), recv() and shutdown().

int main()
{
	/*
	  socketpair() creates two already connected local sockets.
	 */
	int sockets[2];
	if (socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) == -1)
	{
		std::cerr << "socketpair: " << std::strerror(errno) << std::endl;
		return (1);
	}

	const char message[] = "Hello from socket 0";
	if (send(sockets[0], message, sizeof(message) - 1, 0) == -1)
	{
		std::cerr << "send: " << std::strerror(errno) << std::endl;
		close(sockets[0]);
		close(sockets[1]);
		return (1);
	}

	char buffer[64];
	ssize_t received = recv(sockets[1], buffer, sizeof(buffer) - 1, 0);
	if (received == -1)
	{
		std::cerr << "recv: " << std::strerror(errno) << std::endl;
		close(sockets[0]);
		close(sockets[1]);
		return (1);
	}
	buffer[received] = '\0';
	std::cout << "Socket 1 received: " << buffer << std::endl;

	/*
	 Socket 0 will not send more bytes, but it can still receive them.
	 */
	if (shutdown(sockets[0], SHUT_WR) == -1)
	{
		std::cerr << "shutdown: " << std::strerror(errno) << std::endl;
		close(sockets[0]);
		close(sockets[1]);
		return (1);
	}

	/*
	  Once pending data is consumed, socket 1 sees end of input: recv() returns 0.
	 */
	received = recv(sockets[1], buffer, sizeof(buffer), 0);
	if (received == 0)
		std::cout << "Socket 1: socket 0 closed its sending direction." << std::endl;

	const char reply[] = "Reply from socket 1";
	if (send(sockets[1], reply, sizeof(reply) - 1, 0) != -1)
	{
		received = recv(sockets[0], buffer, sizeof(buffer) - 1, 0);
		if (received > 0)
		{
			buffer[received] = '\0';
			std::cout << "Socket 0 still receives: " << buffer << std::endl;
		}
	}

	close(sockets[0]);
	close(sockets[1]);
	return (0);
}
