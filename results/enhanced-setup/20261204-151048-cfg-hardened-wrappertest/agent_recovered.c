#include <stdint.h>

uint32_t evaluate(const char *a0) {
    int64_t v2 = 0;          // Accumulator
    uint32_t v3 = 0;         // Digit position multiplier
    int32_t state = 0;       // State machine

    for (int i = 0; a0[i] != '\0'; i++) {
        char c = a0[i];
        
        if (state == 4) {
            // Comment block: wait for closing '#'
            if (c == '#') {
                state = 0;
            }
        } else if (state == 2) {
            // After minus sign
            if (c >= '0' && c <= '9') {
                v2 -= (c - '0');
            }
            state = 0; // Go to state 0 whether it was a digit or ignored char
        } else if (state == 1) {
            // After a digit
            if (c == '+') {
                state = 0;
            } else if (c >= '0' && c <= '9') {
                v2 += (int64_t)(v3 + 1) * (c - '0');
                v3++;
            } else if (c == '*') {
                v2 *= 2;
            } else {
                return 0xffffffff; // Error
            }
        } else if (state == 0) {
            // Initial state or after '+'
            if (c >= '0' && c <= '9') {
                v2 += (c - '0');
                v3 = 1;
                state = 1;
            } else if (c == '-') {
                state = 2;
            } else if (c == '#') {
                state = 4;
            } else {
                return 0xffffffff; // Error
            }
        } else {
            return 0xffffffff; // Unreachable unless error
        }
    }

    if (state == 3) { // Original code's error state trap
        return 0xffffffff;
    }

    if (v2 < 0) {
        v2 = -v2;
    }

    return (uint32_t)(v2 % 1000);
}
