#ifndef DATABASE_H
#define DATABASE_H

#define TABLE_SIZE 101

typedef struct Entry
{
    char *key;
    char *value;
    struct Entry *next;
} Entry;

typedef struct
{
    Entry *buckets[TABLE_SIZE];
    int count;
} Database;

void db_init(Database *db);
int db_set(Database *db, const char *key, const char *value);
char *db_get(Database *db, const char *key);
int db_delete(Database *db, const char *key);
int db_exists(Database *db, const char *key);
void db_keys(Database *db);
void db_flush(Database *db);
void db_free(Database *db);

#endif