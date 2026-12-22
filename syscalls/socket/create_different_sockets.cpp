#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include <linux/netlink.h>

#include <cstdlib>
#include <cstdio> // for perror

#include <iostream>

int main()
{
	int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (sock == -1)
	{
		perror("socket");	
		exit(EXIT_FAILURE);
	}
	std::cout << "IPv4 TCP socket was created\n";
	close(sock);

	sock = socket(AF_INET6, SOCK_DGRAM, IPPROTO_UDP);
	if (sock == -1)
	{
		perror("socket");	
		exit(EXIT_FAILURE);
	}
	std::cout << "IPv6 UDP socket was created\n";
	close(sock);

	/* Through this socket, you we send an RTM_GETLINK
	 * request to the kernel and retrieve interface
	 * statistics in the IFLA_STATS64 attribute.
	 * Despite the presence of SOCK_RAW, root privileges
	 * are not required for a standard statistics request
	 * via NETLINK_ROUTE */
	sock = socket(AF_NETLINK, SOCK_RAW, NETLINK_ROUTE);
	if (sock == -1)
	{
		perror("socket");	
		exit(EXIT_FAILURE);
	}
	close(sock);
	std::cout << "Routing Netlink socket was created\n";

	/* AF is the conventional choice in modern
	 * socket programming, even though PF and
	 * AF have identical values on Linux */
	sock = socket(PF_INET, SOCK_RAW, IPPROTO_TCP);
	if (sock == -1)
	{
		perror("socket");	
		exit(EXIT_FAILURE);
	}
	close(sock);
	std::cout << "IPv4 RAW socket was created\n";

	exit(EXIT_SUCCESS);
}

// Compilation
// g++ -Wall create_different_sockets.cpp -o create_different_sockets

// valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --track-fds=yes --num-callers=30 ./create_different_sockets
