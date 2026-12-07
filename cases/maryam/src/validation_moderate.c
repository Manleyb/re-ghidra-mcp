#include <stdio.h>

int main(void) {
    int input;
    int hundreds, tens, ones;
    int expected_tens, expected_ones;

    printf("Enter a number: ");

    if (scanf("%d", &input) != 1) {
        puts("Invalid input");
        return 1;
    }

    if (input >= 200 && input < 900) {
        hundreds = input / 100;
        tens = (input / 10) % 10;
        ones = input % 10;

        expected_tens = (hundreds * 2 + 3) % 10;

        if (tens == expected_tens) {
            expected_ones = (hundreds + tens + 4) % 10;

            if (ones == expected_ones) {
                if (input % 7 == 0) {
                    puts("Accepted");
                    return 0;
                }
            }
        }
    }

    puts("Rejected");
    return 0;
}
