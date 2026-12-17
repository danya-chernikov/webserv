#include "io.h"
#include "error.h" // for print_sys_error

#include <iostream>

#include <unistd.h> // for read

/* Reads bytes from a stream until exactly `len`
 * bytes have been read or the end of the stream
 * (EOF) is reached
 *
 * On error, returns -1. On success, returns
 * number of bytes actually read or 0 (if the
 * caller requested zero bytes or EOF was reached)
 *
 * Adapted from an example on p.34 of Robert Love's
 * book Linux System Programming" */
ssize_t read_all(int fd, void *buf, size_t len)
{
	size_t total_read = 0;
	ssize_t	ret = 0;

	char *bufp = static_cast<char *>(buf);
	while (len != 0 && (ret = read(fd, bufp, len)) != 0)
	{
		if (ret == -1)
		{
			// read() was interrupted by a signal.
			// We can try to read again!
			if (errno == EINTR)
				continue;
			// More serious error occured
			print_sys_err("read");
			total_read = -1;
			break;
		}
		total_read += ret;
		len -= ret;
		bufp += ret;
	}
	return total_read;
}
/* "Some errors are recoverable. For example,
 * if a call to read() is interrupted by a
 * signal before any bytes are read, it returns
 * −1 and errno is set to EINTR. In that case,
 * you can and SHOULD resubmit the read" */
