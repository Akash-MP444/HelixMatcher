#ifndef LEVENSHTEIN_H
#define LEVENSHTEIN_H

#include "dna.h"

int levenshtein_distance(const char *a, const char *b);
MatchResult approximate_search(const char *text, const char *pat, int max_dist);

#endif // LEVENSHTEIN_H
