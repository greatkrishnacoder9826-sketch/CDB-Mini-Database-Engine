#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cdb.h"


#define MAX_INPUT 256

int save_table(Table *table);
void load_table(Table *table);

static FILE *open_database(const char *mode, const char **opened_path) {
    const char *paths[] = { DB_FILE, "CDB/" DB_FILE, "../" DB_FILE };
    size_t path_count = sizeof(paths) / sizeof(paths[0]);

    for (size_t i = 0; i < path_count; i++) {
        FILE *file = fopen(paths[i], mode);
        if (file != NULL) {
            *opened_path = paths[i];
            return file;
        }
    }

    return NULL;
}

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
    if (id <= 0) {
        printf("[ERROR] ID must be a positive integer.\n");
        return;
    }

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
    if (!save_table(table)) {
        printf("[ERROR] Record inserted in memory but could not be saved.\n");
    }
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

int save_table(Table *table) {
    const char *file_path = NULL;
    FILE *file = open_database("wb", &file_path);
    if (file == NULL) {
        printf("[ERROR] Could not open database file. Tried '%s', 'CDB/%s', and '../%s'.\n",
               DB_FILE, DB_FILE, DB_FILE);
        return 0;
    }

    int saved = fwrite(&table->count, sizeof(int), 1, file) == 1;
    if (saved && table->count > 0) {
        saved = fwrite(table->rows, sizeof(Row), table->count, file) == (size_t)table->count;
    }
    if (fclose(file) != 0) {
        saved = 0;
    }

    if (!saved) {
        printf("[ERROR] Could not write database file '%s'.\n", file_path);
    }
    return saved;
}

void load_table(Table *table) {
    const char *file_path = NULL;
    FILE *file = open_database("rb", &file_path);
    if (file == NULL) {
        printf("[INFO] No existing database found. Starting fresh.\n");
        return;
    }

    int saved_count = 0;
    if (fread(&saved_count, sizeof(int), 1, file) != 1 || saved_count < 0) {
        printf("[ERROR] Database file '%s' has an invalid row count.\n", file_path);
        fclose(file);
        return;
    }

    if (saved_count > table->capacity) {
        Row *temp = (Row *)realloc(table->rows, (size_t)saved_count * sizeof(Row));
        if (temp == NULL) {
            printf("[FATAL] Memory reallocation failed while loading DB!\n");
            fclose(file);
            exit(1);
        }
        table->rows = temp;
        table->capacity = saved_count;
    }

    if (saved_count > 0 &&
        fread(table->rows, sizeof(Row), (size_t)saved_count, file) != (size_t)saved_count) {
        printf("[ERROR] Database file '%s' is incomplete.\n", file_path);
        fclose(file);
        return;
    }

    table->count = saved_count;
    fclose(file);
    printf("[OK] Loaded %d record(s) from '%s'.\n", table->count, file_path);
}

int find_row_by_id(Table *table, int id) {
    for (int i = 0; i < table->count; i++) {
        if (table->rows[i].is_deleted == 0 && table->rows[i].id == id) {
            return i;
        }
    }
    return -1;
}

void select_where_id(Table *table, int id) {
    int idx = find_row_by_id(table, id);
    if (idx == -1) {
        printf("[ERROR] Record with ID %d not found.\n", id);
        return;
    }

    Row *row = &table->rows[idx];
    printf("\n--- Record Found ---\n");
    printf("ID: %d | Name: %s | Email: %s\n", row->id, row->name, row->email);
    printf("--------------------\n\n");
}

void update_row(Table *table, int id, const char *new_name, const char *new_email) {
    int idx = find_row_by_id(table, id);
    if (idx == -1) {
        printf("[ERROR] Record with ID %d not found.\n", id);
        return;
    }

    Row *row = &table->rows[idx];
    strncpy(row->name, new_name, MAX_NAME - 1);
    row->name[MAX_NAME - 1] = '\0';
    strncpy(row->email, new_email, MAX_EMAIL - 1);
    row->email[MAX_EMAIL - 1] = '\0';

    if (save_table(table)) {
        printf("[OK] Record ID %d updated.\n", id);
    } else {
        printf("[ERROR] Record ID %d updated in memory but could not be saved.\n", id);
    }
}

void delete_row(Table *table, int id) {
    int idx = find_row_by_id(table, id);
    if (idx == -1) {
        printf("[ERROR] Record with ID %d not found.\n", id);
        return;
    }

    table->rows[idx].is_deleted = 1;
    if (save_table(table)) {
        printf("[OK] Record ID %d deleted.\n", id);
    } else {
        printf("[ERROR] Record ID %d deleted in memory but could not be saved.\n", id);
    }
}

void compact_table(Table *table) {
    int write_idx = 0;
    int removed = 0;

    for (int i = 0; i < table->count; i++) {
        if (table->rows[i].is_deleted == 0) {
            if (write_idx != i) {
                table->rows[write_idx] = table->rows[i];
            }
            write_idx++;
        } else {
            removed++;
        }
    }

    table->count = write_idx;
    if (save_table(table)) {
        printf("[OK] Compaction complete. Permanently removed %d deleted record(s).\n", removed);
    } else {
        printf("[ERROR] Compaction completed in memory but could not be saved.\n");
    }
}

void print_help() {
    printf("\nAvailable Commands:\n");
    printf("  INSERT <id> <name> <email>  - Add a new record\n");
    printf("  SELECT                      - Show all active records\n");
    printf("  SELECT WHERE id = <id>      - Find an active record by ID\n");
    printf("  UPDATE <id> <name> <email>  - Update a record\n");
    printf("  DELETE <id>                 - Soft-delete a record\n");
    printf("  .compact                    - Permanently remove deleted records\n");
    printf("  .help                       - Show this help message\n");
    printf("  .exit                       - Exit CDB\n\n");
}

int main() {
    Table table;
    init_table(&table);
    load_table(&table);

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
            int saved = save_table(&table);
            free_table(&table);
            if (saved) {
                printf("[OK] Database saved. Goodbye!\n");
            } else {
                printf("[ERROR] Database could not be saved. Goodbye!\n");
            }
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
        } else if (strcmp(input, ".compact") == 0) {
            compact_table(&table);
        } else if (strncmp(input, "SELECT WHERE", 12) == 0) {
            int id;
            if (sscanf(input, "SELECT WHERE id = %d", &id) == 1) {
                select_where_id(&table, id);
            } else {
                printf("[ERROR] Syntax: SELECT WHERE id = <id>\n");
            }
        } else if (strcmp(input, "SELECT") == 0) {
            select_all(&table);
        } else if (strncmp(input, "UPDATE", 6) == 0) {
            int id;
            char name[MAX_NAME];
            char email[MAX_EMAIL];
            if (sscanf(input, "UPDATE %d %31s %63s", &id, name, email) == 3) {
                update_row(&table, id, name, email);
            } else {
                printf("[ERROR] Syntax: UPDATE <id> <name> <email>\n");
            }
        } else if (strncmp(input, "DELETE", 6) == 0) {
            int id;
            if (sscanf(input, "DELETE %d", &id) == 1) {
                delete_row(&table, id);
            } else {
                printf("[ERROR] Syntax: DELETE <id>\n");
            }
        } else {
            printf("[ERROR] Unknown command: '%s'. Type '.help' for list.\n", input);
        }
    }

    return 0;
}