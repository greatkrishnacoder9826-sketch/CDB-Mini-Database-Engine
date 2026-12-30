#ifndef CDB_H
#define CDB_H
#define DB_FILE "data/mydb.cdb"

#define MAX_NAME 32
#define MAX_EMAIL 64
#define INITIAL_CAPACITY 2  // Chhota rakha hai taaki realloc jaldi test ho sake

typedef struct {
    int id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    int is_deleted; // 0 = active, 1 = deleted (Day 4 mein kaam aayega)
} Row;

typedef struct {
    Row *rows;      // Dynamic array of rows
    int count;      // Abhi kitne rows hain
    int capacity;   // Total kitni jagah allocated hai
} Table;

#endif