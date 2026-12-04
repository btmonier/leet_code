/* 2. Add Two Numbers
 * https://leetcode.com/problems/add-two-numbers/
 */

#include <stdlib.h>

struct ListNode *addTwoNumbers(struct ListNode *l1, struct ListNode *l2) {
    struct ListNode dummy = {.val = 0, .next = NULL};
    struct ListNode *tail = &dummy;
    int carry = 0;

    while (l1 != NULL || l2 != NULL || carry != 0) {
        int sum = carry;
        if (l1 != NULL) {
            sum += l1->val;
            l1 = l1->next;
        }
        if (l2 != NULL) {
            sum += l2->val;
            l2 = l2->next;
        }

        struct ListNode *node = calloc(1, sizeof(*node));
        if (node == NULL) {
            struct ListNode *current = dummy.next;
            while (current != NULL) {
                struct ListNode *next = current->next;
                free(current);
                current = next;
            }
            return NULL;
        }
        node->val = sum % 10;
        tail->next = node;
        tail = node;
        carry = sum / 10;
    }

    return dummy.next;
}
