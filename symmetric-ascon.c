#include "params.h"
#include "symmetric.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define ASCON_XOF_IV UINT64_C(0x00400c0000000000)

static uint64_t rotr64(uint64_t x, unsigned int n) {
    return (x >> n) | (x << (64u - n));
}

static uint64_t load64_be(const uint8_t x[8]) {
    uint64_t r = 0;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        r = (r << 8) | x[i];
    }

    return r;
}

static void store64_be(uint8_t x[8], uint64_t u) {
    unsigned int i;

    for (i = 0; i < 8; i++) {
        x[7u - i] = (uint8_t)(u >> (8u * i));
    }
}

static void ascon_permute(uint64_t s[5]) {
    static const uint8_t rc[12] = {
        0xf0u, 0xe1u, 0xd2u, 0xc3u, 0xb4u, 0xa5u,
        0x96u, 0x87u, 0x78u, 0x69u, 0x5au, 0x4bu
    };
    unsigned int round;

    for (round = 0; round < 12; round++) {
        uint64_t t0;
        uint64_t t1;
        uint64_t t2;
        uint64_t t3;
        uint64_t t4;

        s[2] ^= rc[round];

        s[0] ^= s[4];
        s[4] ^= s[3];
        s[2] ^= s[1];

        t0 = ~s[0] & s[1];
        t1 = ~s[1] & s[2];
        t2 = ~s[2] & s[3];
        t3 = ~s[3] & s[4];
        t4 = ~s[4] & s[0];

        s[0] ^= t1;
        s[1] ^= t2;
        s[2] ^= t3;
        s[3] ^= t4;
        s[4] ^= t0;

        s[1] ^= s[0];
        s[0] ^= s[4];
        s[3] ^= s[2];
        s[2] = ~s[2];

        s[0] ^= rotr64(s[0], 19) ^ rotr64(s[0], 28);
        s[1] ^= rotr64(s[1], 61) ^ rotr64(s[1], 39);
        s[2] ^= rotr64(s[2], 1) ^ rotr64(s[2], 6);
        s[3] ^= rotr64(s[3], 10) ^ rotr64(s[3], 17);
        s[4] ^= rotr64(s[4], 7) ^ rotr64(s[4], 41);
    }
}

static void ascon_xof_absorb(ascon_xof_state *state, uint8_t domain, const uint8_t *in, size_t inlen) {
    uint8_t block[8];

    memset(state, 0, sizeof *state);
    state->s[0] = ASCON_XOF_IV;
    ascon_permute(state->s);

    memset(block, 0, sizeof block);
    block[0] = domain;
    if (inlen >= 7) {
        memcpy(block + 1, in, 7);
        state->s[0] ^= load64_be(block);
        ascon_permute(state->s);
        in += 7;
        inlen -= 7;

        while (inlen >= 8) {
            state->s[0] ^= load64_be(in);
            ascon_permute(state->s);
            in += 8;
            inlen -= 8;
        }
        memset(block, 0, sizeof block);
    } else {
        memcpy(block + 1, in, inlen);
        block[1u + inlen] = 0x80u;
        state->s[0] ^= load64_be(block);
        ascon_permute(state->s);
        store64_be(state->buf, state->s[0]);
        state->pos = 0;
        return;
    }

    memcpy(block, in, inlen);
    block[inlen] = 0x80u;
    state->s[0] ^= load64_be(block);
    ascon_permute(state->s);
    store64_be(state->buf, state->s[0]);
    state->pos = 0;
}

static void ascon_xof_squeeze(uint8_t *out, size_t outlen, ascon_xof_state *state) {
    size_t i;

    for (i = 0; i < outlen; i++) {
        out[i] = PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_xof_squeeze_byte(state);
    }
}

static void ascon_xof_once(uint8_t *out, size_t outlen, uint8_t domain, const uint8_t *in, size_t inlen) {
    ascon_xof_state state;

    ascon_xof_absorb(&state, domain, in, inlen);
    ascon_xof_squeeze(out, outlen, &state);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_hash_h(uint8_t *out, const uint8_t *in, size_t inlen) {
    ascon_xof_once(out, RUDRAKSH_SYMBYTES, 0x48u, in, inlen);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_hash_g(uint8_t *out, const uint8_t *in, size_t inlen) {
    ascon_xof_once(out, 2u * RUDRAKSH_SYMBYTES, 0x47u, in, inlen);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_rkprf(uint8_t out[RUDRAKSH_SSBYTES], const uint8_t *ct, const uint8_t z[RUDRAKSH_SYMBYTES]) {
    uint8_t buf[RUDRAKSH_CIPHERTEXTBYTES + RUDRAKSH_SYMBYTES];

    memcpy(buf, ct, RUDRAKSH_CIPHERTEXTBYTES);
    memcpy(buf + RUDRAKSH_CIPHERTEXTBYTES, z, RUDRAKSH_SYMBYTES);
    ascon_xof_once(out, RUDRAKSH_SSBYTES, 0x52u, buf, sizeof buf);
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_xof_absorb_matrix(ascon_xof_state *state, const uint8_t seed[RUDRAKSH_SYMBYTES], uint8_t x, uint8_t y) {
    uint8_t extseed[RUDRAKSH_SYMBYTES + 2];

    memcpy(extseed, seed, RUDRAKSH_SYMBYTES);
    extseed[RUDRAKSH_SYMBYTES] = x;
    extseed[RUDRAKSH_SYMBYTES + 1u] = y;
    ascon_xof_absorb(state, 0x41u, extseed, sizeof extseed);
}

uint8_t PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_xof_squeeze_byte(ascon_xof_state *state) {
    uint8_t r;

    if (state->pos == 8u) {
        ascon_permute(state->s);
        store64_be(state->buf, state->s[0]);
        state->pos = 0;
    }

    r = state->buf[state->pos];
    state->pos++;
    return r;
}

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_prf(uint8_t *out, size_t outlen, const uint8_t key[RUDRAKSH_SYMBYTES], uint8_t nonce) {
    uint8_t extkey[RUDRAKSH_SYMBYTES + 1];

    memcpy(extkey, key, RUDRAKSH_SYMBYTES);
    extkey[RUDRAKSH_SYMBYTES] = nonce;
    ascon_xof_once(out, outlen, 0x50u, extkey, sizeof extkey);
}
