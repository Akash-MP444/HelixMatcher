#ifndef STORAGE_H
#define STORAGE_H

#include "dna.h"

int save_sequence(const char *name, const char *seq, const char *db_path);
int load_sequences(const char *db_path, char ***names, char ***seqs, size_t *count);

#endif // STORAGE_H
