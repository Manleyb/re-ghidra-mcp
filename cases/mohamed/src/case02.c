
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

/*
 * Ground truth:
 * Function evaluates account-recovery risk.
 *
 * Inputs:
 * failed_checks: failed recovery verification attempts
 * elapsed: minutes since last verification
 * known_device: 1 if recognized, otherwise 0
 * alert_flag: additional suspicious activity indicator
 *
 * Returns:
 * -1 invalid
 *  0 approve
 *  1 additional verification
 *  2 deny
 */

__attribute__((noinline))
int evaluate_account_recovery(
    int failed_checks,
    int elapsed,
    int known_device,
    int alert_flag
) {
    if (failed_checks < 0 || elapsed < 0 ||
        (known_device != 0 && known_device != 1) ||
        (alert_flag != 0 && alert_flag != 1)) {
        return -1;
    }

    int risk = 0;

    if (failed_checks >= 4)
        risk += 4;
    else if (failed_checks >= 2)
        risk += 2;

    if (elapsed < 10)
        risk += 2;
    else if (elapsed < 30)
        risk += 1;

    if (!known_device)
        risk += 2;

    if (alert_flag)
        risk += 3;

    if (alert_flag && failed_checks >= 2)
        return 2;

    if (risk >= 7)
        return 2;

    if (risk >= 3)
        return 1;

    return 0;
}

static int parse_int(const char *s, int *out) {
    char *end;
    errno = 0;
    long value = strtol(s, &end, 10);

    if (errno != 0 || end == s || *end != '\0' ||
        value < INT_MIN || value > INT_MAX)
        return 0;

    *out = (int)value;
    return 1;
}

int main(int argc, char **argv) {
    int a, b, c, d;

    if (argc != 5 ||
        !parse_int(argv[1], &a) ||
        !parse_int(argv[2], &b) ||
        !parse_int(argv[3], &c) ||
        !parse_int(argv[4], &d)) {
        fprintf(stderr, "Expected four integer arguments\n");
        return 1;
    }

    printf("%d\n", evaluate_account_recovery(a, b, c, d));
    return 0;
}