#include "params.h"
#include "reduce.h"
#include <stdint.h>

int16_t PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_reduce32(int32_t a) {
    int32_t r = a % RUDRAKSH_Q;

    if (r < 0) {
        r += RUDRAKSH_Q;
    }

    return (int16_t)r;
}

int16_t PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_freeze(int32_t a) {
    return PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_reduce32(a);
}
