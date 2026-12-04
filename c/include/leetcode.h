#ifndef LEETCODE_H
#define LEETCODE_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define LC_UNUSED __attribute__((unused))

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

typedef struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

LC_UNUSED static void *lc_xcalloc(size_t count, size_t size) {
    void *memory = calloc(count, size);
    if (memory == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    return memory;
}

LC_UNUSED static ListNode *lc_make_list(const int *vals, size_t count) {
    ListNode *head = NULL;
    ListNode **tail = &head;
    for (size_t i = 0; i < count; i++) {
        ListNode *node = lc_xcalloc(1, sizeof(*node));
        node->val = vals[i];
        *tail = node;
        tail = &node->next;
    }
    return head;
}

LC_UNUSED static void lc_free_list(ListNode *head) {
    while (head != NULL) {
        ListNode *next = head->next;
        free(head);
        head = next;
    }
}

LC_UNUSED static void lc_expect_int_array(const char *name, const int *got, size_t got_count,
                                           const int *want, size_t want_count) {
    if (got == NULL && want_count > 0) {
        fprintf(stderr, "%s: result is NULL\n", name);
        exit(1);
    }
    if (got_count != want_count) {
        fprintf(stderr, "%s: length %zu, expected %zu\n", name, got_count, want_count);
        exit(1);
    }
    for (size_t i = 0; i < want_count; i++) {
        if (got[i] != want[i]) {
            fprintf(stderr, "%s: index %zu is %d, expected %d\n", name, i, got[i], want[i]);
            exit(1);
        }
    }
}

#endif
