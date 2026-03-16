CC=gcc
CFLAGS=-Wall -Wextra -Isrc

SRC=src/main.c src/assembler.c src/parser.c \
    src/registers.c src/instr_table.c \
    src/symbols.c src/encode.c

assembler:
	$(CC) $(CFLAGS) $(SRC) -o assembler

test_registers:
	$(CC) $(CFLAGS) tests/test_registers.c src/registers.c -o test_registers

test_parser:
	$(CC) $(CFLAGS) tests/test_parser.c src/parser.c -o test_parser

test_instr_table:
	$(CC) $(CFLAGS) tests/test_instr_table.c src/instr_table.c -o test_instr_table

test_symbols:
	$(CC) $(CFLAGS) tests/test_symbols.c src/symbols.c -o test_symbols

test_encode:
	$(CC) $(CFLAGS) tests/test_encode.c src/encode.c -o test_encode

test_assembler:
	$(CC) $(CFLAGS) tests/test_assembler.c src/assembler.c src/parser.c src/instr_table.c src/encode.c src/registers.c src/symbols.c -o test_assembler

test: test_registers test_parser test_instr_table test_symbols test_encode test_assembler
	@echo "Running register tests..." && ./test_registers
	@echo "Running parser tests..." && ./test_parser
	@echo "Running instruction table tests..." && ./test_instr_table
	@echo "Running symbol table tests..." && ./test_symbols
	@echo "Running encoder tests..." && ./test_encode
	@echo "Running assembler tests..." && ./test_assembler
	@echo "" && echo "✓ ALL UNIT TESTS PASSED"

# Run assembler on test files
test_final: assembler
	@echo "=== Test Case 1: Basic Program (25 lines) ===" && ./assembler examples/test1.s > examples/test1_output.txt 2>&1 && cat examples/test1_output.txt
	@echo "" && echo "=== Test Case 2: Intermediate Program (60 lines) ===" && ./assembler examples/test2.s > examples/test2_output.txt 2>&1 && cat examples/test2_output.txt
	@echo "" && echo "=== Test Case 3: Complex Program (130 lines) ===" && ./assembler examples/test3.s > examples/test3_output.txt 2>&1 && cat examples/test3_output.txt

clean:
	rm -f assembler test_registers test_parser test_instr_table test_symbols test_encode test_assembler examples/*_output.txt

.PHONY: assembler test test_final test_registers test_parser test_instr_table test_symbols test_encode test_assembler clean
