#ifndef SYMBOLS_H
#define SYMBOLS_H

#define MAX_SYMBOLS 256
#define MAX_SYMBOL_LEN 64

/* Symbol entry */
typedef struct {
    char name[MAX_SYMBOL_LEN];
    int address;
} Symbol;

/* Symbol table */
typedef struct {
    Symbol entries[MAX_SYMBOLS];
    int count;
} SymbolTable;

/**
 * symbols_add - Add a symbol to the table
 * @table: Pointer to symbol table
 * @name: Symbol name
 * @address: Memory address
 *
 * Returns 0 on success, -1 if table is full or duplicate symbol.
 */
int symbols_add(SymbolTable *table, const char *name, int address);

/**
 * symbols_find - Find a symbol by name
 * @table: Pointer to symbol table
 * @name: Symbol name to search for
 *
 * Returns address if found, -1 if not found.
 */
int symbols_find(const SymbolTable *table, const char *name);

#endif
