#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "../src/assembler.h"

int main() {
    /* Test 1: Simple instruction without labels */
    {
        const char *lines[] = {"add x1, x2, x3"};
        AssemblyOutput out = assemble(lines, 1);
        assert(out.count == 1);
        assert(out.error == 0);
        assert(out.code[0] != 0);  /* Should produce non-zero instruction */
        free(out.code);
    }

    /* Test 2: Multiple instructions */
    {
        const char *lines[] = {
            "addi x1, x0, 10",
            "add x2, x1, x1",
            "sub x3, x2, x1"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 3);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 3: Label recording in PASS 1 */
    {
        const char *lines[] = {
            "start: addi x1, x0, 0",
            "add x2, x1, x1",
            "loop: addi x1, x1, 1"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 3);
        assert(out.symbols.count == 2);
        assert(symbols_find(&out.symbols, "start") == 0);
        assert(symbols_find(&out.symbols, "loop") == 8);
        free(out.code);
    }

    /* Test 4: Labels only (no instructions) */
    {
        const char *lines[] = {
            "start:",
            "add x1, x2, x3",
            "end:"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 1);  /* Only one instruction */
        assert(out.symbols.count == 2);
        assert(symbols_find(&out.symbols, "start") == 0);
        assert(symbols_find(&out.symbols, "end") == 4);
        free(out.code);
    }

    /* Test 5: Comments and blank lines */
    {
        const char *lines[] = {
            "# This is a comment",
            "addi x1, x0, 5",
            "",
            "add x2, x1, x1  # inline comment"
        };
        AssemblyOutput out = assemble(lines, 4);
        assert(out.count == 2);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 6: I-type instructions (load/immediate) */
    {
        const char *lines[] = {
            "addi x5, x5, 1",
            "lw x10, 0(x11)",
            "lh x12, 2(x13)"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 3);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 7: S-type instructions (store) */
    {
        const char *lines[] = {
            "sw x1, 0(x2)",
            "sh x3, 4(x4)",
            "sb x5, 8(x6)"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 3);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 8: B-type instructions (branch) */
    {
        const char *lines[] = {
            "beq x1, x2, 8",
            "bne x3, x4, -4",
            "blt x5, x6, 16"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 3);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 9: J-type instructions (jump) */
    {
        const char *lines[] = {
            "jal x1, 100",
            "jal x10, -8"
        };
        AssemblyOutput out = assemble(lines, 2);
        assert(out.count == 2);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 10: U-type instructions */
    {
        const char *lines[] = {
            "lui x1, 0x12345",
            "auipc x2, 0x67890"
        };
        AssemblyOutput out = assemble(lines, 2);
        assert(out.count == 2);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 11: Negative immediates */
    {
        const char *lines[] = {
            "addi x1, x1, -1",
            "addi x2, x2, -100"
        };
        AssemblyOutput out = assemble(lines, 2);
        assert(out.count == 2);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 12: Full program with labels and various instruction types */
    {
        const char *lines[] = {
            "main: addi x1, x0, 10",
            "addi x2, x0, 20",
            "add x3, x1, x2",
            "loop: addi x1, x1, -1",
            "bne x1, x0, -4",
            "jal x0, 0"
        };
        AssemblyOutput out = assemble(lines, 6);
        assert(out.count == 6);
        assert(out.symbols.count == 2);
        assert(symbols_find(&out.symbols, "main") == 0);
        assert(symbols_find(&out.symbols, "loop") == 12);
        free(out.code);
    }

    /* Test 13: Duplicate label detection */
    {
        const char *lines[] = {
            "start: addi x1, x0, 0",
            "start: add x2, x1, x1"  /* Duplicate */
        };
        AssemblyOutput out = assemble(lines, 2);
        assert(out.error == 1);  /* Should fail */
        free(out.code);
    }

    /* Test 14: Empty program */
    {
        const char *lines[] = {};
        AssemblyOutput out = assemble(lines, 0);
        assert(out.count == 0);
        assert(out.error == 0);
        free(out.code);
    }

    /* Test 15: Program with only comments and blank lines */
    {
        const char *lines[] = {
            "# Comment 1",
            "",
            "# Comment 2"
        };
        AssemblyOutput out = assemble(lines, 3);
        assert(out.count == 0);
        assert(out.error == 0);
        free(out.code);
    }

    printf("All assembler tests passed!\n");
    return 0;
}
