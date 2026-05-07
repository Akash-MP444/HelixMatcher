#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"

int save_sequence(const char *name, const char *seq, const char *db_path) {
    if (!name || !seq || !db_path) return 0;
    FILE *f = fopen(db_path, "a");
    if (!f) return 0;
    fprintf(f, "%s:%s\n", name, seq);
    fclose(f);
    return 1;
}

int load_sequences(const char *db_path, char ***names, char ***seqs, size_t *count) {
    if (!db_path || !names || !seqs || !count) return 0;
    FILE *f = fopen(db_path, "r");
    if (!f) { *count = 0; *names = NULL; *seqs = NULL; return 1; }
    char buf[4096];
    size_t cap = 8; size_t cnt = 0;
    char **nms = malloc(sizeof(char*) * cap);
    char **sqs = malloc(sizeof(char*) * cap);
    while (fgets(buf, sizeof(buf), f)) {
        size_t read = strlen(buf);
        if (read == 0) continue;
        if (buf[read-1] == '\n') buf[--read] = '\0';
        if (read == 0) continue;
        char *sep = strchr(buf, ':');
        if (!sep) continue;
        *sep = '\0';
        char *nm = malloc(strlen(buf) + 1);
        char *sq = malloc(strlen(sep + 1) + 1);
        if (!nm || !sq) { free(nm); free(sq); continue; }
        strcpy(nm, buf);
        strcpy(sq, sep + 1);
        if (cnt >= cap) { cap *= 2; nms = realloc(nms, cap * sizeof(char*)); sqs = realloc(sqs, cap * sizeof(char*)); }
        nms[cnt] = nm; sqs[cnt] = sq; cnt++;
    }
    fclose(f);
    *names = nms; *seqs = sqs; *count = cnt;
    return 1;
}
