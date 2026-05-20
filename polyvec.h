#ifndef PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_POLYVEC_H
#define PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_POLYVEC_H

#include "params.h"
#include "poly.h"
#include <stdint.h>

typedef struct {
    poly vec[RUDRAKSH_L];
} polyvec;

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_reduce(polyvec *r);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_add(polyvec *r, const polyvec *a, const polyvec *b);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_ntt(polyvec *r);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_invntt(polyvec *r);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_pointwise_acc(poly *r, const polyvec *a, const polyvec *b);

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_tobytes(uint8_t r[RUDRAKSH_POLYVECBYTES], const polyvec *a);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_frombytes(polyvec *r, const uint8_t a[RUDRAKSH_POLYVECBYTES]);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_compress(uint8_t r[RUDRAKSH_POLYVECCOMPRESSEDBYTES], const polyvec *a);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_decompress(polyvec *r, const uint8_t a[RUDRAKSH_POLYVECCOMPRESSEDBYTES]);

#endif
