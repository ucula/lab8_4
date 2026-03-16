# Test Case 1: Comprehensive Arithmetic, Memory, and Control Flow
# Purpose: Test all R-type, I-type, S-type, B-type, J-type variations
# Using only registers x0, x18-x27

# Initialize registers for testing
main:    addi x18, x0, 100     # x18 = 100
         addi x19, x0, 50      # x19 = 50
         addi x20, x0, 25      # x20 = 25

# R-type: Add, subtract, multiply
         add x21, x18, x19       # x21 = 150
         sub x22, x18, x19       # x22 = 50
         mul x23, x21, x22       # x23 = 7500
         add x24, x20, x19       # x24 = 75
         sub x25, x18, x20       # x25 = 75

# Store results in memory at different offsets
         sw x21, 0(x0)         # Memory[0] = 150
         sw x22, 4(x0)         # Memory[4] = 50
         sw x23, 8(x0)         # Memory[8] = 7500
         sw x24, 12(x0)        # Memory[12] = 75
         sw x25, 16(x0)        # Memory[16] = 75

# Load from memory with different offsets
         lw x26, 0(x0)        # x26 = 150
         lw x27, 4(x0)        # x27 = 50

# Bitwise AND operations
         and x21, x26, x27    # x21 = 150 & 50
         
# Bitwise OR operations
         or x22, x26, x27     # x22 = 150 | 50

# Bitwise XOR operations  
         xor x23, x26, x27    # x23 = 150 ^ 50

# Shift left operations with different amounts
         slli x24, x18, 1       # x24 = 100 << 1
         slli x25, x18, 2       # x25 = 100 << 2
         slli x26, x18, 3       # x26 = 100 << 3
         slli x27, x19, 2       # x27 = 50 << 2

# Shift right logical operations
         srli x21, x18, 1       # x21 = 100 >> 1
         srli x22, x18, 2       # x22 = 100 >> 2

# Shift right arithmetic operations
         srai x23, x18, 1       # x23 = 100 >>> 1
         srai x24, x19, 1       # x24 = 50 >>> 1

# Immediate operations
         addi x25, x18, -10    # x25 = 90
         addi x26, x19, 25     # x26 = 75

# Conditional branching - equal comparison
         beq x21, x26, branch1 # x21 == x26, should branch
         addi x22, x22, 10      # Skip this if branch taken

branch1: addi x23, x23, 1       # x23 += 1

# Conditional branching - not equal
         bne x24, x25, skip1    # x24 == x25, should NOT branch
         addi x24, x24, 100     # Should execute

skip1:   addi x27, x27, 1     # x27 += 1

# Less than branching
         blt x19, x18, less1    # 50 < 100, should branch
         addi x26, x26, 5     # Skip if branch

less1:   addi x21, x21, 1     # x21 += 1

# Greater or equal branching
         bge x18, x19, geq1     # 100 >= 50, should branch
         addi x22, x22, 1     # Skip if branch

geq1:    addi x23, x23, 1     # x23 += 1

# Jump operations
         jal x0, end_test     # Unconditional jump
         addi x24, x24, 100   # Should be skipped

end_test: addi x25, x0, 0     # Program end marker
