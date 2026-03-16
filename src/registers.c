#include <stdlib.h>
#include <string.h>

int parse_register(const char *name) {
    if (!name || name[0] != 'x') {
        return -1;
    }

    char *endptr;
    long num = strtol(name + 1, &endptr, 10);

    /* Validate: must be digits only, no extra characters */
    if (*endptr != '\0' || endptr == name + 1) {
        return -1;
    }

    /* Validate: must be in range 0-31 */
    if (num < 0 || num > 31) {
        return -1;
    }

    return (int)num;
}
