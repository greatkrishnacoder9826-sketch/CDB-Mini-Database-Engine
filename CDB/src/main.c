#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cdb.h"


#define MAX_INPUT 256

void init_table(Table *table) {
    table->count = 0;
    table->capacity = INITIAL_CAPACITY;
    table->rows = (Row *)malloc(table->capacity * sizeof(Row));
    if (table->rows == NULL) {
        printf("[FATAL] Memory allocation failed!\n");
        exit(1);
    }
}

void insert_row(Table *table, int id, const char *name, const char *email) {
    // 1. Duplicate ID check
    for (int i = 0; i < table->count; i++) {
        if (table->rows[i].is_deleted == 0 && table->rows[i].id == id) {
            printf("[ERROR] Record with ID %d already exists.\n", id);
            return;
        }
    }

    // 2. Resize if full (Dynamic Memory!)
    if (table->count == table->capacity) {
        int new_capacity = table->capacity * 2;
        Row *temp = (Row *)realloc(table->rows, new_capacity * sizeof(Row));
        if (temp == NULL) {
            printf("[ERROR] Memory reallocation failed!\n");
            return;
        }
        table->rows = temp;
        table->capacity = new_capacity;
        printf("[DEBUG] Table resized to capacity: %d\n", table->capacity);
    }

    // 3. Insert new row
    Row *row = &table->rows[table->count];
    row->id = id;
    strncpy(row->name, name, MAX_NAME - 1);
    row->name[MAX_NAME - 1] = '\0';
    strncpy(row->email, email, MAX_EMAIL - 1);
    row->email[MAX_EMAIL - 1] = '\0';
    row->is_deleted = 0;

    table->count++;
    printf("[OK] Record inserted (ID: %d).\n", id);
}

void select_all(Table *table) {
    int active = 0;
    printf("\n--- Records ---\n");
    for (int i = 0; i < table->count; i++) {
        if (table->rows[i].is_deleted == 0) {
            printf("ID: %d | Name: %s | Email: %s\n",
                   table->rows[i].id,
                   table->rows[i].name,
                   table->rows[i].email);
            active++;
        }
    }
    if (active == 0) {
        printf("(No records found)\n");
    }
    printf("---------------\n\n");
}

void free_table(Table *table) {
    free(table->rows);
    table->rows = NULL;
    table->count = 0;
    table->capacity = 0;
}

void print_help() {
    printf("\nAvailable Commands:\n");
    printf("  INSERT <id> <name> <email>  - Add a new record\n");
    printf("  SELECT                      - Show all records\n");
    printf("  .help                       - Show this help message\n");
    printf("  .exit                       - Exit CDB\n\n");
}

int main() {
    Table table;
    init_table(&table);

    char input[MAX_INPUT];
    printf("CDB v1.0 - Mini Database Engine\n");
    printf("Type '.help' for commands or '.exit' to quit.\n\n");

    while (1) {
        printf("cdb > ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            free_table(&table);
            break;
        }
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) continue;

        if (strcmp(input, ".exit") == 0) {
            free_table(&table);
            printf("Goodbye!\n");
            break;
        } else if (strcmp(input, ".help") == 0) {
            print_help();
        } else if (strncmp(input, "INSERT", 6) == 0) {
            int id;
            char name[MAX_NAME];
            char email[MAX_EMAIL];
            if (sscanf(input, "INSERT %d %31s %63s", &id, name, email) == 3) {
                insert_row(&table, id, name, email);
            } else {
                printf("[ERROR] Syntax: INSERT <id> <name> <email>\n");
            }
        } else if (strcmp(input, "SELECT") == 0) {
            select_all(&table);
        } else {
            printf("[ERROR] Unknown command: '%s'. Type '.help' for list.\n", input);
        }
    }

    return 0;
}