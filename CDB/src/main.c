#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256

void print_help() {
    printf("\nAvailable Commands:\n");
    printf("  INSERT <id> <name> <email>  - Add a new record\n");
    printf("  SELECT                      - Show all records\n");
    printf("  .help                       - Show this help message\n");
    printf("  .exit                       - Exit CDB\n\n");
}

int main() {
    char input[MAX_INPUT];

    printf("CDB v1.0 - Mini Database Engine\n");
    printf("Type '.help' for commands or '.exit' to quit.\n\n");

    while (1) {
        printf("cdb > ");

        // User se poori line input lo
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break;
        }

        // Trailing newline '\n' ko remove karo
        input[strcspn(input, "\n")] = '\0';

        // Agar user ne khaali Enter dabaya toh skip karo
        if (strlen(input) == 0) {
            continue;
        }

        // Meta commands
        if (strcmp(input, ".exit") == 0) {
            printf("Goodbye!\n");
            break;
        } else if (strcmp(input, ".help") == 0) {
            print_help();
        }
        // Data commands
        else if (strncmp(input, "INSERT", 6) == 0) {
            int id;
            char name[32];
            char email[64];

            // sscanf check karega ki teeno values sahi se mili ya nahi
            if (sscanf(input, "INSERT %d %31s %63s", &id, name, email) == 3) {
                printf("[PARSED] ID: %d | Name: %s | Email: %s\n", id, name, email);
            } else {
                printf("[ERROR] Syntax: INSERT <id> <name> <email>\n");
            }
        } else if (strcmp(input, "SELECT") == 0) {
            printf("[INFO] Fetching all rows... (Day 2 mein implement hoga)\n");
        } else {
            printf("[ERROR] Unknown command: '%s'. Type '.help' for list.\n", input);
        }
    }

    return 0;
}