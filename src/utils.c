#include <time.h>
#include <stdlib.h>
#include "dna.h"

double time_seconds(void) {
    return (double)clock() / (double)CLOCKS_PER_SEC;
}

void free_match_result(MatchResult *r) {
    if (!r) return;
    if (r->positions) free(r->positions);
    r->positions = NULL; r->count = 0;
}
