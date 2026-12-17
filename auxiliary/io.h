#ifndef IO_H
#define IO_H

#include <stddef.h>
#include <sys/types.h>

ssize_t	read_all(int fs, void *buf, size_t len);

#endif
