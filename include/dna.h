#ifndef DNA_H
#define DNA_H

#include <stddef.h>

#define MAX_DNA 50
#define MAX_LEN 1000

typedef struct {
    char id[50];
    char seq[MAX_LEN];
} DNA;

/* Legacy database helpers kept for compatibility with the original dna.c */
void addDNA(DNA db[], int *count);
void showDNA(const DNA db[], int count);
void updateDNA(DNA db[], int count);
void linearSearch(const char *dna, const char *pattern);
void buildSuffixArray(const char *txt, int n, int suffixArr[]);
void suffixArraySearch(const char *txt, int n, int suffixArr[], const char *pat);

// Utilities
int validate_dna(const char *s);
double gc_content(const char *s);
char *reverse_complement(const char *s);
char *dna_to_rna(const char *s);

// Storage
int save_sequence(const char *name, const char *seq, const char *db_path);
int load_sequences(const char *db_path, char ***names, char ***seqs, size_t *count);

// Search results container
typedef struct {
    int *positions;
    size_t count;
} MatchResult;

// General: free result
void free_match_result(MatchResult *r);

// Timing helper
double time_seconds(void);

// Algorithm search prototypes
MatchResult kmp_search(const char *text, const char *pat);
MatchResult rabin_karp_search(const char *text, const char *pat);
MatchResult suffix_array_search(const char *text, const char *pat);

// Levenshtein (edit distance) and approximate search
int levenshtein_distance(const char *a, const char *b);
// returns positions where edit distance <= max_dist for pattern in text
MatchResult approximate_search(const char *text, const char *pat, int max_dist);

#endif // DNA_H
