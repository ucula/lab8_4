#ifndef ENCODE_H
#define ENCODE_H

/* Instruction encoding functions */

/**
 * encode_r - Encode R-type instruction
 * Format: funct7[6:0] rs2[4:0] rs1[4:0] funct3[2:0] rd[4:0] opcode[6:0]
 */
unsigned int encode_r(unsigned int opcode, unsigned int rd, unsigned int funct3,
                      unsigned int rs1, unsigned int rs2, unsigned int funct7);

/**
 * encode_i - Encode I-type instruction
 * Format: imm[11:0] rs1[4:0] funct3[2:0] rd[4:0] opcode[6:0]
 */
unsigned int encode_i(unsigned int opcode, unsigned int rd, unsigned int funct3,
                      unsigned int rs1, int imm);

/**
 * encode_s - Encode S-type instruction
 * Format: imm[11:5] rs2[4:0] rs1[4:0] funct3[2:0] imm[4:0] opcode[6:0]
 */
unsigned int encode_s(unsigned int opcode, unsigned int funct3,
                      unsigned int rs1, unsigned int rs2, int imm);

/**
 * encode_b - Encode B-type instruction
 * Format: imm[12] imm[10:5] rs2[4:0] rs1[4:0] funct3[2:0] imm[4:1] imm[11] opcode[6:0]
 */
unsigned int encode_b(unsigned int opcode, unsigned int funct3,
                      unsigned int rs1, unsigned int rs2, int imm);

/**
 * encode_j - Encode J-type instruction
 * Format: imm[20] imm[10:1] imm[11] imm[19:12] rd[4:0] opcode[6:0]
 */
unsigned int encode_j(unsigned int opcode, unsigned int rd, int imm);

#endif
