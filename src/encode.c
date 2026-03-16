#include "encode.h"

/* Helper macros for field insertion */
#define SET_FIELD(instr, value, shift, mask) \
    ((instr) | (((value) & (mask)) << (shift)))

unsigned int encode_r(unsigned int opcode, unsigned int rd, unsigned int funct3,
                      unsigned int rs1, unsigned int rs2, unsigned int funct7) {
    unsigned int instr = 0;

    instr = SET_FIELD(instr, opcode, 0, 0x7F);      /* opcode[6:0] */
    instr = SET_FIELD(instr, rd, 7, 0x1F);          /* rd[4:0] */
    instr = SET_FIELD(instr, funct3, 12, 0x7);      /* funct3[2:0] */
    instr = SET_FIELD(instr, rs1, 15, 0x1F);        /* rs1[4:0] */
    instr = SET_FIELD(instr, rs2, 20, 0x1F);        /* rs2[4:0] */
    instr = SET_FIELD(instr, funct7, 25, 0x7F);     /* funct7[6:0] */

    return instr;
}

unsigned int encode_i(unsigned int opcode, unsigned int rd, unsigned int funct3,
                      unsigned int rs1, int imm) {
    unsigned int instr = 0;

    instr = SET_FIELD(instr, opcode, 0, 0x7F);      /* opcode[6:0] */
    instr = SET_FIELD(instr, rd, 7, 0x1F);          /* rd[4:0] */
    instr = SET_FIELD(instr, funct3, 12, 0x7);      /* funct3[2:0] */
    instr = SET_FIELD(instr, rs1, 15, 0x1F);        /* rs1[4:0] */
    instr = SET_FIELD(instr, imm, 20, 0xFFF);       /* imm[11:0] */

    return instr;
}

unsigned int encode_s(unsigned int opcode, unsigned int funct3,
                      unsigned int rs1, unsigned int rs2, int imm) {
    unsigned int instr = 0;

    /* Split immediate: imm[4:0] at bits [11:7], imm[11:5] at bits [31:25] */
    unsigned int imm_lo = imm & 0x1F;
    unsigned int imm_hi = (imm >> 5) & 0x7F;

    instr = SET_FIELD(instr, opcode, 0, 0x7F);      /* opcode[6:0] */
    instr = SET_FIELD(instr, imm_lo, 7, 0x1F);      /* imm[4:0] */
    instr = SET_FIELD(instr, funct3, 12, 0x7);      /* funct3[2:0] */
    instr = SET_FIELD(instr, rs1, 15, 0x1F);        /* rs1[4:0] */
    instr = SET_FIELD(instr, rs2, 20, 0x1F);        /* rs2[4:0] */
    instr = SET_FIELD(instr, imm_hi, 25, 0x7F);     /* imm[11:5] */

    return instr;
}

unsigned int encode_b(unsigned int opcode, unsigned int funct3,
                      unsigned int rs1, unsigned int rs2, int imm) {
    unsigned int instr = 0;

    /* Split immediate: imm[11] at bit 7, imm[4:1] at bits [11:8],
       imm[10:5] at bits [30:25], imm[12] at bit 31 */
    unsigned int imm_11 = (imm >> 11) & 0x1;
    unsigned int imm_4_1 = (imm >> 1) & 0xF;
    unsigned int imm_10_5 = (imm >> 5) & 0x3F;
    unsigned int imm_12 = (imm >> 12) & 0x1;

    instr = SET_FIELD(instr, opcode, 0, 0x7F);      /* opcode[6:0] */
    instr = SET_FIELD(instr, imm_11, 7, 0x1);       /* imm[11] */
    instr = SET_FIELD(instr, imm_4_1, 8, 0xF);      /* imm[4:1] */
    instr = SET_FIELD(instr, funct3, 12, 0x7);      /* funct3[2:0] */
    instr = SET_FIELD(instr, rs1, 15, 0x1F);        /* rs1[4:0] */
    instr = SET_FIELD(instr, rs2, 20, 0x1F);        /* rs2[4:0] */
    instr = SET_FIELD(instr, imm_10_5, 25, 0x3F);   /* imm[10:5] */
    instr = SET_FIELD(instr, imm_12, 31, 0x1);      /* imm[12] */

    return instr;
}

unsigned int encode_j(unsigned int opcode, unsigned int rd, int imm) {
    unsigned int instr = 0;

    /* Split immediate: imm[20] at bit 31, imm[10:1] at bits [30:21],
       imm[11] at bit 20, imm[19:12] at bits [19:12] */
    unsigned int imm_20 = (imm >> 20) & 0x1;
    unsigned int imm_10_1 = (imm >> 1) & 0x3FF;
    unsigned int imm_11 = (imm >> 11) & 0x1;
    unsigned int imm_19_12 = (imm >> 12) & 0xFF;

    instr = SET_FIELD(instr, opcode, 0, 0x7F);      /* opcode[6:0] */
    instr = SET_FIELD(instr, rd, 7, 0x1F);          /* rd[4:0] */
    instr = SET_FIELD(instr, imm_19_12, 12, 0xFF);  /* imm[19:12] */
    instr = SET_FIELD(instr, imm_11, 20, 0x1);      /* imm[11] */
    instr = SET_FIELD(instr, imm_10_1, 21, 0x3FF);  /* imm[10:1] */
    instr = SET_FIELD(instr, imm_20, 31, 0x1);      /* imm[20] */

    return instr;
}
