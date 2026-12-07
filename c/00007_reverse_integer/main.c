#include "leetcode.h"
#include "solution.h"

static void check(const char *name, int x, int want) {
    int got = reverse(x);
    if (got != want) {
        fprintf(stderr, "%s: got %d, expected %d\n", name, got, want);
        exit(1);
    }
}

int main(void) {
    check("ex1", 123, 321);
    check("ex2", -123, -321);
    check("ex3", 120, 21);
    check("zero", 0, 0);
    check("neg", -10, -1);
    check("overflow", 1534236469, 0);
    check("min", -2147483647 - 1, 0);
    check("max", 2147483647, 0);
    check("still fits", 1463847412, 2147483641);
    return 0;
}
