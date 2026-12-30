#ifndef CDB_H
#define CDB_H

#define DB_FILE "data/mydb.cdb"
#define MAX_NAME 32
#define MAX_EMAIL 64
#define MAX_INPUT 256
#define INITIAL_CAPACITY 2

typedef struct {
    int id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    int is_deleted;
} Row;

typedef struct {
    Row *rows;
    int count;
    int capacity;
} Table;

int save_table(Table *table);
void load_table(Table *table);
void init_table(Table *table);
void free_table(Table *table);
int find_row_by_id(Table *table, int id);
void insert_row(Table *table, int id, const char *name, const char *email);
void select_all(Table *table);
void select_where_id(Table *table, int id);
void update_row(Table *table, int id, const char *new_name, const char *new_email);
void delete_row(Table *table, int id);
void compact_table(Table *table);
void print_stats(Table *table);

void print_help(void);
int execute_command(Table *table, const char *input);

#endif