#include "assembler.h"
#include "parser.h"
#include "instr_table.h"
#include "encode.h"
#include "registers.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

/* Helper: parse operand (register or immediate) */
static int parse_operand(const char *op, int *out_reg, int *out_imm) {
    /* Try to parse as register */
    if (op[0] == 'x' && isdigit((unsigned char)op[1])) {
        *out_reg = parse_register(op);
        return (*out_reg >= 0) ? 1 : -1;  /* 1 = register */
    }

    /* Try to parse as immediate */
    char *endptr;
    int value = (int)strtol(op, &endptr, 0);
    if (*endptr == '\0') {
        *out_imm = value;
        return 0;  /* 0 = immediate */
    }

    return -1;  /* Invalid */
}

/* Helper: parse comma-separated operands */
static int parse_operands(const char *ops_str, int *operands, int max_count) {
    if (!ops_str || ops_str[0] == '\0') {
        return 0;
    }

    char *copy = malloc(strlen(ops_str) + 1);
    strcpy(copy, ops_str);

    int count = 0;
    char *tok = strtok(copy, ",");
    while (tok && count < max_count) {
        /* Skip leading whitespace */
        while (*tok && isspace((unsigned char)*tok)) tok++;
        /* Skip trailing whitespace */
        int len = strlen(tok);
        while (len > 0 && isspace((unsigned char)tok[len - 1])) {
            tok[--len] = '\0';
        }

        int reg = 0, imm = 0;
        int result = parse_operand(tok, &reg, &imm);
        if (result < 0) {
            free(copy);
            return -1;
        }

        operands[count++] = (result == 1) ? reg : imm;
        tok = strtok(NULL, ",");
    }

    free(copy);
    return count;
}

/* Encode a single instruction */
static unsigned int encode_instruction(const ParsedLine *p, int pc,
                                       const SymbolTable *symbols) {
    if (!p->valid || p->mnemonic[0] == '\0') {
        return 0;
    }

    const InstrEntry *entry = lookup_instruction(p->mnemonic);
    if (!entry) {
        return 0;
    }

    int operands[4] = {0};
    int op_count = parse_operands(p->operands, operands, 4);
    if (op_count < 0) {
        return 0;
    }

    /* Encode based on format */
    switch (entry->fmt) {
    case FMT_R: {
        /* R-type: rd, rs1, rs2 */
        if (op_count < 3) return 0;
        return encode_r(entry->opcode, operands[0], entry->funct3,
                       operands[1], operands[2], entry->funct7);
    }
    case FMT_I: {
        /* I-type: rd, rs1, imm */
        if (op_count < 3) return 0;
        return encode_i(entry->opcode, operands[0], entry->funct3,
                       operands[1], operands[2]);
    }
    case FMT_S: {
        /* S-type: rs2, imm(rs1) -> parse as rs2, imm, rs1 */
        if (op_count < 3) return 0;
        return encode_s(entry->opcode, entry->funct3,
                       operands[2], operands[0], operands[1]);
    }
    case FMT_B: {
        /* B-type: rs1, rs2, label/imm */
        if (op_count < 3) return 0;
        int offset = operands[2];
        /* If operand is a label, look it up */
        if (operands[2] < 0 && symbols) {
            const char *label = p->operands;
            char *last_comma = strrchr(label, ',');
            if (last_comma) {
                label = last_comma + 1;
                while (*label && isspace((unsigned char)*label)) label++;
                int label_addr = symbols_find(symbols, label);
                if (label_addr >= 0) {
                    offset = label_addr - pc;
                }
            }
        }
        return encode_b(entry->opcode, entry->funct3,
                       operands[0], operands[1], offset);
    }
    case FMT_U: {
        /* U-type: rd, imm */
        if (op_count < 2) return 0;
        return encode_r(entry->opcode, operands[0], 0,
                       0, 0, (operands[1] >> 12) & 0xFFFFF);
    }
    case FMT_J: {
        /* J-type: rd, label/imm */
        if (op_count < 2) return 0;
        int offset = operands[1];
        /* If operand is a label, look it up */
        if (operands[1] < 0 && symbols) {
            const char *label = p->operands;
            char *space = strchr(label, ' ');
            if (space) {
                label = space + 1;
                while (*label && isspace((unsigned char)*label)) label++;
                int label_addr = symbols_find(symbols, label);
                if (label_addr >= 0) {
                    offset = label_addr - pc;
                }
            }
        }
        return encode_j(entry->opcode, operands[0], offset);
    }
    default:
        return 0;
    }
}

AssemblyOutput assemble(const char **lines, int line_count) {
    AssemblyOutput output = {{}, 0, {}, 0, NULL};
    output.code = malloc(MAX_INSTRUCTIONS * sizeof(unsigned int));

    /* PASS 1: Record labels */
    int pc = 0;
    for (int i = 0; i < line_count; i++) {
        ParsedLine p = parse_line(lines[i]);
        if (!p.valid) continue;

        if (p.label[0] != '\0') {
            if (symbols_add(&output.symbols, p.label, pc) != 0) {
                output.error = 1;
                output.error_msg = "Duplicate label";
                return output;
            }
        }

        if (p.mnemonic[0] != '\0') {
            pc += 4;  /* Each instruction is 4 bytes */
        }
    }

    /* PASS 2: Encode instructions */
    pc = 0;
    for (int i = 0; i < line_count; i++) {
        ParsedLine p = parse_line(lines[i]);
        if (!p.valid) continue;

        if (p.mnemonic[0] != '\0') {
            unsigned int instr = encode_instruction(&p, pc, &output.symbols);
            output.code[output.count++] = instr;
            pc += 4;

            if (output.count >= MAX_INSTRUCTIONS) {
                output.error = 1;
                output.error_msg = "Too many instructions";
                return output;
            }
        }
    }

    return output;
}
