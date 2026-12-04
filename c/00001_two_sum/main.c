#include "leetcode.h"
#include "solution.h"

static void check(const char *name, int *nums, int nums_size, int target, const int *want) {
    int return_size = 0;
    int *got = twoSum(nums, nums_size, target, &return_size);
    lc_expect_int_array(name, got, (size_t)return_size, want, 2);
    free(got);
}

int main(void) {
    int example_1[] = {2, 7, 11, 15};
    int want_1[] = {0, 1};
    check("example 1", example_1, 4, 9, want_1);

    int example_2[] = {3, 2, 4};
    int want_2[] = {1, 2};
    check("example 2", example_2, 3, 6, want_2);

    int example_3[] = {3, 3};
    int want_3[] = {0, 1};
    check("example 3", example_3, 2, 6, want_3);

    return 0;
}
