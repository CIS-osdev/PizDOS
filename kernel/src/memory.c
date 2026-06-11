#include <stdint.h>
#include <stddef.h>

void *memcpy(void *restrict dest, const void *restrict src, size_t n) {
    uint8_t *restrict out = dest;
    const uint8_t *restrict in = src;

    for (size_t i = 0; i < n; i++) {
        out[i] = in[i];
    }

    return dest;
}

void *memset(void *s, int c, size_t n) {
    uint8_t *out = s;

    for (size_t i = 0; i < n; i++) {
        out[i] = (uint8_t)c;
    }

    return s;
}

void *memmove(void *dest, const void *src, size_t n) {
    uint8_t *out = dest;
    const uint8_t *in = src;

    if (out == in || n == 0) {
        return dest;
    }

    if ((uintptr_t)out < (uintptr_t)in) {
        for (size_t i = 0; i < n; i++) {
            out[i] = in[i];
        }
    } else {
        for (size_t i = n; i > 0; i--) {
            out[i - 1] = in[i - 1];
        }
    }

    return dest;
}

int memcmp(const void *s1, const void *s2, size_t n) {
    const uint8_t *left = s1;
    const uint8_t *right = s2;

    for (size_t i = 0; i < n; i++) {
        if (left[i] != right[i]) {
            return left[i] < right[i] ? -1 : 1;
        }
    }

    return 0;
}