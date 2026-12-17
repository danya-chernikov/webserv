/* Obviously, this program does not meant
 * to be efficient, it's just an example */
#include "io.h"

#include <fcntl.h> // for open
#include <unistd.h> // for close

#include <cstdio> // for perror
#include <cstdlib> // for exit
	
#include <iostream>
#include <vector>

const int RBUF_LEN = 1024; // read-buffer vector initial length

void test(const char *filename, size_t wanna_read);

int main()
{
	test("test_file.txt", 100U);
	test("small_test_file.txt", 100U);

	return 0;
}

void test(const char *filename, size_t wanna_read)
{
	int fd = open(filename, O_RDONLY);
	if (fd == -1)
	{
		perror("open");
		exit(EXIT_FAILURE);
	}	

	std::vector<u_char> rbuf(RBUF_LEN);

	ssize_t act_read = 0; // Number of bytes actually read
	if (wanna_read <= rbuf.size())
	{
		if ((act_read = read_all(fd, &rbuf[0], wanna_read)) == -1)
		{
			close(fd);
			exit (EXIT_FAILURE);
		}
	}

	std::cout << "\nread() = \"";
	for (size_t i = 0; i < static_cast<size_t>(act_read); ++i)
		std::cout << rbuf[i];
	std::cout << "\"\n";

	close(fd);
}
