/* Example from Robert's Love book on p.55 */

#include <stdio.h>		// perror
#include <sys/time.h>	// struct timeval
#include <sys/types.h>
#include <unistd.h>

#include <iostream>

const int TIMEOUT = 5;		/* select timeout in seconds */
const int BUF_LEN = 1024;	/* read buffer in bytes */

int main()
{
	struct timeval tv;
	fd_set readfds;
	int ret;

	/* Wait on stdin for input */
	FD_ZERO(&readfds);
	FD_SET(STDIN_FILENO, &readfds);

	/* Wait up to file seconds */
	tv.tv_sec = TIMEOUT;
	tv.tv_usec = 0;

	/* All right, now block! */
	ret = select(STDIN_FILENO + 1,
				 &readfds,
				 NULL,
				 NULL,
				 &tv);

	if (ret == -1)
	{
		perror("select");
		return 1;
	}
	else if (!ret)
	{
		std::cout << TIMEOUT << " seconds elapsed\n";
		return 0;
	}

	/* Is our file descriptor ready to read?
	 * (It must be, as it was the only fd that
	 * we provided and the call returned
	 * nonzero, but we will humor ourselves) */
	if (FD_ISSET(STDIN_FILENO, &readfds))
	{
		char buf[BUF_LEN + 1];
		int len;

		/* guaranteed to not block */
		len = read(STDIN_FILENO, buf, BUF_LEN);
		if (len == -1)
		{
			perror("read");
			return 1;
		}

		if (len)
		{
			buf[len] = '\0';
			std::cout << "read: " << buf << '\n';
		}

		return 0;
	}

	std::cerr << "This should not happen!\n";

	return 1;
}
