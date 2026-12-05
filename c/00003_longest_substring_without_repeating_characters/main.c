#include "leetcode.h"
#include "solution.h"

static void check(const char *name, char *s, int want) {
    int got = lengthOfLongestSubstring(s);
    if (got != want) {
        fprintf(stderr, "%s: got %d, expected %d\n", name, got, want);
        exit(1);
    }
}

int main(void) {
    char example_1[] = "abcabcbb";
    check("example 1", example_1, 3);

    char example_2[] = "bbbbb";
    check("example 2", example_2, 1);

    char example_3[] = "pwwkew";
    check("example 3", example_3, 3);

    char empty[] = "";
    check("empty", empty, 0);

    char space[] = " ";
    check("space", space, 1);

    char symbols[] = "a!a";
    check("symbols", symbols, 2);

    return 0;
}
