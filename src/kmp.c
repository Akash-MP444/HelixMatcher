#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kmp.h"

static int *prefix_function(const char *p, size_t m) {
    int *pi = malloc(sizeof(int) * m);
    if (!pi) return NULL;
    pi[0] = 0;
    for (size_t i = 1; i < m; ++i) {
        int j = pi[i-1];
        while (j > 0 && p[i] != p[j]) j = pi[j-1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

MatchResult kmp_search(const char *text, const char *pat) {
    MatchResult res = {NULL, 0};
    if (!text || !pat) return res;
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0 || n < m) return res;
    int *pi = prefix_function(pat, m);
    if (!pi) return res;
    int *positions = malloc(sizeof(int) * 8);
    size_t cap = 8;
    size_t cnt = 0;
    int j = 0;
    for (size_t i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pat[j]) j = pi[j-1];
        if (text[i] == pat[j]) ++j;
        if ((size_t)j == m) {
            if (cnt >= cap) { cap *= 2; positions = realloc(positions, cap * sizeof(int)); }
            positions[cnt++] = (int)(i + 1 - m);
            j = pi[j-1];
        }
    }
    free(pi);
    if (cnt == 0) { free(positions); positions = NULL; }
    res.positions = positions; res.count = cnt;
    return res;
}
