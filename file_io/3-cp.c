#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * close_file - Closes a file descriptor.
 * @fd: The descriptor to close.
 */
static void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_data - Copies data from one file descriptor to another.
 * @src: Source descriptor.
 * @dst: Destination descriptor.
 * @from: Source file name.
 * @to: Destination file name.
 */
static void copy_data(int src, int dst, const char *from, const char *to)
{
	char buffer[1024];
	ssize_t count, offset, written;

	while ((count = read(src, buffer, sizeof(buffer))) > 0)
	{
		offset = 0;
		while (offset < count)
		{
			written = write(dst, buffer + offset, count - offset);
			if (written <= 0)
			{
				dprintf(STDERR_FILENO, "Error: Can't write to %s\n", to);
				exit(99);
			}
			offset += written;
		}
	}
	if (count == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", from);
		exit(98);
	}
}

/**
 * main - Copies a source file to a destination file.
 * @argc: Number of arguments.
 * @argv: Argument vector.
 *
 * Return: 0 on success.
 */
int main(int argc, char **argv)
{
	int src, dst;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	src = open(argv[1], O_RDONLY);
	if (src == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
	dst = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (dst == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		exit(99);
	}
	copy_data(src, dst, argv[1], argv[2]);
	close_file(src);
	close_file(dst);
	return (0);
}
