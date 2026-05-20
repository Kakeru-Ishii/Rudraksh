#ifndef PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_INDCPA_H
#define PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_INDCPA_H

#include <stdint.h>

void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_indcpa_keypair_derand(uint8_t *pk, uint8_t *sk, const uint8_t *coins);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_indcpa_enc(uint8_t *c, const uint8_t *m, const uint8_t *pk, const uint8_t *coins);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_indcpa_dec(uint8_t *m, const uint8_t *c, const uint8_t *sk);

#endif
