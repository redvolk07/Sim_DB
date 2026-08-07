#include <arpa/inet.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "common.h"
#include "parse.h"

void list_employees(struct dbheader_t *dbhdr, struct employee_t *employees) {
    // Iterates through each employee and displays it to
    // the stdout
    for (int i = 0; i < dbhdr->count; i++) {
        printf("Employee %d\n", i);
        printf("\tName : %s\n", employees[i].name);
        printf("\tAddress : %s\n", employees[i].address);
        printf("\tHours : %d\n", employees[i].hours);
    }
}

int update_employee_hours(struct dbheader_t *dbhdr,
                          struct employee_t *employees, char *hourstring) {

    // updates to true when employee is founnd in the database
    bool employee_found = false;

    // splits and assigns the employee name and hours
    char *employee_name = strtok(hourstring, ",");
    int hours = atoi(strtok(NULL, ","));

    // Checks whether the hours entered is valid
    if (hours == 0) {
        fprintf(
            stderr,
            "Invalid working hours enetered, should be integer and not zero\n");
        return STATUS_ERROR;
    }

    // Compares each employees name value with employee name which need to be
    // deleted
    for (int i = 0; i < dbhdr->count; i++) {
        // Case sensitive comparison upto atmost 128 bytes
        if (strncmp(employees[i].name, employee_name, 128) == 0) {
            // if employee is present updates the working hours
            employees[i].hours = hours;
            employee_found = true;
            break;
        }
    }

    // Checks if the employee was found and hours was updated.
    if (employee_found == false) {
        printf("There is no employee named %s in the database.\n",
               employee_name);
        return STATUS_ERROR;
    }

    return STATUS_SUCCESS;
}

int delete_employee(struct dbheader_t *dbhdr, struct employee_t **employees,
                    char *employee_name) {

    // Updates if employee is present in the database
    int employee_index;
    bool employee_found = false;

    // Temporary struct pointer to store the address of employees
    // It is choosen beacuse we need to reallocate the allocated space if a
    // employee is removed. if return value of realloc is directly assigned to
    // employees, if realloc failed then the employees will point to NULL and we
    // will lost the employee details.
    struct employee_t *temp_employees = *employees;

    // Compares each employees name value with employee name which need to be
    // updated
    for (int i = 0; i < dbhdr->count; i++) {
        if (strncmp(temp_employees[i].name, employee_name, 128) == 0) {

            employee_index = i;
            employee_found = true;
            break;
        }
    }

    // Checks if the employee was found
    if (employee_found == false) {
        printf("There is no employee named %s in the database.\n",
               employee_name);
        return STATUS_ERROR;
    }

    // Shifts all employees after the employee that needs to be deleted one
    // place backward. Which means, suppose employee 2 is being deleted then
    // employee 3 will become employee 2, employee 4 will become employee 3 and
    // so on. Index of the all employees after the deleted employee will be
    // reduced by 1. Index of employees before the deleted employee will be
    // same.
    for (int i = employee_index; i < dbhdr->count - 1; i++) {
        temp_employees[i] = temp_employees[i + 1];
    }

    // Decrements the employee count after deletion
    dbhdr->count--;

    // frees the excessive memory needed for the deleted employee by
    // reallocating memory
    temp_employees =
        realloc(temp_employees, dbhdr->count * (sizeof(struct employee_t)));
    if (temp_employees == NULL) {
        perror("realloc");
        return STATUS_ERROR;
    }

    // Assigns the address of the reallocated memory to the employees pointer
    *employees = temp_employees;

    return STATUS_SUCCESS;
}

int add_employee(struct dbheader_t *dbhdr, struct employee_t *employees,
                 char *addstring) {

    // splits the addstring to name,adddress,hours using a delimiter ","
    // strtok break the addstring to a sequence of tokens/strings based
    // on the delimiter
    char *name = strtok(addstring, ",");
    // In order to get the subsequent string from the same adddstring
    // the first parameter to strtok should be null.
    char *address = strtok(NULL, ",");
    char *hours = strtok(NULL, ",");

    // copies the name and adddress to employees struct of
    // that particular employee
    strncpy(employees[dbhdr->count - 1].name, name,
            sizeof(employees[dbhdr->count - 1].name));
    strncpy(employees[dbhdr->count - 1].address, address,
            sizeof(employees[dbhdr->count - 1].address));
    // converts the hours from string to integer and assign
    // it employee hours
    employees[dbhdr->count - 1].hours = atoi(hours);

    return STATUS_SUCCESS;
}

