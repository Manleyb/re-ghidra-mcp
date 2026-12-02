
#include <stdint.h>

unsigned int evaluate(const char *expr) {
    int i = 0;
    long long accumulator = 0; // Corresponds to v4
    int weight = 0;            // Corresponds to v5
    int state = 0;             // Corresponds to v6
    
    while (expr[i] != '\0') {
        char c = expr[i];
        
        switch (state) {
            case 0: // Initial state, or after '+', '-', or a comment
                if (c >= '0' && c <= '9') {
                    accumulator += (c - '0');
                    weight = 1;
                    state = 1;
                } else if (c == '-') {
                    state = 2;
                } else if (c == '#') {
                    state = 4;
                } else {
                    state = 3; // Invalid character triggers error
                }
                break;
                
            case 1: // Processing subsequent digits or operators
                if (c == '+') {
                    state = 0;
                } else if (c >= '0' && c <= '9') {
                    accumulator += (long long)(weight + 1) * (c - '0');
                    weight++;
                } else if (c == '*') {
                    accumulator *= 2;
                } else {
                    state = 3;
                }
                break;
                
            case 2: // Processing the character immediately following '-'
                if (c >= '0' && c <= '9') {
                    accumulator -= (c - '0');
                }
                // If it's not a digit, it's silently ignored
                state = 0; 
                break;
                
            case 3: // Error state
                return 0xffffffff; // Returns -1
                
            case 4: // Inside a comment block
                if (c == '#') {
                    state = 0; // End comment
                }
                break;
        }
        
        // Immediate bailout if we hit an error
        if (state == 3) {
            return 0xffffffff;
        }
        
        i++;
    }
    
    // Check if it ended in an error
    if (state == 3) {
        return 0xffffffff;
    }
    
    // Absolute value
    if (accumulator < 0) {
        accumulator = -accumulator;
    }
    
    // Return mod 1000
    return (unsigned int)(accumulator % 1000);
}
