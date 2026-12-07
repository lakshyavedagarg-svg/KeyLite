#include <stdio.h>
#include <string.h>

#define INPUT_SIZE 1024

int main(void)
{
    char input[INPUT_SIZE];

    printf("=================================\n");
    printf("            KeyLite\n");
    printf(" Lightweight Key-Value Store\n");
    printf("=================================\n");
    printf("Type HELP to view available commands.\n\n");

    while (1)
    {
        printf("keylite> ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            break;
        }

        /* Remove the newline added by fgets */
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "HELP") == 0)
        {
            printf("\nAvailable commands:\n");
            printf("SET key value\n");
            printf("GET key\n");
            printf("DEL key\n");
            printf("EXISTS key\n");
            printf("KEYS\n");
            printf("EXIT\n\n");
        }
        else if (strcmp(input, "EXIT") == 0 ||
                 strcmp(input, "QUIT") == 0)
        {
            printf("Closing KeyLite...\n");
            break;
        }
        else if (strlen(input) == 0)
        {
            continue;
        }
        else
        {
            printf("Unknown command. Type HELP.\n");
        }
    }

    return 0;
}