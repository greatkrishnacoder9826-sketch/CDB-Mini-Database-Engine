#include <stdio.h>
#include <string.h>
#include "cdb.h"

int main(void) {
    Table table;
    init_table(&table);
    load_table(&table);

    char input[MAX_INPUT];
    printf("\nCDB v1.0 - Mini Database Engine\n");
    printf("Type '.help' for commands or '.exit' to quit.\n\n");

    while (1) {
        printf("cdb > ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            continue;
        }

        if (!execute_command(&table, input)) {
            break;
        }
    }

    int saved = save_table(&table);
    free_table(&table);
    if (saved) {
        printf("[OK] Database saved. Goodbye!\n");
    } else {
        printf("[ERROR] Database could not be saved. Goodbye!\n");
    }
    return saved ? 0 : 1;
}
