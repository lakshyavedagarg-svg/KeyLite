#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "database.h"

/* djb2 hash function */
static unsigned long hash_key(const char *key)
{
    unsigned long hash = 5381;
    int c;

    while ((c = *key++))
    {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % TABLE_SIZE;
}

static char *copy_string(const char *str)
{
    char *copy = malloc(strlen(str) + 1);

    if (copy == NULL)
        return NULL;

    strcpy(copy, str);
    return copy;
}

void db_init(Database *db)
{
    for (int i = 0; i < TABLE_SIZE; i++)
        db->buckets[i] = NULL;

    db->count = 0;
}

int db_set(Database *db, const char *key, const char *value)
{
    unsigned long index = hash_key(key);

    Entry *current = db->buckets[index];

    /* Update an existing key */
    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            char *new_value = copy_string(value);

            if (new_value == NULL)
                return 0;

            free(current->value);
            current->value = new_value;

            return 1;
        }

        current = current->next;
    }

    /* Create a new key */
    Entry *new_entry = malloc(sizeof(Entry));

    if (new_entry == NULL)
        return 0;

    new_entry->key = copy_string(key);
    new_entry->value = copy_string(value);

    if (new_entry->key == NULL || new_entry->value == NULL)
    {
        free(new_entry->key);
        free(new_entry->value);
        free(new_entry);

        return 0;
    }

    /*
        Insert at beginning of linked list.
        This also handles hash collisions.
    */

    new_entry->next = db->buckets[index];
    db->buckets[index] = new_entry;

    db->count++;

    return 1;
}

char *db_get(Database *db, const char *key)
{
    unsigned long index = hash_key(key);

    Entry *current = db->buckets[index];

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
            return current->value;

        current = current->next;
    }

    return NULL;
}

int db_exists(Database *db, const char *key)
{
    return db_get(db, key) != NULL;
}

int db_delete(Database *db, const char *key)
{
    unsigned long index = hash_key(key);

    Entry *current = db->buckets[index];
    Entry *previous = NULL;

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            if (previous == NULL)
                db->buckets[index] = current->next;
            else
                previous->next = current->next;

            free(current->key);
            free(current->value);
            free(current);

            db->count--;

            return 1;
        }

        previous = current;
        current = current->next;
    }

    return 0;
}

void db_keys(Database *db)
{
    if (db->count == 0)
    {
        printf("(empty)\n");
        return;
    }

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Entry *current = db->buckets[i];

        while (current != NULL)
        {
            printf("%s\n", current->key);
            current = current->next;
        }
    }
}

void db_flush(Database *db)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Entry *current = db->buckets[i];

        while (current != NULL)
        {
            Entry *next = current->next;

            free(current->key);
            free(current->value);
            free(current);

            current = next;
        }

        db->buckets[i] = NULL;
    }

    db->count = 0;
}

void db_free(Database *db)
{
    db_flush(db);
}