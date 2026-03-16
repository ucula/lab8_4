#include "symbols.h"
#include <string.h>

int symbols_add(SymbolTable *table, const char *name, int address) {
    if (!table || !name) {
        return -1;
    }

    /* Check for duplicate */
    if (symbols_find(table, name) != -1) {
        return -1;
    }

    /* Check if table is full */
    if (table->count >= MAX_SYMBOLS) {
        return -1;
    }

    /* Check name length */
    if (strlen(name) >= MAX_SYMBOL_LEN) {
        return -1;
    }

    /* Add new symbol */
    strcpy(table->entries[table->count].name, name);
    table->entries[table->count].address = address;
    table->count++;

    return 0;
}

int symbols_find(const SymbolTable *table, const char *name) {
    if (!table || !name) {
        return -1;
    }

    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->entries[i].name, name) == 0) {
            return table->entries[i].address;
        }
    }

    return -1;
}
