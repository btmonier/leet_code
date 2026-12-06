/* https://leetcode.com/problems/zigzag-conversion/ */

#include "solution.h"

#include <stdlib.h>
#include <string.h>

char *convert(char *s, int numRows) {
    int n = (int)strlen(s);
    char *out = malloc((size_t)n + 1);
    if (out == NULL) {
        return NULL;
    }
    if (numRows <= 1) {
        memcpy(out, s, (size_t)n + 1);
        return out;
    }

    char **rows = malloc((size_t)numRows * sizeof(*rows));
    int *len = calloc((size_t)numRows, sizeof(*len));
    if (rows == NULL || len == NULL) {
        free(rows);
        free(len);
        free(out);
        return NULL;
    }
    for (int i = 0; i < numRows; i++) {
        rows[i] = malloc((size_t)n + 1);
        if (rows[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(rows[j]);
            }
            free(rows);
            free(len);
            free(out);
            return NULL;
        }
    }

    int row = 0;
    int down = 1;
    for (int i = 0; i < n; i++) {
        rows[row][len[row]++] = s[i];
        if (down) {
            row++;
            if (row == numRows - 1) {
                down = 0;
            }
        } else {
            row--;
            if (row == 0) {
                down = 1;
            }
        }
    }

    int k = 0;
    for (int i = 0; i < numRows; i++) {
        memcpy(out + k, rows[i], (size_t)len[i]);
        k += len[i];
        free(rows[i]);
    }
    out[k] = '\0';
    free(rows);
    free(len);
    return out;
}
