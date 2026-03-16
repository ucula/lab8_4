#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/symbols.h"

int main() {
    SymbolTable table = {{}, 0};

    /* Test: Add single symbol */
    assert(symbols_add(&table, "start", 0x0000) == 0);
    assert(table.count == 1);
    assert(strcmp(table.entries[0].name, "start") == 0);
    assert(table.entries[0].address == 0x0000);

    /* Test: Find added symbol */
    assert(symbols_find(&table, "start") == 0x0000);

    /* Test: Add multiple symbols */
    assert(symbols_add(&table, "loop", 0x0010) == 0);
    assert(symbols_add(&table, "exit", 0x0020) == 0);
    assert(table.count == 3);

    /* Test: Find multiple symbols */
    assert(symbols_find(&table, "start") == 0x0000);
    assert(symbols_find(&table, "loop") == 0x0010);
    assert(symbols_find(&table, "exit") == 0x0020);

    /* Test: Find nonexistent symbol */
    assert(symbols_find(&table, "notfound") == -1);

    /* Test: Duplicate symbol rejection */
    assert(symbols_add(&table, "start", 0x0030) == -1);
    assert(table.count == 3); /* Count unchanged */

    /* Test: NULL input handling */
    assert(symbols_add(&table, NULL, 0x0000) == -1);
    assert(symbols_add(NULL, "test", 0x0000) == -1);
    assert(symbols_find(&table, NULL) == -1);
    assert(symbols_find(NULL, "test") == -1);

    /* Test: New symbol after duplicate attempt */
    assert(symbols_add(&table, "main", 0x0040) == 0);
    assert(table.count == 4);
    assert(symbols_find(&table, "main") == 0x0040);

    /* Test: Various addresses */
    assert(symbols_add(&table, "end", 0xFFFF) == 0);
    assert(symbols_find(&table, "end") == 0xFFFF);

    assert(symbols_add(&table, "neg", -1) == 0);
    assert(symbols_find(&table, "neg") == -1);

    /* Test: Large table (add many symbols) */
    SymbolTable large_table = {{}, 0};
    for (int i = 0; i < 100; i++) {
        char name[32];
        snprintf(name, sizeof(name), "sym_%d", i);
        assert(symbols_add(&large_table, name, i * 0x1000) == 0);
    }
    assert(large_table.count == 100);

    /* Verify all symbols in large table */
    for (int i = 0; i < 100; i++) {
        char name[32];
        snprintf(name, sizeof(name), "sym_%d", i);
        assert(symbols_find(&large_table, name) == i * 0x1000);
    }

    printf("All symbol table tests passed!\n");
    return 0;
}
