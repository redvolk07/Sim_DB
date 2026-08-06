#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#include "common.h"
#include "file.h"

int create_db_file(char *filename) {

    // Checks whether the file already exists
    int fd = open(filename, O_RDONLY);
    if (fd != -1) {
        close(fd);
        printf("File already exists.\n");
        return STATUS_ERROR;
    }

    // If file dooesn't exist, Creates a new file
    fd = open(filename, O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }

    return fd;
}

int open_db_file(char *filename) {

    // Opens a file for reading or writing
    int fd = open(filename, O_RDWR, 0644);
    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }

    return fd;
}
