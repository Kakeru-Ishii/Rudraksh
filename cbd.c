#include "cbd.h"
#include "params.h"
#include "poly.h"
#include <stdint.h>

static int16_t popcount2(uint8_t x) {
    return (int16_t)((x & 1u) + ((x >> 1) & 1u));
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_cbd_eta2(poly *r, const uint8_t buf[RUDRAKSH_N * 4 / 8]) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_N; i++) {
        uint8_t t = (uint8_t)((buf[i >> 1] >> (4u * (i & 1u))) & 0x0Fu);
        int16_t a = popcount2(t & 0x03u);
        int16_t b = popcount2((uint8_t)(t >> 2));

        r->coeffs[i] = (int16_t)(a - b);
    }
}
