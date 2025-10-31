#include <stdlib.h>
#include <string.h>

/* If your C library doesn't have strdup, uncomment this:
char *strdup(const char *s) {
    size_t n = strlen(s) + 1;
    char *d = malloc(n);
    if (d) memcpy(d, s, n);
    return d;
}
*/

char* convert(char* s, int numRows) {
    if (!s) return NULL;
    int n = (int)strlen(s);
    if (numRows <= 1 || numRows >= n) {
        /* no change needed */
        return strdup(s);
    }

    char *res = (char*)malloc(n + 1);
    if (!res) return NULL;
    int pos = 0;
    int cycle = 2 * (numRows - 1);

    for (int r = 0; r < numRows; ++r) {
        for (int j = r; j < n; j += cycle) {
            /* vertical element */
            res[pos++] = s[j];

            /* diagonal element (only for middle rows) */
            int j2 = j + cycle - 2 * r; /* equals j + 2*(numRows-1-r) */
            if (r != 0 && r != numRows - 1 && j2 < n) {
                res[pos++] = s[j2];
            }
        }
    }

    res[pos] = '\0';
    return res;
}
