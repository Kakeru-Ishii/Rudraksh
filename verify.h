#ifndef PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_VERIFY_H
#define PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_VERIFY_H

#include <stddef.h>
#include <stdint.h>

int PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_verify(const uint8_t *a, const uint8_t *b, size_t len);
void PQCLEAN_RUDRAKSHKEMPOLY64_CLEAN_cmov(uint8_t *r, const uint8_t *x, size_t len, uint8_t b);

#endif
