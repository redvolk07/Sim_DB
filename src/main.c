#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "common.h"
#include "file.h"
#include "parse.h"

// Displays the usage message
void print_usage(char *argv[]) {
    printf("Usage: %s -n -f <database file> -a <Employee Details> -d <Employee "
           "name> -l\n",
           argv[0]);
    printf("\t -n - create new database file\n");
    printf("\t -f - (required) path to database file\n");
    printf("\t -a - Employee name,address,hours worked separated by ',' \n");
    printf("\t -d - Name of the employee to delete\n");
    printf("\t -u - Name of the employee to be updated, hours Worked separated "
           "by ',' \n");
    printf("\t -l - List the employees in the database file\n");
}

void free_allocated(struct dbheader_t *dbhdr, struct employee_t *employees) {
    free(dbhdr);
    free(employees);
}

int main(int argc, char *argv[]) {

    char *filepath = NULL;
    char *addstring = NULL;
    char *delstring = NULL;
    char *hourstring = NULL;

    bool newfile = false;
    bool list = false;

    int hours_worked;
    int c;
    int dbfd;

    struct dbheader_t *dbhdr = NULL;
    struct employee_t *employees = NULL;

    // To parse command line options.
    // getopt returns -1 if all command line options have been parsed
    while ((c = getopt(argc, argv, "nf:a:d:u:l")) != -1) {
        switch (c) {
        case 'n':
            newfile = true;
            break;
        case 'f':
            filepath = optarg;
            break;
        case 'a':
            addstring = optarg;
            break;
        case 'd':
            delstring = optarg;
            break;
        case 'u':
            hourstring = optarg;
            break;
        case 'l':
            list = true;
            break;
        default:
            print_usage(argv);
            return -1;
        }
    }

    // Checks if filepath is given or not, if not displays
    // the usage message
    if (filepath == NULL) {
        printf("Filepath is a required argument.\n");
        print_usage(argv);
        return 0;
    }

    // If a newfile option is specified
    if (newfile) {
        dbfd = create_db_file(filepath);

        // Checks whether a new database file is created or any error happened
        if (dbfd == STATUS_ERROR) {
            fprintf(stderr, "Unable to create database file.\n");
            return -1;
        }

        // Try to create a new database header for the newly created database
        // file and checks if any error happened
        if (create_db_header(dbfd, &dbhdr) == STATUS_ERROR) {
            fprintf(stderr, "Failed to create database header.\n");
            return -1;
        }

        // If a newfile option is not specified
    } else {
        // Try to open the database file and checks if the database file
        // is opened or any error happened
        dbfd = open_db_file(filepath);
        if (dbfd == STATUS_ERROR) {
            fprintf(stderr, "Unable to open database file.\n");
            return -1;
        }

        // validates the database haeder for any corruption
        if (validate_db_header(dbfd, &dbhdr) == STATUS_ERROR) {
            fprintf(stderr, "Failed to validate database header.\n");
            return -1;
        }
    }

    // Reads the entire employees details from the database file
    if (read_employees(dbfd, dbhdr, &employees) != STATUS_SUCCESS) {
        fprintf(stderr, "Failed to read employees.\n");
        return -1;
    }

    // If an add employee option is specified, it increments the employee count
    // and reallocates the memory for accomodating the new employee
    if (addstring) {
        dbhdr->count++;
        struct employee_t *temp =
            realloc(employees, dbhdr->count * (sizeof(struct employee_t)));
        if (employees == NULL) {
            perror("realloc");
            // frees the alloacted memory blocks
            free_allocated(dbhdr, employees);
            return -1;
        }
        employees = temp;
        add_employee(dbhdr, employees, addstring);
    }

    // If a delete employee option is specified, the employee name is given to
    // the delete function
    if (delstring) {
        if (delete_employee(dbhdr, &employees, delstring) == STATUS_ERROR) {
            fprintf(stderr, "Delete operation failed.\n");
            return -1;
        }
    }

    // If a update employee working hour option is specified, the employee name
    // along with the new working hours separated by "," is given to the update
    // function
    if (hourstring) {
        if (update_employee_hours(dbhdr, employees, hourstring) ==
            STATUS_ERROR) {
            fprintf(stderr, "Update operation failed.\n");
            free_allocated(dbhdr, employees);
            return -1;
        }
    }

    // If list option is specified, it lists the employee details
    if (list) {
        list_employees(dbhdr, employees);
    }

    // writes the modified employee header and employees details to the
    // database file
    output_file(dbfd, dbhdr, employees);

    free_allocated(dbhdr, employees);

    return 0;
}
