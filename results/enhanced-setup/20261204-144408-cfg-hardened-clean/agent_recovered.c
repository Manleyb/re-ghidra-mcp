#include <stdio.h>
#include <stdlib.h>

long long evaluate(const char *str) {
    if (!str) return -1;

    long long total = 0; // Accumulator
    int count = 0;       // Weight multiplier for consecutive digits
    int state = 0;       // State tracker (0..4)

    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];

        if (state >= 2) {
            if (state == 4) {
                // Inline comment: skip until closing '#'
                if (c == '#') {
                    state = 0;
                }
            } else if (state == 2) {
                // Single-digit subtraction
                if (c >= '0' && c <= '9') {
                    total -= (c - '0');
                }
                state = 0;
            } else {
                // state == 3 (Error state)
                return -1;
            }
        } else if (state == 1) {
            if (c == '+') {
                state = 0;
            } else if (c >= '0' && c <= '9') {
                total += (long long)(count + 1) * (c - '0');
                count++;
            } else if (c == '*') {
                total *= 2;
            } else {
                state = 3;
            }
        } else if (state == 0) {
            if (c >= '0' && c <= '9') {
                total += (c - '0');
                count = 1;
                state = 1;
            } else if (c == '-') {
                state = 2;
            } else if (c == '#') {
                state = 4;
            } else {
                state = 3;
            }
        }
    }

    if (state == 3) {
        return -1;
    }

    long long abs_val = total < 0 ? -total : total;
    return abs_val % 1000;
}

#include <stdio.h>
int main(int argc,char**argv){ if(argc!=2){printf("usage\n");return 2;} printf("%lld\n",evaluate(argv[1])); return 0; }
