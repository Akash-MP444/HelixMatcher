#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "analysis.h"

int validate_dna(const char *s) {
    if (!s) return 0;
    for (size_t i = 0; s[i]; ++i) {
        char c = toupper((unsigned char)s[i]);
        if (c != 'A' && c != 'T' && c != 'G' && c != 'C') return 0;
    }
    return 1;
}

double gc_content(const char *s) {
    if (!s) return 0.0;
    size_t len = strlen(s);
    if (len == 0) return 0.0;
    size_t gc = 0;
    for (size_t i = 0; i < len; ++i) {
        char c = toupper((unsigned char)s[i]);
        if (c == 'G' || c == 'C') ++gc;
    }
    return (double)gc * 100.0 / (double)len;
}

static char complement(char c) {
    c = toupper((unsigned char)c);
    switch (c) {
        case 'A': return 'T';
        case 'T': return 'A';
        case 'G': return 'C';
        case 'C': return 'G';
        default: return 'N';
    }
}

char *reverse_complement(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    char *out = malloc(n + 1);
    if (!out) return NULL;
    for (size_t i = 0; i < n; ++i) {
        out[i] = complement(s[n - 1 - i]);
    }
    out[n] = '\0';
    return out;
}

char *dna_to_rna(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    char *out = malloc(n + 1);
    if (!out) return NULL;
    for (size_t i = 0; i < n; ++i) {
        char c = toupper((unsigned char)s[i]);
        out[i] = (c == 'T') ? 'U' : c;
    }
    out[n] = '\0';
    return out;
}
