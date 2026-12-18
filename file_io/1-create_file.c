#include "main.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/**
 * create_file - Creates or truncates a file and writes text to it.
 * @filename: Path of the file to create or truncate.
 * @text_content: Text to write, or NULL for an empty file.
 *
 * Return: 1 on success, or -1 on failure.
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t length = 0;
	ssize_t written;

	if (!filename)
		return (-1);

	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC,
		  S_IRUSR | S_IWUSR);
	if (fd == -1)
		return (-1);

	if (text_content)
	{
		while (text_content[length] != '\0')
			length++;

		written = write(fd, text_content, length);
		if (written < 0 || (size_t)written != length)
		{
			close(fd);
			return (-1);
		}
	}

	if (close(fd) == -1)
		return (-1);
	return (1);
}
