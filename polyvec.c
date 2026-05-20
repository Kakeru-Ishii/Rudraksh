#include "params.h"
#include "poly.h"
#include "polyvec.h"
#include <stdint.h>
#include <string.h>

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_reduce(polyvec *r) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_reduce(&r->vec[i]);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_add(polyvec *r, const polyvec *a, const polyvec *b) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_add(&r->vec[i], &a->vec[i], &b->vec[i]);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_ntt(polyvec *r) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_ntt(&r->vec[i]);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_invntt(polyvec *r) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_invntt(&r->vec[i]);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_pointwise_acc(poly *r, const polyvec *a, const polyvec *b) {
    poly t;
    unsigned int i;

    memset(r, 0, sizeof *r);
    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_pointwise(&t, &a->vec[i], &b->vec[i]);
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_add(r, r, &t);
    }
    PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_reduce(r);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_tobytes(uint8_t r[RUDRAKSH_POLYVECBYTES], const polyvec *a) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_tobytes(r + i * RUDRAKSH_POLYBYTES, &a->vec[i]);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_frombytes(polyvec *r, const uint8_t a[RUDRAKSH_POLYVECBYTES]) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_frombytes(&r->vec[i], a + i * RUDRAKSH_POLYBYTES);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_compress(uint8_t r[RUDRAKSH_POLYVECCOMPRESSEDBYTES], const polyvec *a) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_compress_u(r + i * RUDRAKSH_POLYCOMPRESSEDBYTES, &a->vec[i]);
    }
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_polyvec_decompress(polyvec *r, const uint8_t a[RUDRAKSH_POLYVECCOMPRESSEDBYTES]) {
    unsigned int i;

    for (i = 0; i < RUDRAKSH_L; i++) {
        PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_poly_decompress_u(&r->vec[i], a + i * RUDRAKSH_POLYCOMPRESSEDBYTES);
    }
}
