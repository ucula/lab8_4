#include <stdio.h>
#include <assert.h>
#include "../src/encode.h"

int main() {
    unsigned int instr;

    /* Test R-type: add x1, x2, x3 (opcode=0x33, funct7=0x00, funct3=0x0) */
    instr = encode_r(0x33, 1, 0x0, 2, 3, 0x00);
    assert(instr == 0x003100b3);

    /* Test R-type: sub x4, x5, x6 (funct7=0x20 for sub) */
    instr = encode_r(0x33, 4, 0x0, 5, 6, 0x20);
    assert(instr == 0x40628233);

    /* Test R-type: mul x7, x8, x9 (funct7=0x01 for mul) */
    instr = encode_r(0x33, 7, 0x0, 8, 9, 0x01);
    assert(instr == 0x029403b3);

    /* Test R-type: slt x10, x11, x12 (funct3=0x2 for slt) */
    instr = encode_r(0x33, 10, 0x2, 11, 12, 0x00);
    assert(instr == 0x00c5a533);

    /* Test I-type: addi x1, x2, 100 (opcode=0x13, funct3=0x0) */
    instr = encode_i(0x13, 1, 0x0, 2, 100);
    assert(instr == 0x06410093);

    /* Test I-type: lw x1, 0(x2) (opcode=0x03, funct3=0x2) */
    instr = encode_i(0x03, 1, 0x2, 2, 0);
    assert(instr == 0x00012083);

    /* Test I-type: lw x10, 8(x11) */
    instr = encode_i(0x03, 10, 0x2, 11, 8);
    assert(instr == 0x0085a503);

    /* Test I-type: addi with negative immediate */
    instr = encode_i(0x13, 1, 0x0, 1, -1);
    assert(instr == 0xfff08093);

    /* Test S-type: sw x1, 0(x2) (opcode=0x23, funct3=0x2) */
    instr = encode_s(0x23, 0x2, 2, 1, 0);
    assert(instr == 0x00112023);

    /* Test S-type: sw x3, 4(x4) */
    instr = encode_s(0x23, 0x2, 4, 3, 4);
    assert(instr == 0x00322223);

    /* Test S-type: sw x5, 100(x6) */
    instr = encode_s(0x23, 0x2, 6, 5, 100);
    assert(instr == 0x06532223);

    /* Test S-type: sh x1, 2(x2) (funct3=0x1 for sh) */
    instr = encode_s(0x23, 0x1, 2, 1, 2);
    assert(instr == 0x00111123);

    /* Test B-type: beq x1, x2, 8 (opcode=0x63, funct3=0x0) */
    instr = encode_b(0x63, 0x0, 1, 2, 8);
    assert(instr == 0x00208463);

    /* Test B-type: bne x3, x4, -4 (funct3=0x1) */
    instr = encode_b(0x63, 0x1, 3, 4, -4);
    assert(instr == 0xfe419ee3);

    /* Test B-type: blt x5, x6, 16 (funct3=0x4) */
    instr = encode_b(0x63, 0x4, 5, 6, 16);
    assert(instr == 0x0062c863);

    /* Test J-type: jal x1, 100 (opcode=0x6f) */
    instr = encode_j(0x6f, 1, 100);
    assert(instr == 0x064000ef);

    /* Test J-type: jal x10, -8 */
    instr = encode_j(0x6f, 10, -8);
    assert(instr == 0xff9ff56f);

    /* Test J-type: jal x0, 0 (NOP equivalent) */
    instr = encode_j(0x6f, 0, 0);
    assert(instr == 0x0000006f);

    /* Test field boundaries */
    /* R-type with all fields at max */
    instr = encode_r(0x33, 31, 7, 31, 31, 127);
    assert((instr & 0x7F) == 0x33);         /* opcode */
    assert(((instr >> 7) & 0x1F) == 31);    /* rd */
    assert(((instr >> 12) & 0x7) == 7);     /* funct3 */
    assert(((instr >> 15) & 0x1F) == 31);   /* rs1 */
    assert(((instr >> 20) & 0x1F) == 31);   /* rs2 */
    assert(((instr >> 25) & 0x7F) == 127);  /* funct7 */

    /* I-type with large positive immediate */
    instr = encode_i(0x13, 1, 0, 1, 2047);
    assert(((instr >> 20) & 0xFFF) == 2047);  /* imm */

    printf("All instruction encoding tests passed!\n");
    return 0;
}
