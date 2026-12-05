/* https://leetcode.com/problems/longest-palindromic-substring/ */

#include "solution.h"

#include <stdlib.h>
#include <string.h>

char *longestPalindrome(char *s) {
    int n = (int)strlen(s);
    int start = 0;
    int best = 0;

    for (int i = 0; i < n; i++) {
        int l = i;
        int r = i;
        while (l >= 0 && r < n && s[l] == s[r]) {
            if (r - l + 1 > best) {
                start = l;
                best = r - l + 1;
            }
            l--;
            r++;
        }

        l = i;
        r = i + 1;
        while (l >= 0 && r < n && s[l] == s[r]) {
            if (r - l + 1 > best) {
                start = l;
                best = r - l + 1;
            }
            l--;
            r++;
        }
    }

    char *out = malloc((size_t)best + 1);
    if (out == NULL) {
        return NULL;
    }
    memcpy(out, s + start, (size_t)best);
    out[best] = '\0';
    return out;
}
