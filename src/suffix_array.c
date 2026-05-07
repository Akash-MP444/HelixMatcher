#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "suffix_array.h"

// Naive suffix array build and binary search (suitable for demos/interviews)
static const char *g_text_for_cmp = NULL;
static int cmp_suffix(const void *a, const void *b) {
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return strcmp(g_text_for_cmp + ia, g_text_for_cmp + ib);
}

MatchResult suffix_array_search(const char *text, const char *pat) {
    MatchResult res = {NULL, 0};
    if (!text || !pat) return res;
    int n = (int)strlen(text);
    int m = (int)strlen(pat);
    if (m == 0 || n < m) return res;
    int *sa = malloc(sizeof(int) * n);
    for (int i = 0; i < n; ++i) sa[i] = i;
    // qsort_r on some platforms; if not available, use qsort with global wrapper
    g_text_for_cmp = text;
    qsort(sa, n, sizeof(int), cmp_suffix);
    g_text_for_cmp = NULL;
    int *positions = malloc(sizeof(int) * 8);
    size_t cap = 8, cnt = 0;
    // linear scan of suffix array to find matches (binary search would be better)
    for (int i = 0; i < n; ++i) {
        int idx = sa[i];
        if (idx + m <= n && strncmp(text + idx, pat, m) == 0) {
            if (cnt >= cap) { cap *= 2; positions = realloc(positions, cap * sizeof(int)); }
            positions[cnt++] = idx;
        }
    }
    free(sa);
    if (cnt == 0) { free(positions); positions = NULL; }
    res.positions = positions; res.count = cnt;
    return res;
}
