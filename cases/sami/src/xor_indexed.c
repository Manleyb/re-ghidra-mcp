#include <stdio.h>

int main() {
    unsigned char encoded[] = {
        0x68, 0x68, 0x66, 0x67, 0x61, 0x6B, 0x12, 0x15, 0x00
    };

    for (int i = 0; i < 8; i++) {
        encoded[i] ^= (0x20 + i);
    }

    printf("Decoded: %s\n", encoded);

    return 0;
}
