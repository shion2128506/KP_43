#ifndef EVENTS_H
#define EVENTS_H

#include "types.h"

int  parseEvent(const char* line, Event* ev);
int  isDuplicate(const Event* a, const Event* b);
int  addEvent(Event* arr, int* n, int capacity, const Event* ev, Stats* st);
int  findMinMain(const Event* arr, int n);
void sortByMainDesc(Event* arr, int n);
int  shouldArchive(int count, int capacity, int minutes);

#endif