int read_employees(int fd, struct dbheader_t *dbhdr,
                   struct employee_t **employeesOut) {

    // Checks if the file descriptor is valid
    if (fd < 0) {
        fprintf(stderr, "Got a bad file descriptor from the user.\n");
        return STATUS_ERROR;
    }

    int count = dbhdr->count;

    // Allocates space for storing employees struct
    struct employee_t *employees = calloc(count, sizeof(struct employee_t));
    if (employees == NULL) {
        fprintf(stderr, "Calloc failed to allocate space for employees.\n");
        return STATUS_ERROR;
    }

    // Reads employees form the database file
    if (read(fd, employees, count * sizeof(struct employee_t)) == -1) {
        perror("read");
        free(employees);
        return STATUS_ERROR;
    }

    // Converts each employees hours from network endian to host endian
    // for further processing
    for (int i = 0; i < count; i++) {
        employees[i].hours = ntohl(employees[i].hours);
    }

    // Replaces the pointer address of employeesOut with the pointer adddress
    // of emloyees
    *employeesOut = employees;

    return STATUS_SUCCESS;
}

int output_file(int fd, struct dbheader_t *dbhdr,
                struct employee_t *employees) {

    // Checks if the file descriptor is valid
    if (fd < 0) {
        fprintf(stderr, "Got a bad file descriptor from the user.\n");
        return STATUS_ERROR;
    }

    // temporarily stores the count for writing employees later
    // since the dbhdr->count is converted from host endian to
    // network endian before writing
    int employee_count = dbhdr->count;

    // If employees were deleted the filesize of the database file remains the
    // same. Inorder to shrink the filesize after deletion ftruncate is used.
    ftruncate(fd, sizeof(struct dbheader_t) +
                      employee_count * sizeof(struct employee_t));

    // Converts the database header value from host endian to
    // network endian for storing in disk
    dbhdr->count = htons(dbhdr->count);
    dbhdr->version = htons(dbhdr->version);
    dbhdr->magic = htonl(dbhdr->magic);
    // Modifies the filesize after if new employees are addded
    dbhdr->filesize = htonl(sizeof(struct dbheader_t) +
                            employee_count * sizeof(struct employee_t));

    // Moves the cursor to the start of the file for writing
    // database header
    lseek(fd, 0, SEEK_SET);

    // Writes the database header to the database file
    write(fd, dbhdr, sizeof(struct dbheader_t));

    // Writes the employees to the database file
    for (int i = 0; i < employee_count; i++) {
        // employee hours is converted to network endian before writing
        employees[i].hours = htonl(employees[i].hours);
        write(fd, &employees[i], sizeof(struct employee_t));
    }

    return STATUS_SUCCESS;
}

int validate_db_header(int fd, struct dbheader_t **headerOut) {
    // Checks if the file descriptor is valid
    if (fd < 0) {
        fprintf(stderr, "Got a bad file descriptor from the user.\n");
        return STATUS_ERROR;
    }

    // Allocates space for a dbheader_t struct
    struct dbheader_t *header = calloc(1, sizeof(struct dbheader_t));
    // Checks whether the calloc failed to allocate space
    if (header == NULL) {
        fprintf(stderr, "Calloc failed to create db header.\n");
        return STATUS_ERROR;
    }

    // Reads the database header from the file
    if (read(fd, header, sizeof(struct dbheader_t)) !=
        sizeof(struct dbheader_t)) {
        perror("read");
        free(header);
        return STATUS_ERROR;
    }

    // Converts the database header value from network endian to
    // host endian for processing
    header->version = ntohs(header->version);
    header->count = ntohs(header->count);
    header->magic = ntohl(header->magic);
    header->filesize = ntohl(header->filesize);

    // Checks if the header magic and magic value in
    // database header matches
    if (header->magic != HEADER_MAGIC) {
        fprintf(stderr, "Incorrect header magic.\n");
        free(header);
        return STATUS_ERROR;
    }

    // Checks if the database header version of the file is valid
    if (header->version != 0x1) {
        fprintf(stderr, "Incorrect header version.\n");
        free(header);
        return STATUS_ERROR;
    }

    // Obtains the filesize of the database file
    struct stat dbstat = {0};
    if (fstat(fd, &dbstat) == -1) {
        perror("fstat");
        free(header);
        return STATUS_ERROR;
    }

    // Checks if the actual filesize of the database file and
    // filesize in database header matches
    if (header->filesize != dbstat.st_size) {
        fprintf(stderr, "Corrupted database.\n");
        free(header);
        return STATUS_ERROR;
    }

    // Replaces the pointer address of headerOut with the pointer adddress
    // of header
    *headerOut = header;

    return STATUS_SUCCESS;
}

int create_db_header(int fd, struct dbheader_t **headerOut) {
    // Allocates space for a dbheader_t struct
    struct dbheader_t *header = calloc(1, sizeof(struct dbheader_t));
    // Checks whether the calloc failed to allocate space
    if (header == NULL) {
        fprintf(stderr, "Calloc failed to create db header.\n");
        return STATUS_ERROR;
    }

    // Assigns values for dbheader elements
    header->version = 0x1;
    header->count = 0;
    header->magic = HEADER_MAGIC;
    header->filesize = sizeof(struct dbheader_t);

    // Replaces the pointer address of headerOut with the pointer adddress
    // of header
    *headerOut = header;

    return STATUS_SUCCESS;
}
