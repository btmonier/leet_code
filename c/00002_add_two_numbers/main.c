#include "leetcode.h"
#include "solution.h"

static void expect_list(const char *name, const ListNode *got, const int *want, size_t want_count) {
    size_t index = 0;
    while (got != NULL && index < want_count) {
        if (got->val != want[index]) {
            fprintf(stderr, "%s: index %zu is %d, expected %d\n", name, index, got->val, want[index]);
            exit(1);
        }
        got = got->next;
        index++;
    }
    if (got != NULL || index != want_count) {
        fprintf(stderr, "%s: length mismatch\n", name);
        exit(1);
    }
}

static void check(const char *name, const int *left, size_t left_count, const int *right,
                  size_t right_count, const int *want, size_t want_count) {
    ListNode *l1 = lc_make_list(left, left_count);
    ListNode *l2 = lc_make_list(right, right_count);
    ListNode *got = addTwoNumbers(l1, l2);
    expect_list(name, got, want, want_count);
    lc_free_list(l1);
    lc_free_list(l2);
    lc_free_list(got);
}

int main(void) {
    int left_1[] = {2, 4, 3};
    int right_1[] = {5, 6, 4};
    int want_1[] = {7, 0, 8};
    check("example 1", left_1, 3, right_1, 3, want_1, 3);

    int left_2[] = {0};
    int right_2[] = {0};
    int want_2[] = {0};
    check("example 2", left_2, 1, right_2, 1, want_2, 1);

    int left_3[] = {9, 9, 9, 9, 9, 9, 9};
    int right_3[] = {9, 9, 9, 9};
    int want_3[] = {8, 9, 9, 9, 0, 0, 0, 1};
    check("example 3", left_3, 7, right_3, 4, want_3, 8);

    return 0;
}
