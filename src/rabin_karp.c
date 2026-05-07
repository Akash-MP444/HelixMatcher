#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rabin_karp.h"

// simple rolling hash
#define RK_BASE 256UL
#define RK_MOD 1000000007UL

MatchResult rabin_karp_search(const char *text, const char *pat) {
    MatchResult res = {NULL, 0};
    if (!text || !pat) return res;
    size_t n = strlen(text), m = strlen(pat);
    if (m == 0 || n < m) return res;
    unsigned long long pat_hash = 0, win_hash = 0, pow_m = 1;
    for (size_t i = 0; i < m; ++i) {
        pat_hash = (pat_hash * RK_BASE + (unsigned char)pat[i]) % RK_MOD;
        win_hash = (win_hash * RK_BASE + (unsigned char)text[i]) % RK_MOD;
        if (i) pow_m = (pow_m * RK_BASE) % RK_MOD;
    }
    int *positions = malloc(sizeof(int) * 8);
    size_t cap = 8, cnt = 0;
    if (pat_hash == win_hash) {
        if (strncmp(text, pat, m) == 0) { positions[cnt++] = 0; }
    }
    for (size_t i = m; i < n; ++i) {
        win_hash = (RK_BASE * (win_hash + RK_MOD - (unsigned char)text[i-m] * pow_m % RK_MOD) + (unsigned char)text[i]) % RK_MOD;
        if (win_hash == pat_hash) {
            if (strncmp(text + i + 1 - m, pat, m) == 0) {
                if (cnt >= cap) { cap *= 2; positions = realloc(positions, cap * sizeof(int)); }
                positions[cnt++] = (int)(i + 1 - m);
            }
        }
    }
    if (cnt == 0) { free(positions); positions = NULL; }
    res.positions = positions; res.count = cnt;
    return res;
}
