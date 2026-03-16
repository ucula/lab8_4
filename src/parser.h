#ifndef PARSER_H
#define PARSER_H

#define MAX_LABEL_LEN 64
#define MAX_MNEMONIC_LEN 32
#define MAX_OPERANDS_LEN 256

typedef struct {
    char label[MAX_LABEL_LEN];      /* NULL if no label */
    char mnemonic[MAX_MNEMONIC_LEN]; /* instruction name */
    char operands[MAX_OPERANDS_LEN]; /* raw operand string */
    int valid;                       /* 1 if successfully parsed */
} ParsedLine;

/**
 * parse_line - Parse an assembly instruction line
 * @line: Input assembly line (e.g., "loop: add x1, x2, x3")
 *
 * Extracts label (optional), mnemonic, and operands.
 * Returns ParsedLine structure with parsed components.
 */
ParsedLine parse_line(const char *line);

#endif
