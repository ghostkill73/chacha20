#include "chacha.h"
#include <string.h>

enum {
    STATE_SIZE = 16
};

static const uint32_t C0 = 0x61707865;
static const uint32_t C1 = 0x3320646e;
static const uint32_t C2 = 0x79622d32;
static const uint32_t C3 = 0x6b206574;

#define LROT32(x, b) (((x) << (b)) | ((x) >> (32 - (b))))

#define QUARTERROUND(a, b, c, d)        \
	do {                                \
    a += b; d ^= a; d = LROT32(d, 16);  \
    c += d; b ^= c; b = LROT32(b, 12);  \
    a += b; d ^= a; d = LROT32(d,  8);  \
    c += d; b ^= c; b = LROT32(b,  7);  \
	} while (0)

#define GET32(v, i)             \
    (((uint32_t)v[i]) |         \
    ((uint32_t)v[i+1] << 8) |   \
    ((uint32_t)v[i+2] << 16) |  \
    ((uint32_t)v[i+3] << 24))

static void chacha20_block(
    const uint8_t *key,
    uint32_t counter,
    const uint8_t *nonce,
    uint8_t *key_stream
) {
    uint32_t k0, k1, k2, k3, k4, k5, k6, k7;
    uint32_t n0, n1, n2;
    const uint32_t c0 = counter;

    k0 = GET32(key, 0);
    k1 = GET32(key, 4);
    k2 = GET32(key, 8);
    k3 = GET32(key, 12);
    k4 = GET32(key, 16);
    k5 = GET32(key, 20);
    k6 = GET32(key, 24);
    k7 = GET32(key, 28);

    n0 = GET32(nonce, 0);
    n1 = GET32(nonce, 4);
    n2 = GET32(nonce, 8);

    uint32_t x[STATE_SIZE] = {
        C0, C1, C2, C3,
        k0, k1, k2, k3,
        k4, k5, k6, k7,
        c0, n0, n1, n2 };

    uint32_t is[STATE_SIZE]; memcpy(is, x, sizeof(x));

    for (int i = 0; i < 10; i++) {
        QUARTERROUND(x[0], x[4], x[8],  x[12]);
        QUARTERROUND(x[1], x[5], x[9],  x[13]);
        QUARTERROUND(x[2], x[6], x[10], x[14]);
        QUARTERROUND(x[3], x[7], x[11], x[15]);
        QUARTERROUND(x[0], x[5], x[10], x[15]);
        QUARTERROUND(x[1], x[6], x[11], x[12]);
        QUARTERROUND(x[2], x[7], x[8],  x[13]);
        QUARTERROUND(x[3], x[4], x[9],  x[14]);
    }

    for (int i = 0; i < STATE_SIZE; i++)
        x[i] += is[i];

    int i, j;
    for (j = 0, i = 0; i < STATE_SIZE; i++) {
        uint32_t v = x[i];

        key_stream[j++] = (uint8_t) (v);
        key_stream[j++] = (uint8_t) (v >> 8);
        key_stream[j++] = (uint8_t) (v >> 16);
        key_stream[j++] = (uint8_t) (v >> 24);
    }

    return;
}

// TODO: fix counter overflow
void chacha20_encrypt(
    const uint8_t *key,
    uint32_t counter,
    const uint8_t *nonce,
    const uint8_t *pt,
    size_t ptlen,
    uint8_t *ct
) {
    for (size_t i = 0; i < ptlen / BLOCK_SIZE; i++) {
        uint8_t key_stream[KEYSTREAM_SIZE];
        chacha20_block(key, counter + i, nonce, key_stream);

        for (size_t j = 0; j < BLOCK_SIZE; j++)
            ct[i * BLOCK_SIZE + j] = pt[i * BLOCK_SIZE + j] ^ key_stream[j];
    }

    if (ptlen % BLOCK_SIZE != 0)  {
        size_t i = ptlen / BLOCK_SIZE;

        uint8_t key_stream[KEYSTREAM_SIZE];
        chacha20_block(key, counter + i, nonce, key_stream);

        for (size_t j = 0; j < ptlen % BLOCK_SIZE; j++)
            ct[i * BLOCK_SIZE + j] = pt[i * BLOCK_SIZE + j] ^ key_stream[j];
    }

    return;
}
