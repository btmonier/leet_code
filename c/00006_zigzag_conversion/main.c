#include "leetcode.h"
#include "solution.h"

#include <string.h>

static void check(const char *name, char *s, int numRows, const char *want) {
    char *got = convert(s, numRows);
    if (got == NULL || strcmp(got, want) != 0) {
        fprintf(stderr, "%s: got %s, expected %s\n", name, got ? got : "(null)", want);
        free(got);
        exit(1);
    }
    free(got);
}

int main(void) {
    char example_1[] = "PAYPALISHIRING";
    check("example 1", example_1, 3, "PAHNAPLSIIGYIR");

    char example_2[] = "PAYPALISHIRING";
    check("example 2", example_2, 4, "PINALSIGYAHRPI");

    char one[] = "A";
    check("one char", one, 1, "A");

    char two[] = "ABCD";
    check("two rows", two, 2, "ACBD");

    char short_s[] = "AB";
    check("taller than string", short_s, 5, "AB");

    return 0;
}
