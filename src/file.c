#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#include "common.h"
#include "file.h"

/**
 * @brief Create a db file object
 *
 * @param filename Name of the database file
 * @return int - Returns the file descriptor on success and -1 on error.
 */
int create_db_file(char *filename)
{

  int fd = open(filename, O_RDONLY);
  if (fd != -1)
  {
    close(fd);
    printf("[-] File already exists\n");
    return STATUS_ERROR;
  }

  fd = open(filename, O_RDWR | O_CREAT, 0644);
  if (fd == -1)
  {
    perror("open");
    return STATUS_ERROR;
  }

  return fd;
}

/**
 * @brief Opens a db file object
 *
 * @param filename Name of the database file
 * @return int - Returns the file descriptor on success and -1 on error.
 */
int open_db_file(char *filename)
{

  int fd = open(filename, O_RDWR, 0644);
  if (fd == -1)
  {
    perror("open");
    return STATUS_ERROR;
  }

  return fd;
}
