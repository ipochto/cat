#ifndef FILES_H
#define FILES_H

#include <stdbool.h>
#include <stdio.h>

#include "error.h"

typedef struct {
    int count;
    char** paths;
} Paths;

typedef struct {
    Paths sources;
    int current_src;
    FILE* stream;
    ErrorReporter reporter;
} FilesIterState;

typedef bool (*FilesNextFn)(FilesIterState* state);
typedef bool (*FilesCloseFn)(FilesIterState* state);

typedef struct {
    FilesIterState state;
    FilesNextFn next;
    FilesCloseFn force_close;
} FilesIterator;

FilesIterator InputFiles(Paths paths, ErrorReporter reporter);
bool NextFile(FilesIterator* files);
bool ForceCloseCurrentFile(FilesIterator* files);

void ReportCurrentFileError(const FilesIterator* files, int errnum);

#endif  // FILES_H
