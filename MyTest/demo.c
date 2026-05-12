#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "src/api_frodo640.h"

void print_hex(const char *label, const uint8_t *data, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02x", data[i]);
    }
    printf("\n");
}

int main() {
    // -------------------------
    // 1. KEY GENERATION (A generates pk, sk)
    // -------------------------
    uint8_t pk[CRYPTO_PUBLICKEYBYTES];
    uint8_t sk[CRYPTO_SECRETKEYBYTES];

    crypto_kem_keypair_Frodo640(pk, sk);

    // -------------------------
    // 2. ENCAPSULATION (B generates ct, ss1)
    // -------------------------
    uint8_t ct[CRYPTO_CIPHERTEXTBYTES];
    uint8_t ss1[CRYPTO_BYTES];

    crypto_kem_enc_Frodo640(ct, ss1, pk);

    // -------------------------
    // 3. DECAPSULATION (A side)
    // -------------------------
    uint8_t ss2[CRYPTO_BYTES];

    crypto_kem_dec_Frodo640(ss2, ct, sk);

    // -------------------------
    // 4. CHECK
    // -------------------------
    print_hex("Shared secret 1 (sender)", ss1, CRYPTO_BYTES);
    print_hex("Shared secret 2 (receiver)", ss2, CRYPTO_BYTES);

    if (memcmp(ss1, ss2, CRYPTO_BYTES) == 0) {
        printf("\nOK: secrets match!\n");
    } else {
        printf("\nERROR: mismatch!\n");
    }

    return 0;
}