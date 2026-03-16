#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../src/instr_table.h"

int main() {
    const InstrEntry *entry;

    /* Test R-type instructions */
    entry = lookup_instruction("add");
    assert(entry != NULL);
    assert(strcmp(entry->name, "add") == 0);
    assert(entry->fmt == FMT_R);
    assert(entry->opcode == 0x33);
    assert(entry->funct3 == 0x0);
    assert(entry->funct7 == 0x00);

    entry = lookup_instruction("sub");
    assert(entry != NULL);
    assert(entry->funct7 == 0x20);

    entry = lookup_instruction("mul");
    assert(entry != NULL);
    assert(entry->funct7 == 0x01);

    /* Test I-type instructions */
    entry = lookup_instruction("addi");
    assert(entry != NULL);
    assert(entry->fmt == FMT_I);
    assert(entry->opcode == 0x13);

    entry = lookup_instruction("lw");
    assert(entry != NULL);
    assert(entry->fmt == FMT_I);
    assert(entry->opcode == 0x03);
    assert(entry->funct3 == 0x2);

    /* Test S-type instructions */
    entry = lookup_instruction("sw");
    assert(entry != NULL);
    assert(entry->fmt == FMT_S);
    assert(entry->opcode == 0x23);
    assert(entry->funct3 == 0x2);

    /* Test B-type instructions */
    entry = lookup_instruction("beq");
    assert(entry != NULL);
    assert(entry->fmt == FMT_B);
    assert(entry->opcode == 0x63);
    assert(entry->funct3 == 0x0);

    entry = lookup_instruction("bne");
    assert(entry != NULL);
    assert(entry->funct3 == 0x1);

    /* Test U-type instructions */
    entry = lookup_instruction("lui");
    assert(entry != NULL);
    assert(entry->fmt == FMT_U);
    assert(entry->opcode == 0x37);

    /* Test J-type instructions */
    entry = lookup_instruction("jal");
    assert(entry != NULL);
    assert(entry->fmt == FMT_J);
    assert(entry->opcode == 0x6f);

    /* Test invalid instruction */
    entry = lookup_instruction("invalid");
    assert(entry == NULL);

    entry = lookup_instruction(NULL);
    assert(entry == NULL);

    /* Verify table size */
    assert(instr_table_size > 0);

    printf("All instruction table tests passed!\n");
    return 0;
}
