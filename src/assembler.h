#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include "symbols.h"

#define MAX_INSTRUCTIONS 1024

/* Function to assemble a single instruction line
 * Returns the 32-bit instruction encoding or 0 on error
 */
typedef struct {
    unsigned int *code;              /* Array of encoded instructions */
    int count;                       /* Number of instructions */
    SymbolTable symbols;             /* Symbol table with labels */
    int error;                       /* Error flag */
    const char *error_msg;           /* Error message */
} AssemblyOutput;

/**
 * assemble - Assemble RISC-V assembly code
 * @lines: Array of assembly source lines
 * @line_count: Number of lines
 *
 * Returns AssemblyOutput with encoded instructions and symbol table.
 * Performs two passes:
 *   PASS 1: Parse labels and record in symbol table
 *   PASS 2: Parse instructions, resolve labels, and encode
 */
AssemblyOutput assemble(const char **lines, int line_count);

#endif
