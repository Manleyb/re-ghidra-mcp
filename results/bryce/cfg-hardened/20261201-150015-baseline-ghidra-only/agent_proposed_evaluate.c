
int evaluate(const char *expr) {
    int state = 0;
    int multiplier = 0;
    long acc = 0;
    int index = 0;
    
    while (1) {
        char c = expr[index];
        
        if (c == '\0') {
            if (state == 3) {
                return -1;
            } else {
                if (acc < 0) {
                    acc = -acc;
                }
                return (int)(acc % 1000);
            }
        }
        
        if (state == 0) {
            if (c < '0' || c > '9') {
                if (c == '-') {
                    state = 2;
                } else if (c == '#') {
                    state = 4;
                } else {
                    state = 3;
                }
            } else {
                acc = acc + (c - '0');
                multiplier = 1;
                state = 1;
            }
        } else if (state == 1) {
            if (c == '+') {
                state = 0;
            } else if (c < '0' || c > '9') {
                if (c == '*') {
                    acc = acc * 2;
                } else {
                    state = 3;
                }
            } else {
                acc = acc + (long)(c - '0') * (multiplier + 1);
                multiplier = multiplier + 1;
            }
        } else if (state == 2) {
            if (c >= '0' && c <= '9') {
                acc = acc - (c - '0');
            }
            state = 0;
        } else if (state == 4) {
            if (c == '#') {
                state = 0;
            }
        } else {
            // state == 3 or any corrupted states
            return -1;
        }
        
        index++;
    }
}
