#ifndef PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_KEM_H
#define PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_KEM_H

#include <stdint.h>

int PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_crypto_kem_keypair_derand(uint8_t *pk, uint8_t *sk, const uint8_t *coins);
int PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_crypto_kem_enc_derand(uint8_t *ct, uint8_t *ss, const uint8_t *pk, const uint8_t *coins);

#endif
