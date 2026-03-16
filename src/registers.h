#ifndef REGISTERS_H
#define REGISTERS_H

/**
 * parse_register - Parse a RISC-V register name to its number
 * @name: Pointer to register name string (e.g., "x5")
 *
 * Returns register number (0-31) for valid names x0 to x31,
 * or -1 for invalid input.
 */
int parse_register(const char *name);

#endif
