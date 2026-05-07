#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dna.h"

/* --------------------------- LINEAR SEARCH --------------------------- */
void linearSearch(const char *dna, const char *pattern) {
    int n = (int)strlen(dna);
    int m = (int)strlen(pattern);
    int tolerance = 1;
    int found = 0;

    for (int i = 0; i <= n - m; i++) {
        int mis = 0;
        for (int j = 0; j < m; j++) {
            if (dna[i + j] != pattern[j]) {
                mis++;
                if (mis > tolerance) break;
            }
        }
        if (mis <= tolerance) {
            printf("Match at position: %d (mismatches = %d)\n", i + 1, mis);
            found = 1;
        }
    }
    if (!found)
        printf("No match found (Linear search).\n");
}

/* --------------------------- SUFFIX ARRAY --------------------------- */
typedef struct {
    int index;
    const char *suff;
} suffix_t;

static int suffix_cmp(const void *a, const void *b) {
    const suffix_t *x = (const suffix_t *)a;
    const suffix_t *y = (const suffix_t *)b;
    return strcmp(x->suff, y->suff);
}

void buildSuffixArray(const char *txt, int n, int suffixArr[]) {
    suffix_t *suffixes = malloc(sizeof(suffix_t) * n);
    if (!suffixes) return;
    for (int i = 0; i < n; i++) {
        suffixes[i].index = i;
        suffixes[i].suff = txt + i;
    }
    qsort(suffixes, n, sizeof(suffix_t), suffix_cmp);
    for (int i = 0; i < n; i++)
        suffixArr[i] = suffixes[i].index;
    free(suffixes);
}

void suffixArraySearch(const char *txt, int n, int suffixArr[], const char *pat) {
    int m = (int)strlen(pat);
    printf("\nUsing Non-linear DS (Suffix Array):\n");

    int low = 0, high = n - 1, found = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        int res = strncmp(pat, txt + suffixArr[mid], m);
        if (res == 0) {
            found = 1;
            int i = mid;
            while (i >= 0 && strncmp(pat, txt + suffixArr[i], m) == 0) i--;
            i++;
            while (i < n && strncmp(pat, txt + suffixArr[i], m) == 0) {
                printf("Pattern found at index: %d\n", suffixArr[i] + 1);
                i++;
            }
            break;
        } else if (res < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    if (!found)
        printf("Pattern not found (Suffix Array search).\n");
}

/* --------------------------- DATABASE OPS --------------------------- */
void addDNA(DNA db[], int *count) {
    if (*count >= MAX_DNA) {
        printf("Database full.\n");
        return;
    }
    printf("Enter sequence ID: ");
    scanf("%49s", db[*count].id);
    printf("Enter DNA sequence: ");
    scanf("%999s", db[*count].seq);
    (*count)++;
    printf("Sequence added.\n");
}

void showDNA(const DNA db[], int count) {
    if (count == 0) {
        printf("No sequences added yet.\n");
        return;
    }
    printf("\nStored DNA Sequences:\n");
    for (int i = 0; i < count; i++)
        printf("%d. %s  %s\n", i + 1, db[i].id, db[i].seq);
}

void updateDNA(DNA db[], int count) {
    if (count == 0) {
        printf("No sequences to update.\n");
        return;
    }
    showDNA(db, count);
    int ch;
    printf("Enter sequence number to update: ");
    scanf("%d", &ch);
    if (ch < 1 || ch > count) {
        printf("Invalid number.\n");
        return;
    }
    printf("Enter new sequence for %s: ", db[ch - 1].id);
    scanf("%999s", db[ch - 1].seq);
    printf("Sequence updated.\n");
}
