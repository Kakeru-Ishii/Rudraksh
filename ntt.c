#include "ntt.h"
#include "params.h"
#include "reduce.h"
#include <stdint.h>
#include <string.h>

#define RUDRAKSH_ROOT 202
#define RUDRAKSH_INVROOT 4601
#define RUDRAKSH_NINV 7561

static int16_t mod_pow(int16_t base, unsigned int exp) {
    int64_t r = 1;
    int64_t b = base;

    while (exp > 0) {
        if ((exp & 1u) != 0u) {
            r = (r * b) % RUDRAKSH_Q;
        }
        b = (b * b) % RUDRAKSH_Q;
        exp >>= 1;
    }

    return (int16_t)r;
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_ntt(int16_t r[RUDRAKSH_N]) {
    int16_t out[RUDRAKSH_N];
    unsigned int j;

    for (j = 0; j < RUDRAKSH_N; j++) {
        int64_t acc = 0;
        unsigned int i;
        int16_t w = mod_pow(RUDRAKSH_ROOT, 2u * j + 1u);
        int32_t power = 1;

        for (i = 0; i < RUDRAKSH_N; i++) {
            acc += (int64_t)PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_freeze(r[i]) * power;
            acc %= RUDRAKSH_Q;
            power = (power * w) % RUDRAKSH_Q;
        }
        out[j] = (int16_t)acc;
    }

    memcpy(r, out, sizeof out);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_invntt(int16_t r[RUDRAKSH_N]) {
    int16_t out[RUDRAKSH_N];
    unsigned int i;

    for (i = 0; i < RUDRAKSH_N; i++) {
        int64_t acc = 0;
        unsigned int j;
        int16_t base = mod_pow(RUDRAKSH_INVROOT, i);
        int32_t zeta2 = ((int32_t)base * base) % RUDRAKSH_Q;
        int32_t power = base;

        for (j = 0; j < RUDRAKSH_N; j++) {
            acc += (int64_t)PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_freeze(r[j]) * power;
            acc %= RUDRAKSH_Q;
            power = (power * zeta2) % RUDRAKSH_Q;
        }
        out[i] = PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_reduce32((int32_t)(acc * RUDRAKSH_NINV));
    }

    memcpy(r, out, sizeof out);
}
