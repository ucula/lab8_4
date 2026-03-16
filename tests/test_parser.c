#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/parser.h"

int main() {
    ParsedLine p;

    /* Test: basic instruction with operands */
    p = parse_line("add x1, x2, x3");
    assert(p.valid == 1);
    assert(strcmp(p.label, "") == 0);
    assert(strcmp(p.mnemonic, "add") == 0);
    assert(strcmp(p.operands, "x1, x2, x3") == 0);

    /* Test: instruction with label */
    p = parse_line("loop: addi x5, x5, 1");
    assert(p.valid == 1);
    assert(strcmp(p.label, "loop") == 0);
    assert(strcmp(p.mnemonic, "addi") == 0);
    assert(strcmp(p.operands, "x5, x5, 1") == 0);

    /* Test: mnemonic only */
    p = parse_line("nop");
    assert(p.valid == 1);
    assert(strcmp(p.label, "") == 0);
    assert(strcmp(p.mnemonic, "nop") == 0);
    assert(strcmp(p.operands, "") == 0);

    /* Test: label only */
    p = parse_line("start:");
    assert(p.valid == 1);
    assert(strcmp(p.label, "start") == 0);
    assert(strcmp(p.mnemonic, "") == 0);

    /* Test: instruction with comment */
    p = parse_line("add x1, x2, x3 # addition");
    assert(p.valid == 1);
    assert(strcmp(p.mnemonic, "add") == 0);
    assert(strcmp(p.operands, "x1, x2, x3") == 0);

    /* Test: label, instruction, comment */
    p = parse_line("loop: beq x1, x2, done # branch if equal");
    assert(p.valid == 1);
    assert(strcmp(p.label, "loop") == 0);
    assert(strcmp(p.mnemonic, "beq") == 0);
    assert(strcmp(p.operands, "x1, x2, done") == 0);

    /* Test: instruction with extra whitespace */
    p = parse_line("  mul   x3,   x4,   x5  ");
    assert(p.valid == 1);
    assert(strcmp(p.mnemonic, "mul") == 0);
    assert(strcmp(p.operands, "x3,   x4,   x5") == 0);

    /* Test: empty line */
    p = parse_line("");
    assert(p.valid == 0);

    /* Test: comment only line */
    p = parse_line("# just a comment");
    assert(p.valid == 0);

    /* Test: NULL input */
    p = parse_line(NULL);
    assert(p.valid == 0);

    /* Test: label with instruction and operands */
    p = parse_line("main: lw x10, 0(x11)");
    assert(p.valid == 1);
    assert(strcmp(p.label, "main") == 0);
    assert(strcmp(p.mnemonic, "lw") == 0);
    assert(strcmp(p.operands, "x10, 0(x11)") == 0);

    printf("All parser tests passed!\n");
    return 0;
}
