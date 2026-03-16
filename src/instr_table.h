#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

/* Instruction format types */
typedef enum {
    FMT_R = 0,  /* Register-Register */
    FMT_I = 1,  /* Immediate */
    FMT_S = 2,  /* Store */
    FMT_B = 3,  /* Branch */
    FMT_U = 4,  /* Upper Immediate */
    FMT_J = 5   /* Jump */
} InstrFormat;

/* Instruction metadata */
typedef struct {
    const char *name;    /* Mnemonic */
    InstrFormat fmt;     /* Format type */
    int opcode;          /* Primary opcode */
    int funct3;          /* funct3 field (I/S/B types) */
    int funct7;          /* funct7 field (R types) */
} InstrEntry;

/**
 * lookup_instruction - Look up instruction metadata by mnemonic
 * @mnemonic: Instruction name (e.g., "add")
 *
 * Returns pointer to InstrEntry or NULL if not found.
 */
const InstrEntry *lookup_instruction(const char *mnemonic);

/* Instruction table array */
extern const InstrEntry instr_table[];
extern const int instr_table_size;

#endif
