
long evaluate(const char *str) {
    int mode = 0;
    int multiplier = 0;
    long accum = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        char ch = str[i];
        int prev_mode = mode;
        
        if (prev_mode == 0) {
            if (ch >= '0' && ch <= '9') {
                accum += (ch - '0');
                multiplier = 1;
                mode = 1;
            } else if (ch == '-') {
                mode = 2;
            } else if (ch == '#') {
                mode = 4;
            } else {
                mode = 3;
            }
        } else if (prev_mode == 1) {
            if (ch == '+') {
                mode = 0;
            } else if (ch >= '0' && ch <= '9') {
                accum += (long)(ch - '0') * (multiplier + 1);
                multiplier++;
            } else if (ch == '*') {
                accum <<= 1;
            } else {
                mode = 3;
            }
        } else if (prev_mode == 2) {
            if (ch >= '0' && ch <= '9') {
                accum -= (ch - '0');
            }
            // Non-digits are ignored but still transition back to mode 0
            mode = 0;
        } else if (prev_mode == 4) {
            if (ch == '#') {
                mode = 0;
            }
            // Inside comment block, characters are ignored
        } else if (prev_mode == 3) {
            return -1;
        }
    }

    if (mode == 3) {
        return -1;
    }

    if (accum < 0) {
        accum = -accum;
    }
    
    return accum % 1000;
}
