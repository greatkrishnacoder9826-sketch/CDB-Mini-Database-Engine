#include <stdio.h>
#include <string.h>
#include "cdb.h"

void print_help(void) {
    printf("\nAvailable Commands:\n");
    printf("  INSERT <id> <name> <email>  - Add a new record\n");
    printf("  SELECT                      - Show all active records\n");
    printf("  SELECT WHERE id = <id>      - Find record by ID\n");
    printf("  UPDATE <id> <name> <email>  - Update an existing record\n");
    printf("  DELETE <id>                 - Soft-delete a record\n");
    printf("  .stats                      - Show database statistics\n");
    printf("  .compact                    - Permanently purge deleted records\n");
    printf("  .help                       - Show this help message\n");
    printf("  .exit                       - Save and exit CDB\n\n");
}

int execute_command(Table *table, const char *input) {
    if (strcmp(input, ".exit") == 0) {
        return 0;
    } else if (strcmp(input, ".help") == 0) {
        print_help();
    } else if (strcmp(input, ".stats") == 0) {
        print_stats(table);
    } else if (strcmp(input, ".compact") == 0) {
        compact_table(table);
    } else if (strncmp(input, "INSERT", 6) == 0) {
        int id;
        char name[MAX_NAME];
        char email[MAX_EMAIL];
        if (sscanf(input, "INSERT %d %31s %63s", &id, name, email) == 3) {
            insert_row(table, id, name, email);
        } else {
            printf("[ERROR] Syntax: INSERT <id> <name> <email>\n");
        }
    } else if (strncmp(input, "SELECT WHERE", 12) == 0) {
        int id;
        if (sscanf(input, "SELECT WHERE id = %d", &id) == 1) {
            select_where_id(table, id);
        } else {
            printf("[ERROR] Syntax: SELECT WHERE id = <id>\n");
        }
    } else if (strcmp(input, "SELECT") == 0) {
        select_all(table);
    } else if (strncmp(input, "UPDATE", 6) == 0) {
        int id;
        char name[MAX_NAME];
        char email[MAX_EMAIL];
        if (sscanf(input, "UPDATE %d %31s %63s", &id, name, email) == 3) {
            update_row(table, id, name, email);
        } else {
            printf("[ERROR] Syntax: UPDATE <id> <name> <email>\n");
        }
    } else if (strncmp(input, "DELETE", 6) == 0) {
        int id;
        if (sscanf(input, "DELETE %d", &id) == 1) {
            delete_row(table, id);
        } else {
            printf("[ERROR] Syntax: DELETE <id>\n");
        }
    } else {
        printf("[ERROR] Unknown command: '%s'. Type '.help' for list.\n", input);
    }

    return 1;
}
