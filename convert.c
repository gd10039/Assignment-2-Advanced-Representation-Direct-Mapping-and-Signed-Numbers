
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

static void to_32bit_binary(uint32_t value, char *out) {
    for (int i = 31; i >= 0; --i) {
        out[31 - i] = ((value >> i) & 1u) ? '1' : '0';
    }
    out[32] = '\0';
}

void oct_to_bin(const char *oct, char *out) {
    static const char *map[8] = {
        "000","001","010","011","100","101","110","111"
    };
    size_t n = strlen(oct);
    size_t pos = 0;
    for (size_t i = 0; i < n; ++i) {
        char c = oct[i];
        if (c < '0' || c > '7') continue;
        const char *bits = map[c - '0'];
        out[pos++] = bits[0];
        out[pos++] = bits[1];
        out[pos++] = bits[2];
    }
    out[pos] = '\0';
}

static char nibble_to_hex(unsigned v) {
    return (v < 10) ? ('0' + v) : ('A' + (v - 10));
}

void oct_to_hex(const char *oct, char *out) {
    char bin[4096];
    oct_to_bin(oct, bin);
    size_t len = strlen(bin);
    if (len == 0) { strcpy(out, "0"); return; }

    size_t rem = len % 4;
    size_t pad = (rem == 0) ? 0 : (4 - rem);
    char padded[4096];
    size_t p = 0;
    for (size_t i = 0; i < pad; ++i) padded[p++] = '0';
    memcpy(padded + p, bin, len + 1);
    p += len;

    char hexbuf[4096];
    size_t h = 0;
    for (size_t i = 0; i < p; i += 4) {
        unsigned v = (padded[i]   - '0') * 8u +
                     (padded[i+1] - '0') * 4u +
                     (padded[i+2] - '0') * 2u +
                     (padded[i+3] - '0') * 1u;
        hexbuf[h++] = nibble_to_hex(v);
    }
    hexbuf[h] = '\0';

    size_t first = 0;
    while (hexbuf[first] == '0' && first + 1 < h) first++;
    strcpy(out, hexbuf + first);
}

void hex_to_bin(const char *hex, char *out) {
    static const char *map[16] = {
        "0000","0001","0010","0011","0100","0101","0110","0111",
        "1000","1001","1010","1011","1100","1101","1110","1111"
    };
    size_t pos = 0;
    for (size_t i = 0; hex[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)hex[i];
        if (isspace(c)) continue;
        if (c >= '0' && c <= '9') {
            const char *bits = map[c - '0'];
            out[pos++] = bits[0]; out[pos++] = bits[1];
            out[pos++] = bits[2]; out[pos++] = bits[3];
        } else {
            c = (unsigned char)toupper(c);
            if (c >= 'A' && c <= 'F') {
                const char *bits = map[10 + (c - 'A')];
                out[pos++] = bits[0]; out[pos++] = bits[1];
                out[pos++] = bits[2]; out[pos++] = bits[3];
            }
        }
    }
    out[pos] = '\0';
}

void to_sign_magnitude(int32_t n, char *out) {
    if (n >= 0) {
        to_32bit_binary((uint32_t)n, out);
        return;
    }
    uint32_t magnitude;
    if (n == INT32_MIN) {
        magnitude = (1u << 31);
    } else {
        magnitude = (uint32_t)(-n);
    }
    uint32_t val = (magnitude & 0x7FFFFFFFu) | 0x80000000u;
    to_32bit_binary(val, out);
}

void to_ones_complement(int32_t n, char *out) {
    if (n >= 0) {
        to_32bit_binary((uint32_t)n, out);
    } else {
        uint32_t magnitude;
        if (n == INT32_MIN) {
            magnitude = (1u << 31);
        } else {
            magnitude = (uint32_t)(-n);
        }
        uint32_t val = ~magnitude;
        to_32bit_binary(val, out);
    }
}

void to_twos_complement(int32_t n, char *out) {
    uint32_t bits = (uint32_t)n;
    to_32bit_binary(bits, out);
}
