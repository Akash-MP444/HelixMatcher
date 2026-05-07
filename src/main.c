#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "dna.h"
#include "kmp.h"
#include "rabin_karp.h"
#include "suffix_array.h"
#include "levenshtein.h"
#include "analysis.h"
#include "storage.h"

static void print_match_result(const MatchResult *r) {
    if (!r || r->count == 0) { printf("No matches found.\n"); return; }
    printf("Matches: %zu\nPositions:", r->count);
    for (size_t i = 0; i < r->count; ++i) printf(" %d", r->positions[i]);
    printf("\n");
}

static void compare_algorithms(const char *text, const char *pat) {
    if (!text || !pat) return;
    double t1, t2;
    MatchResult r1, r2, r3;
    t1 = time_seconds(); r1 = kmp_search(text, pat); t2 = time_seconds(); double kmp_t = t2 - t1;
    t1 = time_seconds(); r2 = rabin_karp_search(text, pat); t2 = time_seconds(); double rk_t = t2 - t1;
    t1 = time_seconds(); r3 = suffix_array_search(text, pat); t2 = time_seconds(); double sa_t = t2 - t1;
    printf("\nAlgorithm Comparison:\n");
    printf("%-15s %-10s %-10s\n", "Algorithm", "Matches", "Time(s)");
    printf("%-15s %-10zu %-10.6f\n", "KMP", r1.count, kmp_t);
    printf("%-15s %-10zu %-10.6f\n", "Rabin-Karp", r2.count, rk_t);
    printf("%-15s %-10zu %-10.6f\n", "SuffixArray", r3.count, sa_t);
    printf("\nDetails (KMP):\n"); print_match_result(&r1);
    free_match_result(&r1); free_match_result(&r2); free_match_result(&r3);
}

int main(void) {
    char *current = NULL;
    char input[4096];
    const char *db = "data/dna_db.txt";
    while (1) {
        printf("\nDNA Sequence Matcher\n");
        printf("1) Enter sequence\n2) Load from DB\n3) Save current to DB\n4) Analyze current\n5) Search pattern\n6) Compare algorithms\n7) Exit\nChoose: ");
        if (!fgets(input, sizeof(input), stdin)) break;
        int choice = atoi(input);
        if (choice == 1) {
            printf("Enter sequence: ");
            if (!fgets(input, sizeof(input), stdin)) break;
            input[strcspn(input, "\r\n")] = 0;
            free(current);
            current = malloc(strlen(input) + 1);
            if (current) strcpy(current, input);
            printf("Stored current sequence (len=%zu).\n", current ? strlen(current) : 0);
        } else if (choice == 2) {
            char **names = NULL, **seqs = NULL; size_t cnt = 0;
            if (!load_sequences(db, &names, &seqs, &cnt)) { printf("Failed to load DB.\n"); continue; }
            if (cnt == 0) { printf("DB empty.\n"); continue; }
            printf("Available sequences:\n");
            for (size_t i = 0; i < cnt; ++i) printf("%zu) %s (len=%zu)\n", i+1, names[i], strlen(seqs[i]));
            printf("Choose index: "); if (!fgets(input, sizeof(input), stdin)) break; int idx = atoi(input)-1;
            if (idx < 0 || (size_t)idx >= cnt) { printf("Invalid index.\n"); }
            else { free(current); current = malloc(strlen(seqs[idx]) + 1); if (current) strcpy(current, seqs[idx]); printf("Loaded '%s'.\n", names[idx]); }
            for (size_t i = 0; i < cnt; ++i) { free(names[i]); free(seqs[i]); }
            free(names); free(seqs);
        } else if (choice == 3) {
            if (!current) { printf("No current sequence.\n"); continue; }
            printf("Name for this sequence: "); if (!fgets(input, sizeof(input), stdin)) break; input[strcspn(input, "\r\n")] = 0;
            if (save_sequence(input, current, db)) printf("Saved.\n"); else printf("Save failed.\n");
        } else if (choice == 4) {
            if (!current) { printf("No current sequence.\n"); continue; }
            printf("Validation: %s\n", validate_dna(current) ? "OK" : "INVALID");
            printf("Length: %zu\n", strlen(current));
            printf("GC Content: %.2f%%\n", gc_content(current));
            char *rc = reverse_complement(current); if (rc) { printf("Reverse complement: %s\n", rc); free(rc); }
            char *rna = dna_to_rna(current); if (rna) { printf("RNA: %s\n", rna); free(rna); }
        } else if (choice == 5) {
            if (!current) { printf("No current sequence.\n"); continue; }
            printf("Enter pattern: "); if (!fgets(input, sizeof(input), stdin)) break; input[strcspn(input, "\r\n")] = 0;
            printf("Choose algorithm: 1)KMP 2)Rabin-Karp 3)SuffixArray 4)Approximate (Levenshtein)\nChoice: ");
            char sel[16]; if (!fgets(sel, sizeof(sel), stdin)) break; int alg = atoi(sel);
            MatchResult res = {NULL,0}; double t1, t2;
            if (alg == 1) { t1 = time_seconds(); res = kmp_search(current, input); t2 = time_seconds(); }
            else if (alg == 2) { t1 = time_seconds(); res = rabin_karp_search(current, input); t2 = time_seconds(); }
            else if (alg == 3) { t1 = time_seconds(); res = suffix_array_search(current, input); t2 = time_seconds(); }
            else if (alg == 4) { printf("Max edit distance: "); if (!fgets(sel, sizeof(sel), stdin)) break; int md = atoi(sel); t1 = time_seconds(); res = approximate_search(current, input, md); t2 = time_seconds(); }
            else { printf("Unknown algorithm.\n"); continue; }
            printf("Time: %.6fs\n", t2 - t1);
            print_match_result(&res);
            if (alg == 4) {
                // show distances
                for (size_t i = 0; i < res.count; ++i) {
                    int d = levenshtein_distance(input, current + res.positions[i]);
                    printf("pos %d dist=%d\n", res.positions[i], d);
                }
            }
            free_match_result(&res);
        } else if (choice == 6) {
            if (!current) { printf("No current sequence.\n"); continue; }
            printf("Enter pattern for comparison: "); if (!fgets(input, sizeof(input), stdin)) break; input[strcspn(input, "\r\n")] = 0;
            compare_algorithms(current, input);
        } else if (choice == 7) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    free(current);
    return 0;
}
