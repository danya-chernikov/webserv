/* Example from Robert Love's book on p. 60 */

/* Let's look at an example program that uses poll()
 * to simultaneously check whether a read from stdin
 * and write to stdout will block */

#include <stdio.h>
#include <unistd.h>
#include <poll.h>

#include <iostream>

const int TIMEOUT = 5; /* poll timeout, in seconds */

int main()
{
	struct pollfd fds[2];
	int ret;

	/* watch stdin for input */
	fds[0].fd = STDIN_FILENO;
	fds[0].events = POLLIN;

	/* watch stdout for ability to write (almost always true) */
	fds[1].fd = STDOUT_FILENO;
	fds[1].events = POLLOUT;

	/* All set, block! */
	ret = poll(fds, 2, TIMEOUT * 1000);
	if (ret == -1)
	{
		perror("poll");
		return 1;
	}

	if (!ret)
	{
		std::cout << TIMEOUT << "seconds elapsed\n";
		return 0;
	}

	if (fds[0].revents & POLLIN)
		std::cout << "stdin is readable\n";

	if (fds[1].revents & POLLOUT)
		std::cout << "stdout is writable\n";

	return 0;
}

/* Running this, we get the following, as expected:
 *     $ ./poll_trivial_example
 *     stdout is writable
 *
 * Running it again, but this time redirecting
 * a file into standard in, we see both events:
 *     $ ./poll_trivial_example < file.txt
 *     stdin is readable
 *     stdout is writable */

// Compilation
// g++ -Wall poll_trivial_example.cpp -o poll_trivial_example

// valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --track-fds=yes --num-callers=30 ./poll_trivial_example
