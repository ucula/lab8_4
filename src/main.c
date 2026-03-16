#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembler.h"

#define MAX_LINES 1024
#define MAX_LINE_LEN 512

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <assembly_file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror("fopen");
        return 1;
    }

    /* Read assembly file */
    const char **lines = malloc(MAX_LINES * sizeof(char *));
    int line_count = 0;

    char buffer[MAX_LINE_LEN];
    while (fgets(buffer, sizeof(buffer), f) && line_count < MAX_LINES) {
        /* Remove newline */
        int len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        lines[line_count] = malloc(strlen(buffer) + 1);
        strcpy((char *)lines[line_count], buffer);
        line_count++;
    }

    fclose(f);

    /* Assemble */
    AssemblyOutput out = assemble(lines, line_count);

    if (out.error) {
        fprintf(stderr, "Assembly error: %s\n", out.error_msg);
        return 1;
    }

    /* Output machine code as hex */
    printf("# Machine code (hex):\n");
    for (int i = 0; i < out.count; i++) {
        printf("0x%08x\n", out.code[i]);
    }

    printf("\n# Symbol table:\n");
    for (int i = 0; i < out.symbols.count; i++) {
        printf("%s: 0x%04x\n", out.symbols.entries[i].name,
               out.symbols.entries[i].address);
    }

    /* Cleanup */
    free(out.code);
    for (int i = 0; i < line_count; i++) {
        free((void *)lines[i]);
    }
    free(lines);

    return 0;
}
