#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cdb.h"

static FILE *open_database(const char *mode, const char **opened_path) {
    const char *paths[] = { DB_FILE, "CDB/" DB_FILE, "../" DB_FILE };
    size_t path_count = sizeof(paths) / sizeof(paths[0]);

    for (size_t i = 0; i < path_count; i++) {
        FILE *file = fopen(paths[i], mode);
        if (file != NULL) {
            if (opened_path != NULL) {
                *opened_path = paths[i];
            }
            return file;
        }
    }

    return NULL;
}

void init_table(Table *table) {
    table->count = 0;
    table->capacity = INITIAL_CAPACITY;
    table->rows = (Row *)malloc((size_t)table->capacity * sizeof(Row));
    if (table->rows == NULL) {
        printf("[FATAL] Memory allocation failed!\n");
        exit(1);
    }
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
        saved = fwrite(table->rows, sizeof(Row), (size_t)table->count, file) ==
                (size_t)table->count;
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

void insert_row(Table *table, int id, const char *name, const char *email) {
    if (id <= 0) {
        printf("[ERROR] ID must be a positive integer.\n");
        return;
    }
    if (find_row_by_id(table, id) != -1) {
        printf("[ERROR] Record with ID %d already exists.\n", id);
        return;
    }

    if (table->count == table->capacity) {
        int new_capacity = table->capacity * 2;
        Row *temp = (Row *)realloc(table->rows, (size_t)new_capacity * sizeof(Row));
        if (temp == NULL) {
            printf("[ERROR] Memory reallocation failed!\n");
            return;
        }
        table->rows = temp;
        table->capacity = new_capacity;
    }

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

static void print_table_border(void) {
    printf("+-------+-----------------+---------------------------+\n");
}

void select_all(Table *table) {
    int active = 0;
    printf("\n");
    print_table_border();
    printf("| %-5s | %-15s | %-25s |\n", "ID", "Name", "Email");
    print_table_border();

    for (int i = 0; i < table->count; i++) {
        if (table->rows[i].is_deleted == 0) {
            printf("| %-5d | %-15.15s | %-25.25s |\n",
                   table->rows[i].id,
                   table->rows[i].name,
                   table->rows[i].email);
            active++;
        }
    }
    if (active == 0) {
        printf("| %-51s |\n", "(No active records found)");
    }
    print_table_border();
    printf("\n");
}

void select_where_id(Table *table, int id) {
    int idx = find_row_by_id(table, id);
    if (idx == -1) {
        printf("[ERROR] Record with ID %d not found.\n", id);
        return;
    }

    Row *row = &table->rows[idx];
    printf("\n");
    print_table_border();
    printf("| %-5s | %-15s | %-25s |\n", "ID", "Name", "Email");
    print_table_border();
    printf("| %-5d | %-15.15s | %-25.25s |\n", row->id, row->name, row->email);
    print_table_border();
    printf("\n");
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

void print_stats(Table *table) {
    int active = 0;
    int deleted = 0;
    for (int i = 0; i < table->count; i++) {
        if (table->rows[i].is_deleted == 0) {
            active++;
        } else {
            deleted++;
        }
    }

    long file_size = 0;
    int size_available = 1;
    FILE *file = open_database("rb", NULL);
    if (file != NULL) {
        if (fseek(file, 0, SEEK_END) == 0) {
            file_size = ftell(file);
            if (file_size < 0) {
                size_available = 0;
            }
        } else {
            size_available = 0;
        }
        fclose(file);
    }

    printf("\n--- CDB Statistics ---\n");
    printf("Active Records  : %d\n", active);
    printf("Deleted Records : %d\n", deleted);
    printf("Table Capacity  : %d\n", table->capacity);
    if (size_available) {
        printf("DB File Size    : %ld bytes\n", file_size);
    } else {
        printf("DB File Size    : unavailable\n");
    }
    printf("----------------------\n\n");
}
