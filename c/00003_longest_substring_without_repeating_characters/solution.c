/* 3. Longest Substring Without Repeating Characters
 * https://leetcode.com/problems/longest-substring-without-repeating-characters/
 *
 * Slide a window over the string. last[c] stores one past the most recent
 * index of c, so a repeat inside the window moves the left edge just past it.
 */

#include "solution.h"

int lengthOfLongestSubstring(char *s) {
    int last[256] = {0};
    int best = 0;
    int left = 0;

    for (int right = 0; s[right] != '\0'; right++) {
        unsigned char c = (unsigned char)s[right];
        if (last[c] > left) {
            left = last[c];
        }
        last[c] = right + 1;

        int length = right - left + 1;
        if (length > best) {
            best = length;
        }
    }

    return best;
}
