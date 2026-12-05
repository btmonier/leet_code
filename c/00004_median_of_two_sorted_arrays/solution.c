/* 4. Median of Two Sorted Arrays
 * https://leetcode.com/problems/median-of-two-sorted-arrays/
 *
 * Binary-search a cut in the shorter array so the left side holds the smaller
 * (m + n + 1) / 2 values of the merge. Every value left of the cut is then at
 * most every value right of it, and the median is the cut's edge (or the
 * average of both edges when the combined length is even).
 */

#include "solution.h"

#include <limits.h>

double findMedianSortedArrays(int *nums1, int nums1Size, int *nums2, int nums2Size) {
    int *a = nums1;
    int *b = nums2;
    int m = nums1Size;
    int n = nums2Size;
    if (m > n) {
        a = nums2;
        b = nums1;
        m = nums2Size;
        n = nums1Size;
    }

    int half = (m + n + 1) / 2;
    int lo = 0;
    int hi = m;

    for (;;) {
        int i = (lo + hi) / 2;
        int j = half - i;

        int left_a = i == 0 ? INT_MIN : a[i - 1];
        int right_a = i == m ? INT_MAX : a[i];
        int left_b = j == 0 ? INT_MIN : b[j - 1];
        int right_b = j == n ? INT_MAX : b[j];

        if (left_a <= right_b && left_b <= right_a) {
            int left = left_a > left_b ? left_a : left_b;
            if ((m + n) % 2 == 1) {
                return (double)left;
            }
            int right = right_a < right_b ? right_a : right_b;
            return ((double)left + (double)right) / 2.0;
        }

        if (left_a > right_b) {
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }
}
