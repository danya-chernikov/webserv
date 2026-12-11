/* Let's send a signal to a process that does not
 * exist to show how strerror() translates the
 * error code ESRCH into a human-readable string */

#include <unistd.h>
#include <signal.h> // for kill
#include <fcntl.h> // for open

#include <cstring> // for strerror
#include <cstdlib> // for std::atoi and exit
#include <cerrno> // for errno

#include <iostream>
#include <vector>
#include <random> // for std::mt19937
#include <algorithm>

const size_t RBUF_SIZE		= 32;
const size_t VEC_PID_CAP	= 512;

int main()
{
	/* But in order to make this code somewhat portable,
	 * we should first choose a PID that is certainly not
	 * in use. Sooo, let's just traverse all system
	 * processes to get a list of currently active PIDs
	 * and then choose any PID that is not in use */

	int fd = open("/proc/sys/kernel/pid_max", O_RDONLY);
	if (fd == -1)
	{
		std::cerr << "open(): " << strerror(errno) << std::endl;
		exit(EXIT_FAILURE);
	}

	ssize_t ret;
	char buf[RBUF_SIZE];
	if ((ret = read(fd, buf, RBUF_SIZE - 1)) < 0)
	{
		std::cerr << "Error: read(): " << strerror(errno) << std::endl;
		close(fd);
		exit(EXIT_FAILURE);
	}
	buf[ret] = '\0';
	close(fd);

	const int pid_max = std::atoi(buf);
	if (pid_max <= 0)
	{
		std::cerr << "Error: could not determine pid_max constant!\n";
		exit(EXIT_FAILURE);
	}

	std::vector<pid_t> pids; // Occupied PIDs
	pids.reserve(VEC_PID_CAP);
	pids.push_back(1);

	std::cout << "Counting processes...\n";
	for (pid_t pi = 2; pi < pid_max; ++pi)
	{
		/* If a process exists, or if it exists
		 * but we do not have permission to send
		 * a special diagnostic signal to it.. */
		if (kill(pi, 0) == 0 || errno == EPERM)
			pids.push_back(pi);
	}

	// Must be almost the same as when executing `ps -flye -T | wc -l`
	std::cout << "Number of processes (and threads): " << pids.size() << '\n';

	// Now let's just choose an arbitrary unused PID
	pid_t rand_pid;
	std::mt19937 mt{std::random_device{}()};
	std::uniform_int_distribution<int> proc_id{2, static_cast<int>(pid_max) - 1};
	do
	{
		rand_pid = static_cast<pid_t>(proc_id(mt));
	} while (std::find(pids.begin(), pids.end(), rand_pid) != pids.end());

	std::cout << "Free PID is: " << rand_pid << std::endl;

	// And finally, let's send it some signal (nobody will recive it!)
	if ((ret = kill(rand_pid, 0)) == -1)
		std::cerr << "Error: kill(): " << strerror(errno) << std::endl;

	std::cout << "Wooha! strerror() works! Incredible xd\n";

	exit(EXIT_SUCCESS);
}

// Compilation
// g++ -Wall get_error_string.cpp -o get_error_string

// valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --track-fds=yes --num-callers=30 ./get_error_string
