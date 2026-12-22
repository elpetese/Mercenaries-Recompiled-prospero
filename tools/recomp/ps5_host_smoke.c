/* Portable host smoke test; synthetic input only. */
#include "sha256.h"
#include "host_files.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    const char *expected =
        "BA7816BF8F01CFEA414140DE5DAE2223B00361A396177A9CB410FF61F20015AD";
    char hex[65], path[4096];
    ResotSha256 state;
    if (argc != 2) return 2;
    resot_sha256_init(&state);
    resot_sha256_update(&state, "abc", 3);
    resot_sha256_hex(&state, hex);
    if (strcmp(hex, expected) != 0) {
        fprintf(stderr, "SHA-256 vector failed: %s\n", hex); return 1;
    }
    if (resot_path_kind(argv[1], "sample.TXT", path, sizeof path) != 1 ||
        !resot_sha256_file(path, hex) || strcmp(hex, expected) != 0) {
        fprintf(stderr, "Case-insensitive lookup / file digest failed\n"); return 1;
    }
    if (resot_path_kind(argv[1], "not-present", path, sizeof path) != 0) {
        fprintf(stderr, "Missing-file lookup failed\n"); return 1;
    }
    puts("Host SHA-256 and case-insensitive file lookup passed.");
    return 0;
}
