/* Synthetic C++ compile-only probe; no runtime or system SDK required. */
#include <stdint.h>
#include <stddef.h>
static_assert(sizeof(void *) == 8, "Expected 64-bit pointers");
extern "C" uint64_t ps5_cross_probe_cpp(uint64_t a, uint64_t b) {
    return a ^ b;
}
