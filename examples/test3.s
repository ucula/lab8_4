# Test Case 3: Comprehensive Complex Program with Functions, Loops, Bit Operations
# Purpose: Exercise full RISC-V ISA with function calls, nested loops
# Using only registers x0, x18-x27

# Main entry point
main:      jal x0, initialize  # Call initialize

# Prepare for main processing loop
           addi x18, x0, 0     # x18 = main counter

# Outer loop for processing
outer_main_loop:
           addi x19, x0, 3     # x19 = 3 (outer loop count)
           bne x18, x19, main_process
           jal x0, compute_stats

main_process:
           jal x0, inner_routine  # Call inner routine
           addi x18, x18, 1    # Increment counter
           jal x0, outer_main_loop

# Initialize memory with pattern values
initialize:
           addi x20, x0, 0      # x20 = 0 (memory pointer)
           addi x21, x0, 10     # x21 = 10 (initial value)
           addi x22, x0, 5      # x22 = 5 (loop count)

init_loop: bne x20, x22, init_continue
           jal x0, inner_routine

init_continue:
           slli x23, x20, 2       # x23 = offset (x20 * 4)
           add x23, x23, x0      # x23 = address
           sw x21, 0(x23)        # Store value at address
           
           # Calculate next value
           mul x24, x20, x21     # x24 = index * value
           add x21, x21, x24     # x21 = value + (index * value)
           addi x20, x20, 1      # Increment pointer
           jal x0, init_loop

# Inner routine for value processing with nested operations
inner_routine:
           addi x25, x0, 0     # x25 = local sum
           addi x26, x0, -1    # x26 = index (start at -1)
           addi x27, x0, 1     # x27 = product accumulator

inner_loop: addi x18, x26, 1   # x18 = index + 1
            addi x19, x0, 5     # x19 = 5 (limit)
            bne x18, x19, inner_body
            jal x0, continue_main

inner_body:
           # Load array value
           addi x26, x26, 1    # Increment index
           slli x20, x26, 2     # x20 = offset
           lw x21, 0(x20)      # x21 = load value
           
           # Add to sum
           add x25, x25, x21   # sum += value
           
           # Multiply for product
           mul x27, x27, x21   # product *= value
           
           # Check conditional: if value > 30
           addi x22, x0, 30
           blt x22, x21, process_large
           jal x0, check_small

process_large:
           # Value > 30: multiply by 2
           add x21, x21, x21   # x21 *= 2
           sw x21, 400(x0)     # Store processed value
           jal x0, store_local

check_small:
           # Value <= 30: store as-is
           bge x21, x0, store_local
           jal x0, inner_loop

store_local:
           addi x25, x25, 1    # Increment sum slightly
           jal x0, inner_loop

continue_main:
           jal x0, x0          # Return placeholder

# Compute statistics: sum, product, min, max, bitwise
compute_stats:
           addi x18, x0, 0     # x18 = sum accumulator
           addi x19, x0, 1     # x19 = product accumulator
           addi x20, x0, 0     # x20 = counter
           addi x21, x0, 0     # x21 = min value
           addi x22, x0, 0     # x22 = max value

stat_loop: addi x23, x0, 5     # x23 = 5 (array size)
           bne x20, x23, stat_body
           jal x0, bitwise_section

stat_body:
           # Calculate offset and load
           slli x24, x20, 2      # x24 = offset
           lw x25, 0(x24)      # x25 = array value
           
           # Add to sum
           add x18, x18, x25   # sum += value
           
           # Multiply for product
           mul x19, x19, x25   # product *= value
           
           # Min/Max tracking
           beq x20, x0, init_min_max
           blt x25, x21, update_min_val
           jal x0, check_max

init_min_max:
           addi x21, x25, 0     # x21 = x25 (initialize min)
           addi x22, x25, 0     # x22 = x25 (initialize max)
           jal x0, increment_stat

update_min_val:
           addi x21, x25, 0     # x21 = new min

check_max:
           blt x22, x25, update_max_val
           jal x0, increment_stat

update_max_val:
           addi x22, x25, 0     # x22 = new max

increment_stat:
           addi x20, x20, 1      # Increment counter
           jal x0, stat_loop

# Bitwise operations with test values
bitwise_section:
           addi x23, x0, 170   # x23 = 10101010 (binary)
           addi x24, x0, 85    # x24 = 01010101 (binary)
           addi x25, x0, 255   # x25 = 11111111 (binary)
           addi x26, x0, 15    # x26 = 00001111 (binary)
           
           # AND operations
           and x27, x23, x24   # x27 = 10101010 & 01010101 = 0
           
           # OR operations
           or x18, x23, x24    # x18 = 10101010 | 01010101 = 255
           
           # XOR operations
           xor x19, x23, x24   # x19 = 10101010 ^ 01010101 = 255
           
           # Shift operations on various values
           slli x20, x23, 1     # x20 = 170 << 1 = 340
           srli x21, x23, 1     # x21 = 170 >> 1 = 85
           srai x22, x23, 1     # x22 = 170 >>> 1 = 85

# Advanced arithmetic operations
advanced_math:
           addi x23, x0, 100
           addi x24, x0, 7
           addi x25, x0, 3
           
           mul x26, x23, x24   # x26 = 700
           mul x27, x24, x25   # x27 = 21
           add x18, x26, x27   # x18 = 721
           sub x19, x26, x27   # x19 = 679
           
           # Conditional execution patterns
           blt x24, x25, skip_math
           addi x20, x23, 10   # x20 = 110
           jal x0, final_store

skip_math:
           addi x20, x23, 20   # x20 = 120
           
# Store all computed results to memory
final_store:
           addi x21, x0, 300    # Base result address
           sw x18, 0(x21)       # Store sum
           sw x19, 4(x21)       # Store product
           sw x20, 8(x21)        # Store result
           sw x27, 12(x21)      # Store value
           
           jal x0, program_end

program_end:
           addi x0, x0, 0      # No-op terminator
