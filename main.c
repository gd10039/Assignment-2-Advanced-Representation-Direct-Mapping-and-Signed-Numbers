
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>

void oct_to_bin(const char *oct, char *out);
void oct_to_hex(const char *oct, char *out);
void hex_to_bin(const char *hex, char *out);
void to_sign_magnitude(int32_t n, char *out);
void to_ones_complement(int32_t n, char *out);
void to_twos_complement(int32_t n, char *out);

static void rstrip(char *s) {
    size_t n = strlen(s);
    while (n && (s[n-1] == '\n' || s[n-1] == '\r' || s[n-1] == ' ' || s[n-1] == '\t')) {
        s[--n] = '\0';
    }
}

int main(int argc, char **argv) {
    const char *filename = (argc > 1) ? argv[1] : "A2_tests.txt";
    FILE *f = fopen(filename, "r");
    if (!f) {
        filename = "a2_test.txt";
        f = fopen(filename, "r");
    }
    if (!f) {
        fprintf(stderr, "Could not open test file.\n");
        return 1;
    }

    char line[1024];
    int test_num = 0;
    int passed = 0, total = 0;

    while (fgets(line, sizeof(line), f)) {
        rstrip(line);
        if (line[0] == '\0' || line[0] == '#') continue;

        char fn[64] = {0};
        char in1[256] = {0};
        char expected[512] = {0};
        int fields = sscanf(line, "%63s %255s %511s", fn, in1, expected);
        if (fields < 3) continue;

        char actual[1024] = {0};

        if (strcmp(fn, "oct_to_bin") == 0) {
            oct_to_bin(in1, actual);
        } else if (strcmp(fn, "oct_to_hex") == 0) {
            oct_to_hex(in1, actual);
        } else if (strcmp(fn, "hex_to_bin") == 0) {
            hex_to_bin(in1, actual);
        } else if (strcmp(fn, "to_sign_magnitude") == 0) {
            int32_t n = (int32_t)strtol(in1, NULL, 10);
            to_sign_magnitude(n, actual);
        } else if (strcmp(fn, "to_ones_complement") == 0) {
            int32_t n = (int32_t)strtol(in1, NULL, 10);
            to_ones_complement(n, actual);
        } else if (strcmp(fn, "to_twos_complement") == 0) {
            int32_t n = (int32_t)strtol(in1, NULL, 10);
            to_twos_complement(n, actual);
        } else {
            continue;
        }

        ++total;
        ++test_num;
        int ok = (strcmp(actual, expected) == 0);
        if (ok) ++passed;

        printf("Test %d: %s(\"%s\") -> Expected: \"%s\", Got: \"%s\" [%s]\n",
               test_num, fn, in1, expected, actual, ok ? "PASS" : "FAIL");
    }

    printf("Summary: %d/%d tests passed\n", passed, total);
    fclose(f);
    return 0;
}
