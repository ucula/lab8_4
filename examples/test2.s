# Test Case 2: Intermediate Program with Loops and Array Processing
# Purpose: Exercise complex control flow, array operations, loop patterns, branching
# Using only registers x0, x18-x27

# Initialize registers
init:     addi x18, x0, 0      # x18 = 0 (sum)
          addi x19, x0, 0      # x19 = 0 (index)
          addi x20, x0, 100    # x20 = 100 (base array address)
          addi x21, x0, 5      # x21 = 5 (array size)

# Store array values [10, 20, 30, 40, 50]
store_init: addi x22, x0, 10   # x22 = 10
            sw x22, 0(x20)       # array[0] = 10
            addi x22, x0, 20
            sw x22, 4(x20)       # array[1] = 20
            addi x22, x0, 30
            sw x22, 8(x20)       # array[2] = 30
            addi x22, x0, 40
            sw x22, 12(x20)      # array[3] = 40
            addi x22, x0, 50
            sw x22, 16(x20)      # array[4] = 50

# Compute sum of array elements
loop:     bne x19, x21, continue_sum  # if x19 == x21, exit loop
          jal x0, compute_product

continue_sum:
          addi x23, x19, 0      # x23 = index
          slli x23, x23, 2       # x23 = index * 4 (byte offset)
          add x23, x20, x23      # x23 = base + offset
          lw x22, 0(x23)        # x22 = array[index]
          add x18, x18, x22      # sum += array[index]
          addi x19, x19, 1      # index++
          jal x0, loop        # Continue loop

# Calculate product of first two elements
compute_product:
          lw x24, 0(x20)        # x24 = array[0] = 10
          lw x25, 4(x20)        # x25 = array[1] = 20
          mul x26, x24, x25      # x26 = 10 * 20 = 200
          
          # Store results at different memory locations
          addi x27, x0, 200   # Result address
          sw x18, 0(x27)       # Memory[200] = sum
          sw x26, 4(x27)       # Memory[204] = product

# Test multiplication cases
mul_test: addi x21, x0, 5     # x21 = 5
          addi x22, x0, 4     # x22 = 4
          mul x23, x21, x22   # x23 = 20

# Test various branch conditions
branch_equal:
          addi x24, x0, 25
          addi x25, x0, 25
          beq x24, x25, equal_branch
          addi x26, x0, 1
          jal x0, branch_not_equal

equal_branch:
          addi x26, x0, 2

branch_not_equal:
          addi x27, x0, 10
          addi x21, x0, 20
          bne x27, x21, not_equal_branch
          addi x22, x0, 1
          jal x0, branch_less

not_equal_branch:
          addi x22, x0, 2

branch_less:
          addi x23, x0, 5
          addi x24, x0, 10
          blt x23, x24, less_branch
          addi x25, x0, 100
          jal x0, branch_bge

less_branch:
          addi x25, x0, 200

branch_bge:
          addi x26, x0, 50
          addi x27, x0, 30
          bge x26, x27, bge_branch
          addi x18, x0, 1
          jal x0, bitwise_ops

bge_branch:
          addi x18, x0, 2

# Bitwise operations with array values
bitwise_ops:
          lw x19, 0(x20)       # x19 = array[0] = 10
          lw x20, 4(x20)       # x20 = array[1] = 20
          
          and x21, x19, x20    # x21 = 10 & 20
          or x22, x19, x20     # x22 = 10 | 20
          xor x23, x19, x20    # x23 = 10 ^ 20
          
          # Shift operations on array
          slli x24, x19, 2      # x24 = 10 << 2 = 40
          srli x25, x20, 1      # x25 = 20 >> 1 = 10
          srai x26, x20, 1       # x26 = 20 >>> 1 = 10

# Final branch test
final_test:
          addi x27, x0, 0
          beq x21, x22, skip_final
          addi x27, x0, 1

skip_final:
          addi x18, x0, 999   # Final marker
          jal x0, program_end

program_end:
          addi x19, x0, 0     # Done
