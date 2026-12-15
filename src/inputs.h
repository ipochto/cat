#ifndef INPUTS_H
#define INPUTS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct {
    int count;
    char** paths;
} InputsSrc;

typedef struct {
    InputsSrc sources;
    int current_src;
    FILE* stream;
    bool fault;
} InputState;

typedef InputState (*NextInputFn)(InputState);
typedef InputState (*CloseInputFn)(InputState);

typedef struct {
    InputState state;
    NextInputFn next;
    CloseInputFn close;
} InputIterator;

InputIterator InitInputIterator(InputsSrc sources);
InputState NextInput(InputState state);
InputState CloseInput(InputState state);

#endif  // INPUTS_H
