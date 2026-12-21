#ifndef FILES_H
#define FILES_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    int count;
    char** paths;
} Paths;

typedef struct {
    Paths sources;
    int current_src;
    FILE* stream;
    bool fault;
} FilesIterState;

typedef bool (*FilesNextFn)(FilesIterState* state);
typedef void (*FilesCloseFn)(FilesIterState* state);

typedef struct {
    FilesIterState state;
    FilesNextFn next;
    FilesCloseFn force_close;
} FilesIterator;

FilesIterator InputFiles(Paths paths);
bool NextFile(FilesIterator* files);
void ForceCloseCurrentFile(FilesIterator* files);

#endif  // FILES_H
