#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "levenshtein.h"

int levenshtein_distance(const char *a, const char *b) {
    if (!a || !b) return -1;
    size_t n = strlen(a), m = strlen(b);
    if (n == 0) return (int)m;
    if (m == 0) return (int)n;
    int *prev = malloc((m + 1) * sizeof(int));
    int *cur = malloc((m + 1) * sizeof(int));
    for (size_t j = 0; j <= m; ++j) prev[j] = (int)j;
    for (size_t i = 1; i <= n; ++i) {
        cur[0] = (int)i;
        for (size_t j = 1; j <= m; ++j) {
            int cost = (a[i-1] == b[j-1]) ? 0 : 1;
            int ins = cur[j-1] + 1;
            int del = prev[j] + 1;
            int sub = prev[j-1] + cost;
            int v = ins < del ? ins : del;
            cur[j] = v < sub ? v : sub;
        }
        int *tmp = prev; prev = cur; cur = tmp;
    }
    int dist = prev[m];
    free(prev); free(cur);
    return dist;
}

MatchResult approximate_search(const char *text, const char *pat, int max_dist) {
    MatchResult res = {NULL, 0};
    if (!text || !pat) return res;
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0 || n < 1) return res;
    int *positions = malloc(sizeof(int) * 8);
    size_t cap = 8, cnt = 0;
    // sliding window: compute edit distance between pat and each substring of text of length m
    for (size_t i = 0; i + m <= n; ++i) {
        // compute distance between pat and text+i
        int dist = levenshtein_distance(pat, text + i);
        if (dist <= max_dist) {
            if (cnt >= cap) { cap *= 2; positions = realloc(positions, cap * sizeof(int)); }
            positions[cnt++] = (int)i;
        }
    }
    if (cnt == 0) { free(positions); positions = NULL; }
    res.positions = positions; res.count = cnt;
    return res;
}
