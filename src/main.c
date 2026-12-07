#include <stdio.h>
#include <string.h>

#include "database.h"

#define INPUT_SIZE 1024

static void print_help(void)
{
    printf("\nAvailable commands:\n");
    printf("  SET key value    Store a key-value pair\n");
    printf("  GET key          Retrieve a value\n");
    printf("  DEL key          Delete a key\n");
    printf("  EXISTS key       Check whether a key exists\n");
    printf("  KEYS             Display all keys\n");
    printf("  FLUSHALL         Delete all keys\n");
    printf("  COUNT            Display number of keys\n");
    printf("  HELP             Display commands\n");
    printf("  EXIT             Close KeyLite\n\n");
}

int main(void)
{
    Database db;

    char input[INPUT_SIZE];
    char command[50];
    char key[256];
    char value[512];

    db_init(&db);

    printf("========================================\n");
    printf("                 KeyLite\n");
    printf("     Lightweight Key-Value Store\n");
    printf("========================================\n");
    printf("Type HELP to view available commands.\n\n");

    while (1)
    {
        printf("keylite> ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        input[strcspn(input, "\n")] = '\0';

        if (sscanf(input, "%49s", command) != 1)
            continue;

        /* SET */

        if (strcmp(command, "SET") == 0)
        {
            if (sscanf(input, "%*s %255s %511[^\n]", key, value) == 2)
            {
                if (db_set(&db, key, value))
                    printf("OK\n");
                else
                    printf("ERROR: Memory allocation failed.\n");
            }
            else
            {
                printf("Usage: SET key value\n");
            }
        }

        /* GET */

        else if (strcmp(command, "GET") == 0)
        {
            if (sscanf(input, "%*s %255s", key) == 1)
            {
                char *result = db_get(&db, key);

                if (result != NULL)
                    printf("%s\n", result);
                else
                    printf("(nil)\n");
            }
            else
            {
                printf("Usage: GET key\n");
            }
        }

        /* DEL */

        else if (strcmp(command, "DEL") == 0)
        {
            if (sscanf(input, "%*s %255s", key) == 1)
                printf("%d\n", db_delete(&db, key));
            else
                printf("Usage: DEL key\n");
        }

        /* EXISTS */

        else if (strcmp(command, "EXISTS") == 0)
        {
            if (sscanf(input, "%*s %255s", key) == 1)
                printf("%d\n", db_exists(&db, key));
            else
                printf("Usage: EXISTS key\n");
        }

        /* KEYS */

        else if (strcmp(command, "KEYS") == 0)
        {
            db_keys(&db);
        }

        /* COUNT */

        else if (strcmp(command, "COUNT") == 0)
        {
            printf("%d\n", db.count);
        }

        /* FLUSHALL */

        else if (strcmp(command, "FLUSHALL") == 0)
        {
            db_flush(&db);
            printf("OK\n");
        }

        /* HELP */

        else if (strcmp(command, "HELP") == 0)
        {
            print_help();
        }

        /* EXIT */

        else if (strcmp(command, "EXIT") == 0 ||
                 strcmp(command, "QUIT") == 0)
        {
            printf("Closing KeyLite...\n");
            break;
        }

        else
        {
            printf("Unknown command. Type HELP.\n");
        }
    }

    db_free(&db);

    return 0;
}