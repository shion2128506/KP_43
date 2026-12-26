#ifndef UI_H
#define UI_H

#include "types.h"

void inputEventsManually(Event* arr, int* n, int capacity, Stats* st);
void outputEvents(Event* arr, int n);
void printStats(const Stats* st);

#endif