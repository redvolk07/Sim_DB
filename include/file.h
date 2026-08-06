#ifndef FILE_H
#define FILE_H

/* Creates a new database file.

    Returns a valid file descriptor if a newfile is created, on error
    it will return STATUS_ERROR
*/
int create_db_file(char *filename);

/* Opens a database file for reading or writing.

    Returns a valid file descriptor if file exists and is ready for
    reading or writing, on error it will return STATUS_ERROR
*/
int open_db_file(char *filename);

#endif // !FILE_H
