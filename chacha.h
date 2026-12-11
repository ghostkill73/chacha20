#ifndef CHACHA20_H
#define CHACHA20_H

#include <stdint.h>
#include <stddef.h>

enum {
    KEY_SIZE = 32,
    NONCE_SIZE = 12,
    KEYSTREAM_SIZE = 64,
    BLOCK_SIZE = 64
};

void chacha20_encrypt(
    const uint8_t *key,
    uint32_t counter,
    const uint8_t *nonce,
    const uint8_t *pt,
    size_t ptlen,
    uint8_t *ct
);

#endif
