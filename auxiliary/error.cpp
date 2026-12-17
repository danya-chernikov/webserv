#include "error.h"

#include <cstring> // for strerror
#include <cerrno> // for `errno` variable

#include <iostream>

/* Prints an error message corresponding
 * to `errno` to the standard error stream,
 * preceded by the function name. It is
 * essentially an analogue of perror() */
void	print_sys_err(const char *func_name)
{
	std::cerr << func_name << ": " << strerror(errno) << std::endl;
}
