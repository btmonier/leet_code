#include "leetcode.h"
#include "solution.h"

static void check(const char *name, int *nums1, int nums1_size, int *nums2, int nums2_size,
                  double want) {
    double got = findMedianSortedArrays(nums1, nums1_size, nums2, nums2_size);
    if (got != want) {
        fprintf(stderr, "%s: got %.5f, expected %.5f\n", name, got, want);
        exit(1);
    }
}

int main(void) {
    int example_1a[] = {1, 3};
    int example_1b[] = {2};
    check("example 1", example_1a, 2, example_1b, 1, 2.0);

    int example_2a[] = {1, 2};
    int example_2b[] = {3, 4};
    check("example 2", example_2a, 2, example_2b, 2, 2.5);

    int one[] = {1};
    check("first array empty", NULL, 0, one, 1, 1.0);

    int four[] = {1, 2, 3, 4};
    check("first array empty, even", NULL, 0, four, 4, 2.5);

    int pair[] = {2, 3};
    check("second array empty", pair, 2, NULL, 0, 2.5);

    int longer[] = {1, 3, 5, 7};
    int shorter[] = {-2, 4};
    check("negatives and longer first", longer, 4, shorter, 2, 3.5);

    int single_a[] = {1};
    int single_b[] = {2};
    check("one element each", single_a, 1, single_b, 1, 1.5);

    return 0;
}
