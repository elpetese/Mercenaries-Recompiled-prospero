/* Synthetic compile-only probe: no platform services or retail input. */
#include <stdint.h>
#include <stddef.h>
_Static_assert(sizeof(void *) == 8, "Expected 64-bit pointers");
_Static_assert(sizeof(uint64_t) == 8, "Expected 64-bit uint64_t");
uint64_t ps5_cross_probe(uint64_t a, uint64_t b) {
    return a + b;
}
