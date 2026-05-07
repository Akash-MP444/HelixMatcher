#ifndef ANALYSIS_H
#define ANALYSIS_H

#include "dna.h"

int validate_dna(const char *s);
double gc_content(const char *s);
char *reverse_complement(const char *s);
char *dna_to_rna(const char *s);

#endif // ANALYSIS_H
