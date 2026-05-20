#include "verify.h"
#include <stddef.h>
#include <stdint.h>

int PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_verify(const uint8_t *a, const uint8_t *b, size_t len) {
    size_t i;
    uint8_t r = 0;

    for (i = 0; i < len; i++) {
        r |= (uint8_t)(a[i] ^ b[i]);
    }

    return (int)((-(uint64_t)r) >> 63);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_cmov(uint8_t *r, const uint8_t *x, size_t len, uint8_t b) {
    size_t i;
    uint8_t mask = (uint8_t)(-b);

    for (i = 0; i < len; i++) {
        r[i] ^= (uint8_t)(mask & (r[i] ^ x[i]));
    }
}
