#ifndef PARSE_H
#define PARSE_H

#define HEADER_MAGIC 0x4c4c4144

// database header struct
struct dbheader_t {
    unsigned int magic;
    unsigned short version;
    unsigned short count;
    unsigned int filesize;
};

// employee details struct
struct employee_t {
    char name[128];
    char address[128];
    unsigned int hours;
};

/*
 * Creates a new database header for the database file.
 *
 * fd - File descriptor of the database file
 * headerOut - struct to store the database header
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int create_db_header(int fd, struct dbheader_t **headerOut);

/*
 * Validates the database header for any corrupted header values.
 *
 * fd - File descriptor of the database file
 * headerOut - struct to store the database header
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int validate_db_header(int fd, struct dbheader_t **headerOut);

/*
 * Reads the entire employees details from the database file.
 *
 * fd - File descriptor of the database file
 * dbhdr - struct contianing the database header
 * headerOut - struct to store the database header details read from
 * the database file
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int read_employees(int fd, struct dbheader_t *dbhdr,
                   struct employee_t **employeesOut);

/*
 * Writes the header values to the database file.
 *
 * fd - File descriptor of the database file
 * dbhdr - struct which contains the database header values
 * employeees - struct which contains the employees details
 *
 * employeesOut - struct to store the employees details raed from
 * the database file
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int output_file(int fd, struct dbheader_t *dbhdr, struct employee_t *employees);

/*
 * Adds a new employee to the database
 *
 * dbhdr - struct which contains the database header values
 * employees - array of struct which contains the existing employee details
 * fetched from the database file
 * addstring - string which contains the name,address,hours separated by ","
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int add_employee(struct dbheader_t *dbhdr, struct employee_t *employees,
                 char *addstring);

/*
 * Deletes a employee from the database
 *
 * dbhdr - struct which contains the database header values
 * employees - array of struct which contains the existing employee details
 * fetched from the database file
 * delstring - Name of the employee to delete
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int delete_employee(struct dbheader_t *dbhdr, struct employee_t **employees,
                    char *employee_name);

/*
 * Update hours worked by a employee
 *
 * dbhdr - struct which contains the database header values
 * employees - array of struct which contains the existing employee details
 * fetched from the database file
 * hourstring - Name of Employee and new working hours separated by ","
 *
 * Returns STATUS_SUCCESS on success, on error rteurns STATUS_ERROR.
 */
int update_employee_hours(struct dbheader_t *dbhdr,
                          struct employee_t *employees, char *hourstring);
/*
 * List all the employeees and their details
 *
 * dbhdr - struct which contains the database header values
 * employees - array of struct which contains the employee detaiis
 */
void list_employees(struct dbheader_t *dbhdr, struct employee_t *employees);

#endif
