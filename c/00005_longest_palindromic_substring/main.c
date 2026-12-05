#include "leetcode.h"
#include "solution.h"

#include <string.h>

static void check(const char *name, char *s, const char *want) {
    char *got = longestPalindrome(s);
    if (got == NULL || strcmp(got, want) != 0) {
        fprintf(stderr, "%s: got %s, expected %s\n", name, got ? got : "(null)", want);
        free(got);
        exit(1);
    }
    free(got);
}

int main(void) {
    char example_1[] = "babad";
    check("example 1", example_1, "bab");

    char example_2[] = "cbbd";
    check("example 2", example_2, "bb");

    char one[] = "a";
    check("one char", one, "a");

    char two[] = "ac";
    check("two different", two, "a");

    char even[] = "abba";
    check("even", even, "abba");

    char odd[] = "racecar";
    check("odd", odd, "racecar");

    char bananas[] = "bananas";
    check("bananas", bananas, "anana");

    return 0;
}
