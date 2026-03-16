#include <stdio.h>
#include <assert.h>
#include "../src/registers.h"

int main() {
    /* Test valid register names */
    assert(parse_register("x0") == 0);
    assert(parse_register("x5") == 5);
    assert(parse_register("x10") == 10);
    assert(parse_register("x31") == 31);
    
    /* Test boundary cases */
    assert(parse_register("x1") == 1);
    assert(parse_register("x30") == 30);
    
    /* Test invalid inputs */
    assert(parse_register("x32") == -1);      /* Out of range */
    assert(parse_register("x-1") == -1);      /* Negative */
    assert(parse_register("x256") == -1);     /* Out of range */
    assert(parse_register("y5") == -1);       /* Wrong prefix */
    assert(parse_register("5") == -1);        /* Missing 'x' */
    assert(parse_register("x") == -1);        /* No number */
    assert(parse_register("x5a") == -1);      /* Non-digit suffix */
    assert(parse_register("") == -1);         /* Empty string */
    assert(parse_register(NULL) == -1);       /* NULL pointer */
    
    printf("All tests passed!\n");
    return 0;
}
