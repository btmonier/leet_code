/* https://leetcode.com/problems/reverse-integer/ */

#include "solution.h"

int reverse(int x) {
    int r = 0;
    while (x) {
        int d = x % 10;
        x /= 10;
        // 32-bit, so bail before r * 10 wraps
        if (r > 214748364 || (r == 214748364 && d > 7)) return 0;
        if (r < -214748364 || (r == -214748364 && d < -8)) return 0;
        r = r * 10 + d;
    }
    return r;
}
